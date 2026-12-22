"""Test: the ambience (wkbai/interface/AmbientAudio.cpp, docs/engine/ambient-audio.md), phase 1.

Runs of wkbai.exe (a scratch user folder, a benchmark run: no dialogs) with WKB_TEST_AMBIENCE,
which prints what the ambience plays (AMBIENCE lines):

    1. a gale and a thunderstorm on 2 Player 4 Peaks: the sound player has its sources (Sound:
       line: well over the 64 + 8 + 1 of before), the wind plays its strong layers and not its
       calm one, thunder is heard (the storm's strikes or its distant rumbles).
    2. the same with the ambience's Wind and Thunder switched off: no wind layer plays, no
       thunder.
    3. a light wind (3 m/s): the calm layer, none of the storm's.
    Each run prints the map's waterfalls and those heard (roar and splash), where it has any.

What it cannot check: how it sounds. Listen in the game.

Run: python tests/test_ambience.py [-v]   (WKBRE2_EXE overrides the path of wkbai.exe,
    WKB_GAME_DATA the game folder)
"""
import json
import os
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
SHADERS = REPO / 'build' / 'test-shadercache'
LEVEL = '2 Player 4 Peaks.lvl'
THUNDERSTORM = 4  # EnvWeather

SOUND = re.compile(r'Sound: (\d+) mono and (\d+) stereo sources, low-pass filter (on|off)')
WIND = re.compile(r'AMBIENCE wind ([\d.]+) m/s \(gust ([\d.]+)\): low ([\d.]+) med ([\d.]+) high ([\d.]+) howl ([\d.]+) eerie ([\d.]+); weather (-?\d+)')
THUNDER = re.compile(r'AMBIENCE thunder (\S+) at (\d+) m: (near|mid|far) ([\d.]+), low ([\d.]+), lowpass ([\d.]+)')
FALLS = re.compile(r'AMBIENCE waterfalls: (\d+) on the map, flow ([\d.]+)')
FALL = re.compile(r'AMBIENCE waterfall \d+ at (\d+) m \(strength ([\d.]+), flow ([\d.]+)\): roar ([\d.]+), light ([\d.]+), blocked ([\d.]+)')


SPOT = re.compile(r'fall sound at -?\d+, -?\d+: foot ([\d.-]+), ground ([\d.-]+), heard at ([\d.-]+), ([\d.]+) out \((fall|cascade)')


def run(tmp, skirmish, environment_set=(), settings=None, warmup=4000, level=LEVEL, camera=None, bench_extra=None):
    config = {
        'gamePath': GAME,
        'gameVersion': 2,
        'userPath': str(Path(tmp) / 'user'),
        'musicEnabled': False,
        'tiltShift': 0,
        'benchmark': {'warmupFrames': warmup, 'frames': 30, 'report': str(Path(tmp) / 'benchmark.json'),
                      'saveGame': level, 'skirmishSettings': skirmish, 'environmentSet': list(environment_set)},
    }
    if camera:
        config['benchmark']['camera'] = camera
        config['benchmark']['paused'] = False
    config['benchmark'].update(bench_extra or {})
    config.update(settings or {})
    (Path(tmp) / 'wkconfig.json').write_text(json.dumps(config, indent=1))
    if not (Path(tmp) / 'redata').exists():
        shutil.copytree(REPO / 'redata', Path(tmp) / 'redata')
    # The runs share their compiled shaders (the water's alone takes minutes to compile); the game
    # checks each entry and compiles what is missing or out of date
    shaders = Path(tmp) / 'user' / 'shadercache'
    if SHADERS.exists() and not shaders.exists():
        shutil.copytree(SHADERS, shaders)
    env = dict(os.environ, WKB_TEST_AMBIENCE='1')
    out = subprocess.run([str(EXE)], cwd=tmp, env=env, capture_output=True, text=True, errors='replace', timeout=2400).stdout
    if shaders.exists():
        shutil.copytree(shaders, SHADERS, dirs_exist_ok=True)
    return out


def winds(out):
    return [tuple(float(x) for x in m.groups()) for m in WIND.finditer(out)]


