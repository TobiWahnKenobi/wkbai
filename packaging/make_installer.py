"""Builds wkbai's Windows installer (packaging/wkbai.nsi, NSIS 3) from a build:
dist/wkbai-<version>[-prerelease]-setup-x64.exe, and the source of the same commit as
dist/wkbai-<version>[-prerelease]-source.zip (git archive), to publish beside it: the GPL's source
offer then needs no GitHub release or tag.

The installer holds the same files as tools/package.py's release zip (collect(): the exe, its DLLs,
the relay, redata, the HTML manual, LICENSE, README.md, THIRD-PARTY-NOTICES.md, licenses/ and SOURCE.txt), plus the
Microsoft C++ runtime DLLs wkbai.exe needs (app-local, from Visual Studio's redistributable
folder) and NSIS's own licence (the installer's code is NSIS's). Never any game file.

The version comes from wkbai/Version.h. The installer and SOURCE.txt link the source on GitHub at
the commit that was built (push it before publishing), or at --tag, a git tag on that commit. The
script warns when HEAD has uncommitted changes.

Usage: python -I packaging/make_installer.py [--build <build>/wkbai/RelWithDebInfo] [--tag v0.9.0]
       [--out dist] [--makensis <path to makensis.exe>] [--trial-languages de,ru]
"""
import argparse
import importlib.util
import os
import re
import shutil
import subprocess
import sys
sys.dont_write_bytecode = True  # (no tools/__pycache__ from loading package.py)
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# the Microsoft C++ runtime: app-local DLLs, redistributable under Visual Studio's licence
# (its redist.txt); wkbai.exe and its vcpkg DLLs link it dynamically (x64-windows triplet)
VC_RUNTIME = ('msvcp140.dll', 'msvcp140_1.dll', 'msvcp140_2.dll', 'vcruntime140.dll', 'vcruntime140_1.dll', 'concrt140.dll')


# the languages' names in NSIS (Contrib/Language files)
NSIS_LANGUAGES = {
    'zh-CN': 'SimpChinese', 'ru': 'Russian', 'es': 'SpanishInternational', 'pt-BR': 'PortugueseBR', 'de': 'German',
    'fr': 'French', 'it': 'Italian', 'ja': 'Japanese', 'pl': 'Polish', 'ko': 'Korean', 'tr': 'Turkish', 'zh-TW': 'TradChinese',
    'th': 'Thai', 'uk': 'Ukrainian', 'cs': 'Czech', 'hu': 'Hungarian', 'pt-PT': 'Portuguese', 'sv': 'Swedish', 'nl': 'Dutch',
    'da': 'Danish', 'vi': 'Vietnamese', 'id': 'Indonesian', 'fi': 'Finnish', 'ro': 'Romanian', 'nb': 'Norwegian', 'el': 'Greek',
    'bg': 'Bulgarian',
}
# the places in installer-texts.tsv, as wkbai.nsi knows them
NSIS_PLACES = {'version': '${APPNAME} ${VERSION_TEXT}', 'repo': '${REPO}', 'gamedir': '$GameDir', 'installdir': '$INSTDIR'}


