"""Packages a wkbai build for release: dist/wkbai-<date>-<commit>.zip with the exe, its DLLs, the
redata folder, the licence, the README, THIRD-PARTY-NOTICES.md, the licence texts of every
component in licenses/ and SOURCE.txt (where the Corresponding Source is). Never any game file:
players point wkbai at their own copy of Warrior Kings: Battles (found by itself in a Steam
install, else "gamePath" in wkconfig.json). No matchmaking plugins either (plugins/eos/CMakeLists.txt
says why). The AMD FSR 4 upscaler plugin (plugins/fsr4/wkbai_fsr4.dll, wkbai's own MIT code) goes in,
but never an AMD DLL: players add AMD's signed DLLs themselves (plugins/fsr4/README.md). The debug symbols (wkbai.pdb) go into a separate zip, for reading crash reports.
packaging/make_installer.py builds the Windows installer from the same files (collect()).

Usage: python -I tools/package.py [build folder, default build/wkbai/RelWithDebInfo] [--no-shaders] [--updates]
--updates: with the update check (packaging/updates.json; wkbai/UpdateCheck.h). Not for Nexus Mods, whose rules
don't allow it unless their staff said yes; the zip then has "-github" in its name.
It stops without the compiled shaders of this very exe (tools/ship_shaders.py); --no-shaders: a trial without them.
"""
import argparse
import datetime
import hashlib
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO_URL = 'https://github.com/TobiWahnKenobi/wkbai'

# vcpkg ports in the release (their licence: vcpkg_installed/<triplet>/share/<port>/copyright)
VCPKG_PORTS = ('sdl3', 'openal-soft', 'mpg123', 'fmt', 'lua', 'bzip2', 'enet', 'libsodium', 'nlohmann-json', 'sol2', 'stb', 'md4c', 'lunasvg', 'plutovg')

# Diligent and the libraries it links in: (licence file in DiligentCore's source, name in licenses/)
DILIGENT_LICENSES = (
    ('License.txt', 'DiligentCore.txt'),
    ('ThirdParty/SPIRV-Tools/LICENSE', 'SPIRV-Tools.txt'),
    ('ThirdParty/SPIRV-Cross/LICENSE', 'SPIRV-Cross.txt'),
    ('ThirdParty/SPIRV-Headers/LICENSE', 'SPIRV-Headers.txt'),
    ('ThirdParty/glslang/LICENSE.txt', 'glslang.txt'),
    ('ThirdParty/Vulkan-Headers/LICENSE.md', 'Vulkan-Headers.txt'),
    ('ThirdParty/volk/LICENSE.md', 'volk.txt'),
    ('ThirdParty/xxHash/LICENSE', 'xxHash.txt'),
    ('ThirdParty/GPUOpenShaderUtils/License.txt', 'GPUOpenShaderUtils.txt'),
)

# Microsoft's DirectX Shader Compiler, which the ray-traced shaders need (FindDxCompiler looks
# beside the exe, then in a Windows SDK, which players don't have): the unmodified DLL of
# https://github.com/microsoft/DirectXShaderCompiler/releases/tag/v1.9.2602
# (dxc_2026_02_20.zip, bin/x64/dxcompiler.dll). Not in git: copied beside the built exe by hand.
DXC_VERSION = '1.9.2602.17'
DXC_SHA256 = 'b86a738ece4c05dbe2d9bbb29668a2ccb28a0740773c9b027cdc61e8d07b4d75'
# never packaged: dxil.dll is under a closed licence that does not fit the GPL (and not needed)
DXC_FORBIDDEN = ('dxil.dll', 'dxc.exe', 'dxv.exe')


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def shaders_stamp(exe):
    """shaders/built-from.txt: what the compiled shaders beside `exe` were made with, and themselves.
    Written by tools/ship_shaders.py once its checks passed; another text now: they aren't this release's."""
    files = sorted((exe.parent / 'shaders').glob('*.wks'))
    all_files = hashlib.sha256()
    for path in files:
        all_files.update(f'{path.name} {sha256(path)}\n'.encode())
    return (f'wkbai.exe {sha256(exe)}\ndxcompiler.dll {sha256(exe.parent / "dxcompiler.dll")}\n'
            f'{len(files)} shaders {all_files.hexdigest()}\n')