@unittest.skipUnless(EXE.exists(), f'{EXE} not built')
class Ambience(unittest.TestCase):
    def test_storm(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 5},
                      [['weather', THUNDERSTORM]])
            m = SOUND.search(out)
            self.assertIsNotNone(m, 'no Sound: line\n' + out[-2000:])
            self.assertGreaterEqual(int(m.group(1)) + int(m.group(2)), 200, m.group(0))
            print('  ' + m.group(0))
            w = winds(out)
            self.assertGreater(len(w), 3, 'no AMBIENCE wind lines\n' + out[-2000:])
            for line in out.splitlines():
                if line.startswith('AMBIENCE'):
                    print('  ' + line)
            last = w[-1]
            speed, gust, low, med, high, howl, eerie, weather = last
            self.assertEqual(int(weather), THUNDERSTORM)
            self.assertGreater(speed, 10.0, 'not a gale')
            # (the layers cross-fade with the gusts: a lull may dip the strong ones for a moment)
            self.assertGreater(max(max(x[4], x[5]) for x in w[-6:]), 0.1, 'a gale without its strong wind')
            self.assertLess(low, 0.05, 'the calm layer in a gale')
            thunder = [(float(m.group(2)), m.group(3), float(m.group(4)), float(m.group(5))) for m in THUNDER.finditer(out)]
            self.assertTrue(thunder, 'no thunder in a thunderstorm')
            print('  thunder:', ', '.join(f'{k} at {d:.0f} m' for d, k, _, _ in thunder))
            for d, kind, gain, low in thunder:
                # every strike its recording by distance (near a strike, then a peal, far a rumble)
                # and our low rumble under it
                self.assertEqual(kind, 'near' if d < 1500 else 'mid' if d < 4000 else 'far', f'{kind} at {d} m')
                self.assertGreater(gain, 0.0)
                self.assertGreater(low, 0.0)
            # the original's thunder files and our own layers are found (none missing)
            missing = [l for l in out.splitlines() if l.startswith('Sound: ') and l.endswith(' not found')]
            self.assertFalse([l for l in missing if 'Ambient' in l or 'thunder' in l], missing)

    def test_switched_off(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 5},
                      [['weather', THUNDERSTORM]], {'ambienceWind': False, 'ambienceThunder': False})
            w = winds(out)
            self.assertGreater(len(w), 3, 'no AMBIENCE wind lines\n' + out[-2000:])
            self.assertTrue(all(max(x[2:7]) == 0.0 for x in w), 'wind played while switched off')
            self.assertFalse(THUNDER.search(out), 'thunder played while switched off')

    def test_calm(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'wind': 1, 'windStrength': 2}, warmup=2500)  # light: 3 m/s
            w = winds(out)
            self.assertGreater(len(w), 3, 'no AMBIENCE wind lines\n' + out[-2000:])
            speed, gust, low, med, high, howl, eerie, weather = w[-1]
            print(f'  calm: {speed:.1f} m/s, low {low:.2f}, med {med:.2f}, high {high:.2f}')
            self.assertLess(speed, 6.0)
            self.assertGreater(low + med, 0.05, 'a breeze with no sound')
            self.assertLess(high + howl, 0.02, 'a calm with the gale\'s layers')
            self.assertFalse(THUNDER.search(out), 'thunder on a calm day')


    def test_world(self):
        # Tribes Unite's coast by the big fall in a gale, by day: the sea's shore heard, the
        # buildings' own sounds (the forge, the church ...), the land's beds; no file missing
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 5},
                      [['hour', 11.0], ['weather', 0]],
                      warmup=1500, level='6 Player Tribes Unite.lvl',
                      camera=[325, 90, 690, -0.7, 0.0])
            surveys = re.findall(r'AMBIENCE survey r \d+ m \(regions (\w+);[^)]*\):([^;]*);', out)
            self.assertTrue(surveys, 'no survey lines\n' + out[-2000:])
            regions, shares = surveys[-1]
            print('  survey:', regions, shares.strip())
            self.assertEqual(regions, 'yes', 'the map regions not found')
            self.assertIn('sea shore', shares)
            beds = re.findall(r'AMBIENCE beds:([^;]*);.*buildings\' own (\d+) of (\d+)', out)
            self.assertTrue(beds)
            last, heard, candidates = beds[-1]
            print('  beds:', last.strip(), '; buildings heard', heard, 'of', candidates)
            self.assertRegex(last, r'sea (lap|waves)|surf', 'the sea not heard at its shore')
            self.assertGreater(int(heard), 0, 'no building heard')
            # the animals' calls (CC0 recordings): gulls by day at the sea's shore
            calls = re.findall(r'AMBIENCE call (\S+) at (\d+) m', out)
            print('  calls:', ', '.join(f'{f} {d} m' for f, d in calls) or 'none')
            self.assertTrue([f for f, _ in calls if f.startswith('gull')], 'no gull heard at the sea shore')
            missing = [l for l in out.splitlines() if (l.startswith('Sound: ') and l.endswith(' not found')) or l.startswith('WARNING: Sound')]
            self.assertFalse(missing, missing)

    def test_turning(self):
        # the same place on Tribes Unite's coast looked at from the camera facing one way, then the
        # other: what is heard round the camera hardly changes (the survey round the camera, not
        # round where it looks; turning turns the sounds, it does not switch them on and off)
        shares = []
        for yaw in (0.0, 3.1416):
            with tempfile.TemporaryDirectory() as tmp:
                out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 3},
                          [['hour', 11.0], ['weather', 0]],
                          warmup=600, level='6 Player Tribes Unite.lvl',
                          camera=[325, 60, 690, -0.6, yaw])
                surveys = re.findall(r'AMBIENCE survey r \d+ m \(regions \w+;[^)]*\):([^;]*);', out)
                self.assertTrue(surveys, 'no survey lines\n' + out[-2000:])
                got = dict((k.strip(), float(v)) for k, v in re.findall(r'([a-z ]+?) (\d+\.\d+)', surveys[-1]))
                print(f'  facing {yaw:.1f}:', surveys[-1].strip())
                shares.append(got)
        for bed in ('sea shore', 'open sea', 'fields', 'forest'):
            a, b = shares[0].get(bed, 0.0), shares[1].get(bed, 0.0)
            self.assertLess(abs(a - b), 0.25, f'{bed}: {a:.2f} facing one way, {b:.2f} the other')

    def test_rain(self):
        # rain on Tribes Unite's coast by day: the rain heard; no insects in any rain, some birds in
        # light rain, none in heavy rain
        for weather, name in [(2, 'rain'), (3, 'heavy rain')]:
            with tempfile.TemporaryDirectory() as tmp:
                out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 1},
                          [['hour', 12.0], ['weather', weather], ['season', 1.5]],
                          warmup=3000, level='6 Player Tribes Unite.lvl',
                          camera=[325, 90, 690, -0.7, 0.0])
                beds = re.findall(r'AMBIENCE beds:([^;]*);', out)
                self.assertTrue(beds, 'no beds lines')
                last = beds[-1]
                print(f'  {name}:', last.strip())
                heard = dict((k.strip(), float(v)) for k, v in re.findall(r'([a-z ]+?) (\d+\.\d+)', last))
                for bug in ('insects', 'cicadas', 'crickets'):
                    self.assertNotIn(bug, heard, f'{bug} heard in {name}')
                if weather == 2:
                    self.assertGreater(heard.get('rain light', 0), 0.1, 'light rain not heard')
                    self.assertGreater(heard.get('forest birds', 0), 0.0, 'no birds at all in light rain')
                else:
                    self.assertGreater(heard.get('rain heavy', 0), 0.5, 'heavy rain not heard')
                    for bird in ('forest birds', 'skylarks', 'country'):
                        self.assertNotIn(bird, heard, f'{bird} heard in heavy rain')
                missing = [l for l in out.splitlines() if l.startswith('Sound: ') and l.endswith(' not found')]
                self.assertFalse(missing, missing)

    def test_fire_and_strike(self):
        # the F2 debugger's tools (benchmark "environmentAt"): a big wildfire in the grass ahead of
        # the camera on Tribes Unite, then a lightning strike beside it: the fire front heard (a
        # big one: many patches), the strike's thunder near
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1, 'seasons': 1, 'wind': 1, 'windStrength': 1},
                      [['hour', 12.0], ['weather', 0], ['season', 1.5]],
                      warmup=3000, level='6 Player Tribes Unite.lvl',
                      camera=[200, 90, 400, -0.7, 0.0],
                      bench_extra={'environmentAt': [[1500, 'bigFire', 200, 500], [2400, 'lightning', 215, 490]]})
            lit = re.findall(r'ENVIRONMENT debug t=\d+: bigFire at \([^)]*\): (\d+) patches', out)
            self.assertTrue(lit, 'the big fire not started\n' + out[-1500:])
            print('  big fire:', lit[-1], 'patches alight')
            self.assertGreaterEqual(int(lit[-1]), 6, 'too few patches for a big front')
            fires = re.findall(r'fires (\d+) \((\d+) patches\)', out)
            self.assertTrue(fires and max(int(f) for f, _ in fires) >= 1, 'no fire front heard')
            print('  fire fronts heard:', max(int(f) for f, _ in fires), 'patches', max(int(p) for _, p in fires))
            thunder = [(float(m.group(2)), m.group(3)) for m in THUNDER.finditer(out)]
            self.assertTrue(thunder, 'no thunder from the strike')
            print('  thunder:', ', '.join(f'{k} at {d:.0f} m' for d, k in thunder))
            self.assertEqual(thunder[0][1], 'near')
            # its clap heard when the sound arrives (3 s a kilometre), not after the recording's
            # lead-in: started that far in, less the time the sound took (a frame's leeway)
            m = re.search(r'AMBIENCE thunder .*?; clap ([\d.]+) s in, started ([\d.]+) s in, heard ([\d.]+) s after', out)
            self.assertIsNotNone(m, 'no clap timing\n' + out[-1500:])
            clap, started, heard = (float(x) for x in m.groups())
            print(f'  clap {clap:.2f} s into the recording, started {started:.2f} s in, the sound {heard:.2f} s on its way')
            self.assertAlmostEqual(started, max(0.0, clap - heard), delta=0.12)
            missing = [l for l in out.splitlines() if l.startswith('Sound: ') and l.endswith(' not found')]
            self.assertFalse(missing, missing)

    def test_output_device(self):
        # the sound output (SoundPlayer.cpp): an output set that is not there (headphones
        # unplugged since) plays on the system's default, which is followed
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1}, settings={'soundDevice': 'No such output'}, warmup=100)
            m = re.search(r'Sound: output (.*)', out)
            self.assertIsNotNone(m, 'no Sound: output line\n' + out[-1500:])
            print('  ' + m.group(0))
            self.assertIn("the system's default, followed", m.group(1))
            # one chosen (another than the default, where there is one): played on it
            there = re.findall(r'Sound: an output there: (.*)', out)
            others = [n for n in there if not m.group(1).startswith(n + ' (')]
            if not others:
                return
            out = run(tmp, {'dayNight': 1}, settings={'soundDevice': others[0]}, warmup=100)
            m = re.search(r'Sound: output (.*)', out)
            print('  ' + m.group(0))
            self.assertEqual(m.group(1), others[0])

    def test_waterfall(self):
        # Tribes Unite's big fall (drawn only with the enhanced graphics): heard at its foot, in the
        # open: above the ground and the pool, not up at the lip
        with tempfile.TemporaryDirectory() as tmp:
            out = run(tmp, {'dayNight': 1, 'seasons': 1}, settings={'enhancedGraphics': True, 'waterfalls': 3},
                      warmup=600, level='6 Player Tribes Unite.lvl')
            spots = [tuple(m.groups()) for m in SPOT.finditer(out)]
            self.assertTrue(spots, 'no fall sound spots\n' + out[-2000:])
            for foot, ground, heard, _, kind in spots:
                foot, ground, heard = float(foot), float(ground), float(heard)
                print(f'  {kind}: foot {foot}, ground {ground}, heard at {heard}')
                self.assertGreaterEqual(heard, ground + 1.4, 'under the ground')
                self.assertGreaterEqual(heard, foot + 1.4, 'under the pool')
                self.assertLessEqual(heard, max(foot, ground) + 1.6, 'not at the foot')
            m = list(FALL.finditer(out))
            self.assertTrue(m, 'no AMBIENCE waterfall lines')
            self.assertGreater(float(m[-1].group(4)), 0.5, 'the big fall does not roar')
            ring = re.search(r'AMBIENCE blocking round fall 0:((?: [\d.]+)+)', out)
            self.assertIsNotNone(ring, 'no blocking probe')
            ring = [float(x) for x in ring.group(1).split()]
            print('  blocking round the fall:', ring)
            # behind its own cliff the fall is blocked, out over the water below it is not
            self.assertGreater(max(ring), 0.5, 'nothing blocks the fall from behind its cliff')
            self.assertLess(min(ring), 0.05, 'the fall blocked from every side')
            for x in m:
                self.assertTrue(0.0 <= float(x.group(6)) <= 1.0, x.group(0))


if __name__ == '__main__':
    unittest.main()