def load_module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def nsis_languages(codes):
    """languages.nsh: MUI_LANGUAGE and the installer's texts for English and each language (its
    .po file), and the macros between their codes and NSIS's numbers."""
    status = load_module('lang_status', ROOT / 'tools' / 'lang' / 'status.py')
    english = {}
    for row in status.INSTALLER.read_text(encoding='utf-8').splitlines():
        key, text = row.split('\t', 1)
        english[key] = status.unescape(text)

    def literal(text):
        text = text.replace('$', '$$').replace('"', '$\\"').replace('\n', '$\\r$\\n')
        text = re.sub(r'\{(\w+)\}', lambda m: NSIS_PLACES[m.group(1)], text)
        if len(text) > 1000:  # (NSIS_MAX_STRLEN, 1024 in the ordinary build)
            sys.exit(f'too long for NSIS ({len(text)} of 1000 characters): {text[:80]}')
        return text

    out = []
    names = [('en', 'English')] + [(c, NSIS_LANGUAGES[c]) for c in codes]
    for code, name in names:
        texts = dict(english)
        if code != 'en':
            for e in status.read_po(status.LANG / f'{code}.po'):
                if e.key in texts and e.text and e.text[0] and e.id == english[e.key] and 'fuzzy' not in e.flags:
                    texts[e.key] = e.text[0]
        out.append(f'!insertmacro MUI_LANGUAGE "{name}"')
        for key, text in texts.items():
            nsis_key = 'I_' + key.split('.', 1)[1].replace('-', '_')
            out.append(f'LangString {nsis_key} ${{LANG_{name.upper()}}} "{literal(text)}"')
    if codes:
        out.append('!define SEVERAL_LANGUAGES')
    # (an unknown code: English)
    out += ['!macro LanguageFromCode CODE', '  StrCpy $LANGUAGE ${LANG_ENGLISH}']
    for code, name in names[1:]:
        out += [f'  ${{If}} ${{CODE}} == "{code}"', f'    StrCpy $LANGUAGE ${{LANG_{name.upper()}}}', '  ${EndIf}']
    out += ['!macroend', '!macro CodeFromLanguage OUT', '  StrCpy ${OUT} "en"']
    for code, name in names[1:]:
        out += [f'  ${{If}} $LANGUAGE == ${{LANG_{name.upper()}}}', f'    StrCpy ${{OUT}} "{code}"', '  ${EndIf}']
    out.append('!macroend')
    return '\n'.join(out) + '\n'


