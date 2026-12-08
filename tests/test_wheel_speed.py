"""Test for the mouse wheel's camera steps: Shift and the "Scroll speed (mouse wheel)" option.

Loads a save game from the test game data, then wkbai's own test hook ("benchmark":
{"wheelTest": [...]}) turns the wheel, with Shift held or not: no real mouse or keyboard input.
Checks, with the free camera:

    a notch moves the camera 2 m up or down (the default speed)
    Shift held: shiftScrollFactor times as far (3 by default, and a value of its own)
    wheelSpeed: that many times as far, Shift or not

Run: python tests/test_wheel_speed.py [-v]   (WKBRE2_EXE overrides the path of wkbai.exe,
    WKB_GAME_DATA the game folder, WKB_SAVE the save game in its Save_Games)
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
SAVE = os.environ.get('WKB_SAVE', 'harness30.sav')

STEPS = [{'wheel': 1}, {'wheel': 1, 'shift': True}, {'wheel': -1}, {'wheel': -1, 'shift': True}, {'wheel': 2}]

STEP = re.compile(r'WHEELTEST step (\d+) wheel (-?\d+) shift (\d) wheelSpeed ([\d.]+) shiftFactor ([\d.]+): '
                  r'camera y ([-\d.]+) -> ([-\d.]+) \(([-+\d.]+)\)')


def run(extra):
    with tempfile.TemporaryDirectory() as tmp:
        config = {
            'gamePath': GAME,
            'gameVersion': 2,
            'userPath': str(Path(tmp) / 'user'),
            'tiltShift': 0,
            'fixedCamera': False,
            'musicEnabled': False,
            'benchmark': {'saveGame': SAVE, 'warmupFrames': 300, 'frames': 30, 'paused': True,
                          'report': str(Path(tmp) / 'benchmark.json'), 'wheelTest': STEPS},
        }
        config.update(extra)
        (Path(tmp) / 'wkconfig.json').write_text(json.dumps(config, indent=1))
        shutil.copytree(REPO / 'redata', Path(tmp) / 'redata')  # found next to the working directory
        out = subprocess.run([str(EXE)], cwd=tmp, capture_output=True, text=True, errors='replace', timeout=300,
                             creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0)).stdout
    steps = []
    for line in out.splitlines():
        m = STEP.match(line)
        if m:
            g = m.groups()
            steps.append({'wheel': int(g[1]), 'shift': g[2] == '1', 'speed': float(g[3]),
                          'factor': float(g[4]), 'dy': float(g[7])})
    return out, steps


class WheelSpeed(unittest.TestCase):
    def check(self, extra, speed, factor):
        out, steps = run(extra)
        if len(steps) != len(STEPS):
            self.fail(f'{len(steps)} of {len(STEPS)} wheel steps printed:\n' + out[-3000:])
        for want, got in zip(STEPS, steps):
            print(f"  wheelSpeed {speed} shiftFactor {factor}: wheel {got['wheel']:+d} shift {got['shift']}: dy {got['dy']:+.2f}")
            self.assertEqual(got['wheel'], want['wheel'])
            self.assertEqual(got['shift'], want.get('shift', False))
            expected = want['wheel'] * 2.0 * speed * (factor if got['shift'] else 1.0)
            self.assertAlmostEqual(got['dy'], expected, delta=0.02)

    def test_default(self):
        self.check({}, 1.0, 3.0)

    def test_wheel_speed(self):
        self.check({'wheelSpeed': 2.5}, 2.5, 3.0)

    def test_slow_and_shift_factor(self):
        self.check({'wheelSpeed': 0.5, 'shiftScrollFactor': 4.0}, 0.5, 4.0)


if __name__ == '__main__':
    unittest.main()
