"""Test: a new game with day and night starts at its start hour, however long the load takes.

The user's game (2026-12-04) started at 19:20 in the rain instead of the morning: the server
loaded the level in 2 s and set its clock going, while the screen took ten minutes more (the
model shaders compiled anew), and the 20-minute day ran on meanwhile. Now the game time stands
until this computer's screen has loaded the game (Server::localLoadPending, waitForLoads).

Two runs of wkbai.exe (a scratch user folder, a benchmark run: no dialogs; a 4-minute day: 6 game hours a game
minute):

    1. a new game on 2 Player 4 Peaks, start hour 7, its load made 40 s slower ("loadingDelayMs"):
       the server's clock starts at game time ~0 (ENVIRONMENT clock starts), the first frame
       played shows 07:xx (CLOCK first playing frame); before the fix it showed about 11:00.
       It saves the game ("saveAs") 3 game seconds in.
    2. that save loaded, its load 20 s slower: the clock goes on from the saved time (no new
       start at 07:00, the game time where the save left it, not 20 s on).

Run: python tests/test_morning_start.py [-v]   (WKBRE2_EXE overrides the path of wkbai.exe,
    WKB_GAME_DATA the game folder)
"""
import json
import os
import re
import shutil
import subprocess
import tempfile
import time
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
LEVEL = '2 Player 4 Peaks.lvl'
START_HOUR = 7
DAY_MIN = 4  # a 4-minute day: 0.1 h a game second
NEW_DELAY_MS = 40000
LOAD_DELAY_MS = 20000

CLOCK = re.compile(r'CLOCK first playing frame: game time ([\d.]+), (\d+):(\d+) \(start hour (\d+)\)')
START = re.compile(r'ENVIRONMENT clock starts at game time ([\d.]+): ([\d.]+) h \(start hour (\d+)\)')


def run(tmp, benchmark):
    config = {
        'gamePath': GAME,
        'gameVersion': 2,
        'userPath': str(Path(tmp) / 'user'),
        'musicEnabled': False,
        'tiltShift': 0,
        'saveFormat': 'original',  # (the save's clock in its .env.txt beside it)
        'benchmark': dict({'warmupFrames': 3000, 'frames': 30, 'report': str(Path(tmp) / 'benchmark.json')}, **benchmark),
    }
    (Path(tmp) / 'wkconfig.json').write_text(json.dumps(config, indent=1))
    if not (Path(tmp) / 'redata').exists():
        shutil.copytree(REPO / 'redata', Path(tmp) / 'redata')  # found next to the working directory
    began = time.time()
    out = subprocess.run([str(EXE)], cwd=tmp, capture_output=True, text=True, errors='replace', timeout=900).stdout
    return out, time.time() - began


def clock(out):
    m = CLOCK.search(out)
    if not m:
        return None
    t, h, mi, start = m.groups()
    return float(t), int(h) + int(mi) / 60.0, int(start)


class MorningStart(unittest.TestCase):
    def test_new_game_then_save(self):
        with tempfile.TemporaryDirectory() as tmp:
            # 1: a new game, a slow load
            out, took = run(tmp, {'saveGame': LEVEL, 'loadingDelayMs': NEW_DELAY_MS, 'saveAs': 'morning start', 'saveAfter': 3,
                                  'skirmishSettings': {'dayNight': 1, 'dayLength': DAY_MIN, 'startHour': START_HOUR}})
            print(f'  new game: run took {took:.0f} s')
            for line in out.splitlines():
                if line.startswith(('CLOCK', 'ENVIRONMENT clock', 'Loading:', 'Saving')):
                    print('  ' + line)
            self.assertGreater(took, NEW_DELAY_MS / 1000.0, 'the load was not slowed down')
            first = clock(out)
            self.assertIsNotNone(first, 'no CLOCK line:\n' + out[-3000:])
            t, hour, start = first
            self.assertEqual(start, START_HOUR)
            m = START.search(out)
            self.assertIsNotNone(m, 'no ENVIRONMENT clock line')
            # the server's clock started when the game did: not after the 40 s of loading
            self.assertLess(float(m.group(1)), 1.0, 'the clock ran while the screen loaded')
            self.assertAlmostEqual(float(m.group(2)), START_HOUR, delta=0.05)
            # the first frame played: the start hour (a game second is 0.1 h; 40 s would be 4 h)
            self.assertLess(t, 2.0, 'game time passed while the screen loaded')
            self.assertGreaterEqual(hour, START_HOUR - 0.01)
            self.assertLess(hour, START_HOUR + 0.5, 'not the morning of the start hour')
            env = Path(tmp) / 'user' / 'saved' / 'Save_Games' / 'morning start.sav.env.txt'
            self.assertTrue(env.exists(), 'the game was not saved')
            saved = None
            for line in env.read_text().splitlines():
                if line.startswith('state '):
                    saved = float(line.split()[1])
            self.assertIsNotNone(saved)
            self.assertGreater(saved, 1.0)

            # 2: the save, a slow load: its own time, not the start hour again, not run on
            out, took = run(tmp, {'saveGame': 'morning start.sav', 'loadingDelayMs': LOAD_DELAY_MS})
            print(f'  saved game (state time {saved:.1f}): run took {took:.0f} s')
            for line in out.splitlines():
                if line.startswith(('CLOCK', 'ENVIRONMENT clock', 'Loading:', 'Saving')):
                    print('  ' + line)
            self.assertGreater(took, LOAD_DELAY_MS / 1000.0)
            self.assertIsNone(START.search(out), 'a saved game started its clock anew')
            loaded = clock(out)
            self.assertIsNotNone(loaded, 'no CLOCK line:\n' + out[-3000:])
            t2, hour2, _ = loaded
            self.assertGreaterEqual(t2, saved - 0.01)
            self.assertLess(t2, saved + 3.0, 'game time passed while the save loaded')
            expected = (START_HOUR + t2 * 24.0 / (DAY_MIN * 60.0)) % 24.0
            self.assertAlmostEqual(hour2, expected, delta=0.05)


if __name__ == '__main__':
    unittest.main()
