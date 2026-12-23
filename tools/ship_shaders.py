"""Fills the release's own shaders: <build>/shaders, the folder "shaders" beside wkbai.exe, so that a new
player's first start compiles none (minutes, with Windows' own shader compiler; ShaderCache.h). To be run on
the very exe that is released, before tools/package.py or the installer; it needs the game and a graphics card
with Direct3D 12 and ray tracing (without, the ray-traced shaders are left out and are compiled by the players).

    python -I tools/ship_shaders.py --game "C:/Program Files (x86)/Steam/steamapps/common/Warrior Kings - Battles"
        [--build build/wkbai/RelWithDebInfo] [--work <folder>] [--check-only]

1. The folder is emptied and the game run at three quality tiers, with FSR 3 and with the HDR pipeline, on a map
   with water, the shaders written by "shaderExport".
2. The same runs again, each with an empty user folder, must compile nothing (a shader that fails on this
   computer is reported and not counted). They run as if this computer had other compilers and another cache
   than the first runs ("shaderCompilerText"). Exit code 1 if one did compile: don't release that folder.
3. Only then <build>/shaders/built-from.txt is written: the SHA-256 of the wkbai.exe that filled it.

The files depend on the shaders' source alone: a folder left from another build is harmless (its shaders are not
found, and compiled as without it), only useless. The runs are hidden and take a few minutes each.
"""
import argparse
import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
# name, the quality tier (the benchmark's "preset"; None: the settings alone, over the defaults), settings.
# (nearly every shader is made whatever the settings are; what differs: ray tracing, FSR 3 and the HDR targets)
RUNS = [
    ('Original', 'Original', {}),
    ('High', 'High', {}),
    ('Ultra', 'Ultra', {}),
    ('FSR 3', None, {'antiAliasing': 3, 'upscaling': 1, 'upscaler': 1}),
    ('HDR', None, {'hdrPipeline': True, 'linearLighting': True}),
]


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
    log = work / (name.replace(' ', '-').replace(',', '') + ('-export.log' if 'shaderExport' in extra else '-check.log'))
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
    ap.add_argument('--check-only', action='store_true', help='only step 2')
    args = ap.parse_args()
    exe = args.build.resolve() / 'wkbai.exe'
    if not exe.exists():
        sys.exit(f'{exe} not found: build wkbai first')
    if not (Path(args.game) / 'data.bcp').exists():
        sys.exit(f'{args.game} has no data.bcp')
    shaders = exe.parent / 'shaders'
    work = (args.work or exe.parent.parent / 'ship-shaders-work').resolve()
    user = work / 'user'
    work.mkdir(parents=True, exist_ok=True)
    shutil.rmtree(work / 'redata', ignore_errors=True)
    shutil.copytree(REPO / 'redata', work / 'redata')

    built_from = shaders / 'built-from.txt'
    built_from.unlink(missing_ok=True)
    if not args.check_only:
        shaders.mkdir(exist_ok=True)
        for old in shaders.glob('*.wks'):
            old.unlink()
        shutil.rmtree(user / 'shadercache', ignore_errors=True)
        for name, preset, settings in RUNS:
            s = run(exe, work, name, preset, settings, args, shippedShaders=False, shaderExport=shaders.as_posix())
            print(f'{name}: {s["requests"]} shaders, {s["compiled"]} compiled in {s["compileMs"] / 1000:.0f} s, {s["failed"]} failing', flush=True)
    files = list(shaders.glob('*.wks'))
    print(f'{shaders}: {len(files)} shaders, {sum(f.stat().st_size for f in files) / 1e6:.1f} MB', flush=True)

    bad = 0
    for name, preset, settings in RUNS:
        shutil.rmtree(user / 'shadercache', ignore_errors=True)
        s = run(exe, work, name, preset, settings, args, shaderCompilerText=' (another computer)')
        missing = s['requests'] - s['shipped'] - s['failed']  # compiled, or still compiling at the end
        bad += missing > 0 or not s['shipped']
        print(f'{name}, a first start: {s["shipped"]} of {s["requests"]} shaders from the release, {missing} missing, '
              f'{s["failed"]} failing: {"NOT COMPLETE" if missing > 0 or not s["shipped"] else "ok"}', flush=True)
    if bad:
        sys.exit(1)
    built_from.write_text(hashlib.sha256(exe.read_bytes()).hexdigest() + '\n', encoding='ascii')


if __name__ == '__main__':
    main()