def cmake_cache(build_root):
    cache = {}
    path = build_root / 'CMakeCache.txt'
    if path.exists():
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^([A-Za-z0-9_.-]+):[A-Z]+=(.*)$', line)
            if m:
                cache[m.group(1)] = m.group(2)
    return cache


def license_files(build_root):
    """(source path, name in licenses/) for every component; exits if one is missing."""
    out = [
        (ROOT / 'wkbai' / 'imgui' / 'LICENSE.txt', 'DearImGui.txt'),
        (ROOT / 'wkbai' / 'FidelityFX' / 'LICENSE.txt', 'AMD-FidelityFX.txt'),
        (ROOT / 'plugins' / 'fsr4' / 'LICENSE.txt', 'wkbai-fsr4-plugin.txt'),
    ]
    # (texts of components that aren't built here: the DirectX Shader Compiler's)
    out += [(path, path.name) for path in sorted((ROOT / 'packaging' / 'licenses').glob('*.txt'))]
    cache = cmake_cache(build_root)
    deps = build_root / '_deps'
    diligent = Path(cache.get('DiligentCore_SOURCE_DIR') or cache.get('diligentcore_SOURCE_DIR') or deps / 'diligentcore-src')
    out += [(diligent / src, name) for src, name in DILIGENT_LICENSES]
    nvapi = Path(cache.get('DILIGENT_NVAPI_PATH') or deps / 'nvapi-src')
    out.append((nvapi / 'License.txt', 'NVAPI.txt'))
    out.append((deps / 'tracy-src' / 'LICENSE', 'Tracy.txt'))
    share = build_root / 'vcpkg_installed' / 'x64-windows' / 'share'
    out += [(share / port / 'copyright', f'{port}.txt') for port in VCPKG_PORTS]
    missing = [str(src) for src, _ in out if not src.exists()]
    if missing:
        sys.exit('licence files not found (a release must carry them all):\n  ' + '\n  '.join(missing))
    return out


def build_manual(out, languages):
    """The help pages (redata/help/<language>) as web pages in `out`/<language>, without screenshots
    (they show game art); their own drawings go to `out`/img."""
    if out.exists():
        shutil.rmtree(out)
    for code in languages:
        r = subprocess.run([sys.executable, '-I', '-X', 'utf8', str(ROOT / 'tools' / 'help' / 'build_html.py'), '--lang', code, '--no-shots',
                            '--out', str(out / code)], capture_output=True, text=True, encoding='utf-8', errors='replace')
        if r.returncode or not (out / code / 'index.html').exists():
            sys.exit(f'the HTML manual in {code} (tools/help/build_html.py) failed:\n{r.stdout}{r.stderr}')


