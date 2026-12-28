"""Measures wkbai's graphics quality tiers (GraphicsPresets.h): each tier at each resolution, with
ray tracing on and off, through the test runs' "benchmark" of wkconfig.json (util/FrameStats.h):
the original level 2 Player 4 Peaks, paused, the camera held (or --camera), V-sync off.

Run it only when the computer is otherwise idle: other programs spoil the numbers.

    python -I tools/measure_presets.py --game "C:/Program Files (x86)/Steam/steamapps/common/Warrior Kings - Battles"
        [--exe C:/Dev/builds/graphics-presets/wkbai/RelWithDebInfo/wkbai.exe] [--out C:/Dev/builds/presets-measure]
        [--tiers Original,Low,Medium,High,"Very high",Ultra] [--resolutions 1920x1080,2560x1440] [--rt both|on|off]
        [--backend d3d12|vulkan] [--warmup 300] [--frames 900] [--camera x,y,z,pitch,yaw] [--hidden]
        [--fps-limit 60] [--pictures]

Writes <out>/results.json (every run's report) and <out>/results.md (a table: avg fps, frame p95/p99,
GPU p50/p95, graphics memory in use at most; the memory only with Direct3D 12). Each run's own
report and log stay in <out>/runs/. The shaders are kept in <out>/user, so only the first run
compiles them (its numbers are not affected: the warm-up comes after the load).
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TIERS = ['Original', 'Low', 'Medium', 'High', 'Very high', 'Ultra']


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--exe', default=r'C:\Dev\builds\graphics-presets\wkbai\RelWithDebInfo\wkbai.exe' if os.name == 'nt'
                    else str(REPO / 'build' / 'wkbai' / 'wkbai'))
    ap.add_argument('--game', required=True, help='the game folder (with data.bcp)')
    ap.add_argument('--game-version', type=int, default=2, help='2 Battles (default), 0 the original Warrior Kings')
    ap.add_argument('--out', default=r'C:\Dev\builds\presets-measure')
    ap.add_argument('--tiers', default=','.join(TIERS))
    ap.add_argument('--resolutions', default='1920x1080,2560x1440')
    ap.add_argument('--rt', choices=['both', 'on', 'off'], default='both', help='ray tracing (only Ultra uses it)')
    ap.add_argument('--backend', choices=['d3d12', 'vulkan'], default='d3d12')
    ap.add_argument('--level', default='2 Player 4 Peaks.lvl')
    ap.add_argument('--warmup', type=int, default=300)
    ap.add_argument('--frames', type=int, default=900)
    ap.add_argument('--camera', help='x,y,z,pitch,yaw (default: the level\'s start view)')
    ap.add_argument('--hidden', action='store_true', help='the window hidden (hiddenWindow): nothing on the screen, but the '
                    'presenting may differ from a visible window')
    ap.add_argument('--fps-limit', type=int, default=0, help='frames a second at most (0: none, for frame times; a limit spares the '
                    'graphics card where only the GPU ms and the memory count)')
    ap.add_argument('--pictures', action='store_true', help='a screenshot of each run in <out>/runs (game art: never commit it)')
    ap.add_argument('--timeout', type=int, default=900, help='seconds per run')
    a = ap.parse_args()

    exe = Path(a.exe)
    if not exe.exists():
        sys.exit(f'{exe} not found: build wkbai first')
    if not (Path(a.game) / 'data.bcp').exists():
        sys.exit(f'{a.game} has no data.bcp')
    out = Path(a.out)
    runs = out / 'runs'
    runs.mkdir(parents=True, exist_ok=True)
    work = out / 'work'
    if work.exists():
        shutil.rmtree(work)
    shutil.copytree(REPO / 'redata', work / 'redata')

    tiers = [t.strip() for t in a.tiers.split(',') if t.strip()]
    resolutions = [tuple(int(v) for v in r.lower().split('x')) for r in a.resolutions.split(',')]
    rts = {'both': [True, False], 'on': [True], 'off': [False]}[a.rt]
    results = []
    for (w, h) in resolutions:
        for tier in tiers:
            for rt in rts:
                if not rt and tier != 'Ultra' and a.rt == 'both':
                    continue  # (only Ultra traces rays: the others once)
                name = f'{tier.replace(" ", "")}_{w}x{h}' + ('' if tier != 'Ultra' else ('_rt' if rt else '_nort'))
                report = runs / f'{name}.json'
                bench = {'saveGame': a.level, 'paused': True, 'warmupFrames': a.warmup, 'frames': a.frames,
                         'report': str(report), 'preset': tier, 'rayTracing': rt}
                if a.camera:
                    bench['camera'] = [float(v) for v in a.camera.split(',')]
                config = {'gamePath': a.game, 'gameVersion': a.game_version, 'userPath': str(out / 'user'),
                          'renderer': 'diligent', 'diligentBackend': a.backend, 'enhancedGraphics': True, 'vsync': False,
                          'windowWidth': w, 'windowHeight': h, 'displayMode': 0, 'introVideo': False, 'musicEnabled': False,
                          'hiddenWindow': a.hidden, 'tiltShift': 0, 'fpsLimit': a.fps_limit, 'benchmark': bench}
                if a.pictures:
                    bench['screenshot'] = str(runs / f'{name}.bmp')
                (work / 'wkconfig.json').write_text(json.dumps(config, indent=1), encoding='utf-8')
                if report.exists():
                    report.unlink()
                print(f'{name} ...', end=' ', flush=True)
                env = dict(os.environ, PATH=str(exe.parent) + os.pathsep + os.environ.get('PATH', ''))
                env.setdefault('WKBAI_TITLE', 'Graphics quality measuring')
                try:
                    p = subprocess.run([str(exe)], cwd=work, stdin=subprocess.DEVNULL, capture_output=True, timeout=a.timeout, env=env)
                    log = p.stdout.decode('utf-8', 'replace') + p.stderr.decode('utf-8', 'replace')
                except subprocess.TimeoutExpired as e:
                    log = (e.stdout or b'').decode('utf-8', 'replace') + '\nTIMEOUT'
                (runs / f'{name}.log').write_text(log, encoding='utf-8')
                if not report.exists():
                    print('no report (see the log)')
                    results.append({'run': name, 'tier': tier, 'width': w, 'height': h, 'rayTracing': rt, 'error': 'no report'})
                    continue
                r = json.loads(report.read_text(encoding='utf-8'))
                r.pop('frameTimesMs', None)
                r.update({'run': name, 'tier': tier, 'width': w, 'height': h, 'rayTracing': rt})
                results.append(r)
                print(f'{r.get("avgFps", 0):.0f} fps, p95 {r.get("p95Ms", 0):.2f} ms, GPU p95 {r.get("gpuP95Ms", -1):.2f} ms, '
                      f'VRAM {r.get("vramMaxMB", "?")} MB ({r.get("graphicsPreset")})')

    (out / 'results.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    lines = ['| Tier | Resolution | Ray tracing | avg fps | frame p95 ms | frame p99 ms | GPU p50 ms | GPU p95 ms | VRAM max MB | detected as |',
             '|---|---|---|---|---|---|---|---|---|---|']
    for r in results:
        if 'error' in r:
            lines.append(f'| {r["tier"]} | {r["width"]}x{r["height"]} | {"on" if r["rayTracing"] else "off"} | {r["error"]} | | | | | | |')
            continue
        lines.append(f'| {r["tier"]} | {r["width"]}x{r["height"]} | {"on" if r["rayTracing"] and r.get("gpuRayTracing") else "off"} '
                     f'| {r.get("avgFps", 0):.1f} | {r.get("p95Ms", 0):.2f} | {r.get("p99Ms", 0):.2f} | {r.get("gpuP50Ms", -1):.2f} '
                     f'| {r.get("gpuP95Ms", -1):.2f} | {r.get("vramMaxMB", "-")} | {r.get("graphicsPreset", "?")} |')
    gpu = next((r.get('gpu') for r in results if r.get('gpu')), '?')
    (out / 'results.md').write_text(f'# wkbai graphics tiers on {gpu} ({a.backend})\n\n' + '\n'.join(lines) + '\n', encoding='utf-8')
    print(f'\nwritten: {out / "results.md"}, {out / "results.json"}')


if __name__ == '__main__':
    main()
