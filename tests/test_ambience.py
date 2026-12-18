"""Test: the ambience (wkbai/interface/AmbientAudio.cpp, docs/engine/ambient-audio.md), phase 1.

Runs of wkbai.exe (a scratch user folder, a benchmark run: no dialogs) with WKB_TEST_AMBIENCE,
which prints what the ambience plays (AMBIENCE lines):

    1. a gale and a thunderstorm on 2 Player 4 Peaks: the sound player has its sources (Sound:
       line: well over the 64 + 8 + 1 of before), the wind plays its strong layers and not its
       calm one, thunder is heard (the storm's strikes or its distant rumbles).
    2. the same with the ambience's Wind and Thunder switched off: no wind layer plays, no
       thunder.
    3. a light wind (3 m/s): the calm layer, none of the storm's.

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
LEVEL = '2 Player 4 Peaks.lvl'
THUNDERSTORM = 4  # EnvWeather

SOUND = re.compile(r'Sound: (\d+) mono and (\d+) stereo sources, low-pass filter (on|off)')
WIND = re.compile(r'AMBIENCE wind ([\d.]+) m/s \(gust ([\d.]+)\): low ([\d.]+) med ([\d.]+) high ([\d.]+) howl ([\d.]+) eerie ([\d.]+); weather (-?\d+)')
THUNDER = re.compile(r'AMBIENCE thunder (\S+) at (\d+) m: gain ([\d.]+), lowpass ([\d.]+)')


def run(tmp, skirmish, environment_set=(), settings=None, warmup=4000):
    config = {
        'gamePath': GAME,
        'gameVersion': 2,
        'userPath': str(Path(tmp) / 'user'),
        'musicEnabled': False,
        'tiltShift': 0,
        'benchmark': {'warmupFrames': warmup, 'frames': 30, 'report': str(Path(tmp) / 'benchmark.json'),
                      'saveGame': LEVEL, 'skirmishSettings': skirmish, 'environmentSet': list(environment_set)},
    }
    config.update(settings or {})
    (Path(tmp) / 'wkconfig.json').write_text(json.dumps(config, indent=1))
    if not (Path(tmp) / 'redata').exists():
        shutil.copytree(REPO / 'redata', Path(tmp) / 'redata')
    env = dict(os.environ, WKB_TEST_AMBIENCE='1')
    return subprocess.run([str(EXE)], cwd=tmp, env=env, capture_output=True, text=True, errors='replace', timeout=900).stdout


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
            self.assertGreater(max(high, howl), 0.1, 'a gale without its strong wind')
            self.assertLess(low, 0.05, 'the calm layer in a gale')
            self.assertTrue(THUNDER.search(out), 'no thunder in a thunderstorm')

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


if __name__ == '__main__':
    unittest.main()