def check_translations():
    """Every text of every language a release has (redata/lang/shipped.txt) must be translated.
    -> their codes; the others in redata/lang are left out."""
    r = subprocess.run([sys.executable, '-I', '-X', 'utf8', str(ROOT / 'tools' / 'lang' / 'status.py'), '--release'],
                       capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode:
        sys.exit(f'the translations are not complete (tools/lang/status.py):\n{r.stdout}{r.stderr}')
    lines = [line.split('#')[0].strip() for line in (ROOT / 'redata' / 'lang' / 'shipped.txt').read_text(encoding='utf-8').splitlines()]
    codes = [line for line in lines if line]
    for code in codes:   # the help pages too
        if code == 'en':
            continue
        for tool in (['translation.py', 'status', code, '--complete', '--list'], ['check_translation.py', code]):
            r = subprocess.run([sys.executable, '-I', '-X', 'utf8', str(ROOT / 'tools' / 'help' / tool[0]), *tool[1:]],
                               capture_output=True, text=True, encoding='utf-8', errors='replace')
            if r.returncode:
                sys.exit(f'the help in {code} is not complete (tools/help/{tool[0]}):\n{r.stdout}{r.stderr}')
    return codes


def collect(build, tag=None, trial_languages=None, updates=False):
    """What a release of the build in `build` holds: {name, files: [(source, path in the release)],
    source: SOURCE.txt's text, dirty, pdb, shaders: how many compiled ones}. tag: the git tag the release is made from (v0.9.0),
    whose source tree SOURCE.txt links first. trial_languages: these codes, complete or not (never for
    a release). updates: with the update check, which is off without its file."""
    exe = build / 'wkbai.exe'
    if not exe.exists():
        sys.exit(f'{exe} not found: build wkbai first')
    languages = check_translations() if trial_languages is None else trial_languages
    # the build folder's root (with CMakeCache.txt), above build/wkbai/<config>
    build_root = next((p for p in [build, *build.parents] if (p / 'CMakeCache.txt').exists()), ROOT / 'build')
    git = lambda *args: subprocess.run(['git', '-C', str(ROOT), *args], capture_output=True, text=True).stdout.strip()
    commit = git('rev-parse', '--short', 'HEAD') or 'unknown'
    full_commit = git('rev-parse', 'HEAD') or 'unknown'
    dirty = bool(git('status', '--porcelain', '--untracked-files=no'))
    name = f'wkbai-{datetime.date.today():%Y%m%d}-{commit}'

    files = [(exe, 'wkbai.exe')]
    files += [(dll, dll.name) for dll in sorted(build.glob('*.dll'))]
    dxc = build / 'dxcompiler.dll'
    if not dxc.exists():
        sys.exit(f'{dxc} not found: copy bin/x64/dxcompiler.dll of the DirectX Shader Compiler {DXC_VERSION} there')
    if sha256(dxc) != DXC_SHA256:
        sys.exit(f'{dxc} is not Microsoft\'s dxcompiler.dll {DXC_VERSION} (SHA-256 {DXC_SHA256})')
    # the spectator relay (relay/), built beside the game: build/relay/<config>/wkbai-relay.exe
    relay = build_root / 'relay' / build.name / 'wkbai-relay.exe'
    if relay.exists():
        files.append((relay, 'wkbai-relay.exe'))
    # the FSR 4 plugin alone, with its README: AMD's DLLs (amd_*.dll) are never packaged
    fsr4 = build / 'plugins' / 'fsr4' / 'wkbai_fsr4.dll'
    if fsr4.exists():
        files.append((fsr4, 'plugins/fsr4/wkbai_fsr4.dll'))
        files.append((ROOT / 'plugins' / 'fsr4' / 'README.md', 'plugins/fsr4/README.md'))
    # the compiled shaders of this very exe (filled by tools/ship_shaders.py, which writes
    # built-from.txt once its checks passed: shaders_stamp), which spare a new player's first start
    # minutes of compiling; without them the game compiles its own
    shaders = sorted((build / 'shaders').glob('*.wks'))
    stamp = build / 'shaders' / 'built-from.txt'
    if shaders and (not stamp.exists() or stamp.read_text(encoding='utf-8') != shaders_stamp(exe)):
        print(f'warning: {build / "shaders"} is unchecked, changed since, or from another wkbai.exe or dxcompiler.dll: left out')
        shaders = []
    files += [(path, 'shaders/' + path.name) for path in shaders]
    if not shaders:
        print(f'warning: no compiled shaders in {build / "shaders"}: the first start will compile for minutes')
    assert not any(arc.lower().rsplit('/', 1)[-1].startswith('amd_') for _, arc in files), 'an AMD DLL in the package'
    for path in sorted((ROOT / 'redata').rglob('*')):
        if path.is_file():
            # (<code>.po and <code>.game.po of a language that isn't complete yet)
            if path.parent == ROOT / 'redata' / 'lang' and path.suffix == '.po' and path.name.split('.')[0] not in languages:
                print(f'{path.name}: not in redata/lang/shipped.txt, left out')
                continue
            help_page = path.relative_to(ROOT / 'redata').parts
            if help_page[0] == 'help' and ((ROOT / 'redata' / 'help' / help_page[1] / '_language.json').exists() and help_page[1] not in ('en', *languages)
                                           or help_page[1] == 'img' and (ROOT / 'redata' / 'help' / help_page[2] / '_language.json').exists()
                                           and help_page[2] not in ('en', *languages)):
                continue   # (the help in a language that isn't complete yet)
            files.append((path, 'redata/' + path.relative_to(ROOT / 'redata').as_posix()))
    assert not (ROOT / 'redata' / 'updates.json').exists(), 'redata/updates.json: the packages alone have it'
    if updates:
        files.append((ROOT / 'packaging' / 'updates.json', 'redata/updates.json'))
    # the help as web pages (manual/en/index.html; the installer's Start menu links it), made afresh
    manual = build / 'manual-html'
    build_manual(manual, ['en'] + [code for code in languages if (ROOT / 'redata' / 'help' / code / '_language.json').exists() and code != 'en'])
    files += [(path, 'manual/' + path.relative_to(manual).as_posix()) for path in sorted(manual.rglob('*')) if path.is_file()]
    for doc in ('LICENSE', 'README.md', 'THIRD-PARTY-NOTICES.md'):
        files.append((ROOT / doc, doc))
    # the map-authoring kit, so any AI agent can make maps with the release: the MCP server, the live
    # tools it uses, its README, the rules (MAP_AUTHORING.md, also sent to the agent when it
    # connects) and a Claude Code skill (authoring/skills); the server finds ..\wkbai.exe by itself
    agent = ROOT / 'tools' / 'agent'
    for kit in ('wkbai_author_mcp.py', 'wkbai_agent.py', 'README.md', 'MAP_AUTHORING.md', 'run_recipe.py'):
        files.append((agent / kit, 'authoring/' + kit))
    # (the worked examples: whole maps as recipes of tool calls, run by run_recipe.py)
    for path in sorted((agent / 'examples').glob('*')):
        if path.is_file():
            files.append((path, 'authoring/examples/' + path.name))
    for path in sorted((agent / 'skills').rglob('*')):
        if path.is_file():
            files.append((path, 'authoring/' + path.relative_to(agent).as_posix()))
    files += [(src, 'licenses/' + arc) for src, arc in license_files(build_root)]

    forbidden = [arc for _, arc in files if arc.lower().rsplit('/', 1)[-1] in DXC_FORBIDDEN]
    if forbidden:
        sys.exit(f'not allowed in a release (closed licence): {", ".join(forbidden)}: remove it from the build folder')

    where = f'  {REPO_URL}/tree/{tag}\n(the tag {tag}, which is commit {full_commit}),\n' if tag else ''
    source = (
        f'wkbai is free software under the GNU General Public License, version 3 (LICENSE).\n\n'
        f'This build was made from commit {full_commit}{" (with local changes)" if dirty else ""}.\n'
        f'Its source code (the Corresponding Source) is at no charge at\n'
        f'{where}'
        f'  {REPO_URL}/tree/{full_commit}\n'
        f'and as an archive at\n'
        f'  {REPO_URL}/archive/{full_commit}.zip\n\n'
        f'The libraries it is built with, their versions and where their sources are: '
        f'THIRD-PARTY-NOTICES.md; their licences: licenses/.\n'
    )
    if dirty:
        print('warning: the working tree has uncommitted changes; commit and push before releasing')
    return {'name': name, 'files': files, 'source': source, 'dirty': dirty, 'pdb': build / 'wkbai.pdb',
            'shaders': len(shaders), 'languages': languages}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('build', nargs='?', type=Path, default=ROOT / 'build' / 'wkbai' / 'RelWithDebInfo')
    ap.add_argument('--no-shaders', action='store_true', help='a trial without the compiled shaders')
    ap.add_argument('--updates', action='store_true', help='with the update check (not for Nexus Mods)')
    args = ap.parse_args()
    release = collect(args.build.resolve(), updates=args.updates)
    if not release['shaders'] and not args.no_shaders:
        sys.exit('no checked shaders of this exe beside it: run tools/ship_shaders.py on this build first (--no-shaders for a trial)')
    name, files = release['name'] + ('-github' if args.updates else ''), release['files']
    dist = ROOT / 'dist'
    dist.mkdir(exist_ok=True)

    out = dist / f'{name}.zip'
    with zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED) as z:
        for src, arc in files:
            z.write(src, f'{name}/{arc}')
        z.writestr(f'{name}/SOURCE.txt', release['source'])
    print(f'{out}: {len(files) + 1} files, {out.stat().st_size / 1e6:.1f} MB')

    pdb = release['pdb']
    if pdb.exists():
        sym = dist / f'{name}-symbols.zip'
        with zipfile.ZipFile(sym, 'w', zipfile.ZIP_DEFLATED) as z:
            z.write(pdb, 'wkbai.pdb')
        print(f'{sym}: debug symbols, {sym.stat().st_size / 1e6:.1f} MB')


if __name__ == '__main__':
    main()