def load_package():
    spec = importlib.util.spec_from_file_location('package', ROOT / 'tools' / 'package.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def version():
    text = (ROOT / 'wkbai' / 'Version.h').read_text(encoding='utf-8')
    get = lambda name: re.search(rf'#define {name} "([^"]*)"', text).group(1)
    return get('WKBAI_VERSION'), get('WKBAI_VERSION_TEXT')


def find_makensis(given):
    candidates = [given] if given else []
    candidates += [shutil.which('makensis')]
    for base in (os.environ.get('ProgramFiles(x86)'), os.environ.get('ProgramFiles')):
        if base:
            candidates.append(str(Path(base) / 'NSIS' / 'makensis.exe'))
    for c in candidates:
        if c and Path(c).exists():
            return Path(c)
    sys.exit('makensis.exe not found: install NSIS 3 (winget install NSIS.NSIS) or pass --makensis')


def vc_runtime_folder():
    """Visual Studio's x64 C++ runtime redistributable folder (VC\\Redist\\MSVC\\<ver>\\x64\\Microsoft.VC*.CRT)."""
    vswhere = Path(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)')) / 'Microsoft Visual Studio' / 'Installer' / 'vswhere.exe'
    roots = []
    if vswhere.exists():
        out = subprocess.run([str(vswhere), '-all', '-prerelease', '-products', '*', '-property', 'installationPath'], capture_output=True, text=True).stdout
        roots = [Path(line.strip()) for line in out.splitlines() if line.strip()]
    found = []
    for root in roots:
        for crt in (root / 'VC' / 'Redist' / 'MSVC').glob('*/x64/Microsoft.VC*.CRT'):
            if (crt / 'vcruntime140.dll').exists():
                found.append(crt)
    if not found:
        sys.exit('the Visual C++ x64 runtime (VC\\Redist\\MSVC\\*\\x64\\Microsoft.VC*.CRT) was not found')
    # the newest toolset's (the build's runtime must not be newer than the one shipped)
    return max(found, key=lambda p: [int(x) if x.isdigit() else 0 for x in re.split(r'[.]', p.parent.parent.name)])


def nsis_list(stage, files):
    """install-files.nsh (SetOutPath + File, folder by folder) and uninstall-files.nsh (Delete
    each file, then RMDir each folder, deepest first: only removed when empty)."""
    install, uninstall, folders = [], [], set()
    by_folder = {}
    for arc in sorted(files):
        folder = arc.rpartition('/')[0]
        by_folder.setdefault(folder, []).append(arc)
    for folder, arcs in sorted(by_folder.items()):
        win = folder.replace('/', '\\')
        install.append(f'SetOutPath "$INSTDIR{chr(92) + win if win else ""}"')
        for arc in arcs:
            install.append(f'File "{stage / arc}"')
            uninstall.append(f'Delete "$INSTDIR\\{arc.replace("/", chr(92))}"')
        parts = folder.split('/') if folder else []
        for i in range(1, len(parts) + 1):
            folders.add('/'.join(parts[:i]))
    install.append('SetOutPath "$INSTDIR"')
    for folder in sorted(folders, key=lambda f: (-f.count('/'), f)):
        uninstall.append(f'RMDir "$INSTDIR\\{folder.replace("/", chr(92))}"')
    return '\n'.join(install) + '\n', '\n'.join(uninstall) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--build', type=Path, default=ROOT / 'build' / 'wkbai' / 'RelWithDebInfo')
    ap.add_argument('--tag')
    ap.add_argument('--out', type=Path, default=ROOT / 'dist')
    ap.add_argument('--makensis')
    ap.add_argument('--no-shaders', action='store_true', help='a trial without the compiled shaders (tools/ship_shaders.py)')
    ap.add_argument('--trial-languages', help='a trial with these languages (codes with commas), complete or not; never for a release')
    args = ap.parse_args()

    ver, ver_text = version()
    makensis = find_makensis(args.makensis)
    package = load_package()
    release = package.collect(args.build.resolve(), args.tag,
                              args.trial_languages.split(',') if args.trial_languages else None)
    if not release['shaders'] and not args.no_shaders:
        sys.exit('no checked shaders of this exe beside it: run tools/ship_shaders.py on this build first (--no-shaders for a trial)')
    commit = subprocess.run(['git', '-C', str(ROOT), 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip() or 'unknown'
    ref = args.tag or commit

    work = args.out.resolve() / 'installer-work'
    stage = work / 'files'
    if work.exists():
        shutil.rmtree(work)
    stage.mkdir(parents=True)

    staged = []
    for src, arc in release['files']:
        dst = stage / arc
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(src, dst)
        staged.append(arc)
    (stage / 'SOURCE.txt').write_text(release['source'], encoding='utf-8', newline='\r\n')
    staged.append('SOURCE.txt')
    crt = vc_runtime_folder()
    for dll in VC_RUNTIME:
        if (crt / dll).exists() and not (stage / dll).exists():
            shutil.copy2(crt / dll, stage / dll)
            staged.append(dll)
    print(f'C++ runtime from {crt}')
    nsis_licence = makensis.parent / 'COPYING'
    if not nsis_licence.exists():
        sys.exit(f'{nsis_licence} not found: the installer must carry NSIS\'s licence')
    shutil.copy2(nsis_licence, stage / 'licenses' / 'NSIS.txt')
    staged.append('licenses/NSIS.txt')

    shutil.copy2(ROOT / 'wkbai' / 'icon.ico', work / 'wkbai.ico')
    install, uninstall = nsis_list(stage, staged)
    (work / 'install-files.nsh').write_text(install, encoding='utf-8-sig')
    (work / 'uninstall-files.nsh').write_text(uninstall, encoding='utf-8-sig')

    (work / 'languages.nsh').write_text(nsis_languages(release['languages']), encoding='utf-8-sig')

    suffix = '-prerelease' if 'prerelease' in ver_text else ''
    out = args.out.resolve() / f'wkbai-{ver}{suffix}-setup-x64{"-trial" if args.trial_languages else ""}.exe'
    cmd = [str(makensis), '/V2', '/INPUTCHARSET', 'UTF8',
           f'/DVERSION={ver}', f'/DVERSION_TEXT={ver_text}', f'/DREF={ref}', f'/DCOMMIT={commit}',
           f'/DSTAGE={stage}', f'/DOUTFILE={out}', str(ROOT / 'packaging' / 'wkbai.nsi')]
    r = subprocess.run(cmd)
    if r.returncode:
        sys.exit(f'makensis failed ({r.returncode})')
    print(f'{out}: {len(staged)} files, {out.stat().st_size / 1e6:.1f} MB, commit {commit[:12]}'
          + (' (with local changes: not for release)' if release['dirty'] else ''))

    src = args.out.resolve() / f'wkbai-{ver}{suffix}-source.zip'
    subprocess.run(['git', '-C', str(ROOT), 'archive', '--format=zip', f'--prefix=wkbai-{ver}{suffix}-source/',
                    '-o', str(src), commit], check=True)
    print(f'{src}: {src.stat().st_size / 1e6:.1f} MB')


if __name__ == '__main__':
    main()
