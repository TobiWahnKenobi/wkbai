"""Fills the release's own shaders: <build>/shaders, the folder "shaders" beside wkbai.exe, so that a new
player's first start compiles none (minutes, with Windows' own shader compiler; ShaderCache.h). To be run on
the very exe that is released, before tools/package.py or the installer; it needs the game and a graphics card
with Direct3D 12 and ray tracing (without, the ray-traced shaders would be missing: step 2 stops), and the release's
own dxcompiler.dll beside the exe (tools/package.py, DXC_VERSION).

    python -I tools/ship_shaders.py --game "C:/Program Files (x86)/Steam/steamapps/common/Warrior Kings - Battles"
        [--build build/wkbai/RelWithDebInfo] [--work <folder>] [--check-only]

1. The folder is emptied and the game run at three quality tiers, and with FSR 3, on a map
   with water, the shaders written by "shaderExport".
2. Every shader the code makes (wkbai/gfx, expected_shaders) must have been written.
3. The same runs again, each with an empty user folder, must compile nothing. They run as if this computer had
   other compilers and another cache than the first runs ("shaderCompilerText").
4. Only then <build>/shaders/built-from.txt is written: the SHA-256 of the wkbai.exe and the dxcompiler.dll that
   filled the folder, and of the shaders. tools/package.py takes no shaders without it.

It stops with exit code 1, and without built-from.txt, when a shader is missing, compiled in step 3 or fails to
compile anywhere: don't release that folder.

The files depend on the shaders' source alone: a folder left from another build is harmless (its shaders are not
found, and compiled as without it), only useless. The runs are hidden and take a few minutes each.
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / 'tools'))
import package  # noqa: E402  (the release's DXC, and what built-from.txt says)

# name, the quality tier (the benchmark's "preset"; None: the settings alone, over the defaults), settings.
# (nearly every shader is made whatever the settings are; what differs: ray tracing and FSR 3)
RUNS = [
    ('Original', 'Original', {}),
    ('High', 'High', {}),
    ('Ultra', 'Ultra', {}),
    ('FSR 3', None, {'antiAliasing': 3, 'upscaling': 1, 'upscaler': 1}),
]


ENTRY = r'"((?:VS|PS|CS|HS|DS)(?:_\w+|[A-Z]\w*)?)"'


def expected_shaders(source=None):
    """The shaders the code makes: {(name, entry point): how many different ones}, as the export's log names them.
    Read from the renderer's sources: each file that makes shaders names their entry points as "VS_...", "PS_...",
    "CS...", "HS..." or "DS..."; a shader's name is its entry point's unless sci.Desc.Name is set to a text. Exits
    at what it can't read, so that a shader made in a new way isn't overlooked."""
    out = {}
    for path in sorted((source or REPO / 'wkbai').rglob('*.cpp')):
        text = path.read_text(encoding='utf-8', errors='replace')
        if path.name == 'ShaderCache.cpp' or path.name.endswith('Test.cpp'):
            continue
        if re.search(r'(?:->|\.)CreateShader\(', text):
            sys.exit(f'{path}: makes a shader without ShaderCache::CreateShader: it would not be exported')
        if 'ShaderCache::CreateShader(' not in text:
            continue
        found = set()
        names = [(m.start(), m[1]) for m in re.finditer(r'\bsci\.Desc\.Name\s*=\s*([^;]+);', text)]
        if not names:
            sys.exit(f'{path}: makes shaders, but sets no sci.Desc.Name: expected_shaders() can\'t read it')
        for m in re.finditer(ENTRY, text):
            line = text[text.rfind('\n', 0, m.start()) + 1:text.find('\n', m.end())]
            if 'patchconstantfunc' in line:   # (a hull shader's second function, in its source)
                continue
            if 'EntryPoint' in line:     # set right there: the name follows
                name = next((n for at, n in names if at > m.start()), None)
                if name is None:
                    sys.exit(f'{path}: no sci.Desc.Name after {line.strip()}')
            else:                        # given to the function above that makes the shader
                name = next((n for at, n in reversed(names) if at < m.start()), '')
            if name == 'name.c_str()':   # FSR 3's passes: a file each
                files = re.search(r'\bpassFiles\[[^\]]*\]\s*=\s*\{(.*?)\};', text, re.S)
                passes = re.findall(r'"([^"]+\.hlsl)"', files[1]) if files else []
                if not passes:
                    sys.exit(f'{path}: the passes\' files (passFiles) not found')
                # (a file named twice: the second time with sharpening)
                found |= {(p + (' (sharpen)' if p in passes[:i] else ''), m[1]) for i, p in enumerate(passes)}
                continue
            texts = re.findall(r'"([^"]+)"', name)
            entries = re.findall(ENTRY, line)
            if len(texts) > 1:           # (u ? "one" : "other", as the entry points)
                if len(texts) != len(entries):
                    sys.exit(f'{path}: {name} does not fit {line.strip()}')
                found.add((texts[entries.index(m[1])], m[1]))
            else:
                found.add((texts[0] if texts else m[1], m[1]))
        if not found:
            sys.exit(f'{path}: makes shaders, but no entry point was found')
        for key in found:
            out[key] = out.get(key, 0) + 1
    return out


def missing_shaders(expected, logs, files):
    """What the exports (their logs) and the folder with `files` shaders lack of the shaders expected (expected_shaders)."""
    seen = {}
    for log in logs:   # (the most in one run: every run makes the same ones again)
        one = {}
        for m in re.finditer(r'^Shader cache: exported "(.*)" (\w+)\s*$', log.read_text(encoding='utf-8', errors='replace'), re.M):
            one[m[1], m[2]] = one.get((m[1], m[2]), 0) + 1
        for key, n in one.items():
            seen[key] = max(seen.get(key, 0), n)
    out = [f'"{name}" {entry}: {seen.get((name, entry), 0)} of {n}' for (name, entry), n in sorted(expected.items()) if seen.get((name, entry), 0) < n]
    total = sum(expected.values())
    if files < total:   # (one made twice in a run can't stand for another)
        out.append(f'{files} files for the code\'s {total} shaders')
    return out


def log_path(work, name, kind):
    return work / (name.replace(' ', '-').replace(',', '') + f'-{kind}.log')


def run(exe, work, name, preset, settings, args, **extra):
    """One hidden run; its shader statistics (the benchmark report's shaderCache)."""
    report = work / 'report.json'
    report.unlink(missing_ok=True)
    cfg = {
        'gamePath': args.game, 'gameVersion': 2, 'userPath': (work / 'user').as_posix(), 'renderer': 'diligent',
        'diligentBackend': 'd3d12', 'enhancedGraphics': True, 'windowWidth': 1280, 'windowHeight': 720, 'displayMode': 0,
        'vsync': True, 'fpsLimit': 60, 'musicEnabled': False, 'hiddenWindow': True, 'waitForShaders': True, **settings, **extra,
        'benchmark': {'saveGame': args.level, 'warmupFrames': 200, 'frames': 60, 'paused': True, 'report': report.as_posix(),
                      **({'preset': preset} if preset else {})},
    }
    (work / 'wkconfig.json').write_text(json.dumps(cfg, indent=1), encoding='utf-8')
    log = log_path(work, name, 'export' if 'shaderExport' in extra else 'check')
    with open(log, 'wb') as f:
        try:
            code = subprocess.run([str(exe)], cwd=work, stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT, timeout=args.timeout).returncode
        except subprocess.TimeoutExpired:
            sys.exit(f'{name}: no end after {args.timeout} s ({log})')
    if code or not report.exists():
        sys.exit(f'{name}: the run failed, exit code {code} ({log})')
    return json.loads(report.read_text(encoding='utf-8'))['shaderCache']


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--game', required=True, help='the game folder (with data.bcp)')
    ap.add_argument('--build', type=Path, default=REPO / 'build' / 'wkbai' / 'RelWithDebInfo')
    ap.add_argument('--work', type=Path, help='the runs\' folder (default: ship-shaders-work beside the build folder)')
    ap.add_argument('--level', default='6 Player Tribes Unite.lvl')
    ap.add_argument('--timeout', type=int, default=3600, help='seconds per run (the first one compiles everything)')
    ap.add_argument('--check-only', action='store_true', help='only steps 2 to 4, with the logs of the last export')
    args = ap.parse_args()
    exe = args.build.resolve() / 'wkbai.exe'
    if not exe.exists():
        sys.exit(f'{exe} not found: build wkbai first')
    if not (Path(args.game) / 'data.bcp').exists():
        sys.exit(f'{args.game} has no data.bcp')
    dxc = exe.parent / 'dxcompiler.dll'   # (without it the game takes a Windows SDK's)
    if not dxc.exists() or package.sha256(dxc) != package.DXC_SHA256:
        sys.exit(f'{dxc} is not the release\'s ({package.DXC_VERSION}, SHA-256 {package.DXC_SHA256}): copy that one there first')
    shaders = exe.parent / 'shaders'
    work = (args.work or exe.parent.parent / 'ship-shaders-work').resolve()
    user = work / 'user'
    work.mkdir(parents=True, exist_ok=True)
    shutil.rmtree(work / 'redata', ignore_errors=True)
    shutil.copytree(REPO / 'redata', work / 'redata')

    built_from = shaders / 'built-from.txt'
    built_from.unlink(missing_ok=True)
    failed = 0
    if not args.check_only:
        shaders.mkdir(exist_ok=True)
        for old in shaders.glob('*.wks'):
            old.unlink()
        shutil.rmtree(user / 'shadercache', ignore_errors=True)
        for name, preset, settings in RUNS:
            s = run(exe, work, name, preset, settings, args, shippedShaders=False, shaderExport=shaders.as_posix())
            print(f'{name}: {s["requests"]} shaders, {s["compiled"]} compiled in {s["compileMs"] / 1000:.0f} s, {s["failed"]} failing', flush=True)
            failed += s['failed']
    files = list(shaders.glob('*.wks'))
    print(f'{shaders}: {len(files)} shaders, {sum(f.stat().st_size for f in files) / 1e6:.1f} MB', flush=True)

    logs = [log_path(work, name, 'export') for name, _, _ in RUNS]
    if not all(log.exists() for log in logs):
        sys.exit(f'no logs of the export in {work}: run it without --check-only')
    expected = expected_shaders()
    lacking = missing_shaders(expected, logs, len(files))
    print(f'the code makes {sum(expected.values())} shaders: {"NOT ALL exported" if lacking else "all exported"}', flush=True)
    if lacking:
        sys.exit('shaders of the code are not in the release\'s folder:\n  ' + '\n  '.join(lacking))
    if failed:
        sys.exit(f'{failed} shaders failed to compile (the logs in {work} name them)')

    bad = 0
    for name, preset, settings in RUNS:
        shutil.rmtree(user / 'shadercache', ignore_errors=True)
        s = run(exe, work, name, preset, settings, args, shaderCompilerText=' (another computer)')
        missing = s['requests'] - s['shipped'] - s['failed']  # compiled, or still compiling at the end
        incomplete = missing > 0 or s['failed'] > 0 or not s['shipped']
        bad += incomplete
        print(f'{name}, a first start: {s["shipped"]} of {s["requests"]} shaders from the release, {missing} missing, '
              f'{s["failed"]} failing: {"NOT COMPLETE" if incomplete else "ok"}', flush=True)
    if bad:
        sys.exit(1)
    built_from.write_text(package.shaders_stamp(exe), encoding='ascii')


if __name__ == '__main__':
    main()
