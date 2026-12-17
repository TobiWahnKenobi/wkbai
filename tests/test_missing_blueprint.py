"""Test for loading a save that names an object blueprint the game set lacks (server.cpp loadObject).

A save or map folder from another game set (a map whose game set has extra ruin blueprints) named
a CONTAINER "Ruined Barracks" the stock game set does not have; wkbai created the object with no
blueprint and crashed in GameObjBlueprint::getStartingFlags. Now the object is skipped with
everything inside it, with a warning.

Copies a save from the test game data, puts into its Neutral Player an unknown CONTAINER holding
another unknown CONTAINER (same class nested: the skip must find the outer END_CONTAINER) and a
known unit, then loads it in a short paused benchmark. Checks the warnings, that the game ran
(the benchmark report) without a crash.

Run: python tests/test_missing_blueprint.py [-v]   (WKBRE2_EXE overrides the path of wkbai.exe,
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
NAME = 'missing_blueprint.sav'

# ids above the save's NEXT_UNIQUE_ID; the inner unit's blueprint exists, but it is inside the
# skipped container, so it goes too
INJECT = (
    '\t\tCONTAINER 900001 "No Such Ruin" \n'
    '\t\t\tPOSITION 10.00 0.00 10.00 \n'
    '\t\t\tCONTAINER 900002 "No Such Ruin Either" \n'
    '\t\t\t\tPOSITION 11.00 0.00 11.00 \n'
    '\t\t\tEND_CONTAINER \n'
    '\t\t\tCHARACTER 900003 "Archer" \n'
    '\t\t\t\tPOSITION 12.00 0.00 12.00 \n'
    '\t\t\tEND_CHARACTER \n'
    '\t\tEND_CONTAINER \n'
)


def run():
    with tempfile.TemporaryDirectory() as tmp:
        saves = Path(tmp) / 'user' / 'saved' / 'Save_Games'
        saves.mkdir(parents=True)
        text = (Path(GAME) / 'saved' / 'Save_Games' / SAVE).read_text(encoding='latin-1')
        marker = re.search(r'\tPLAYER \d+ "Neutral Player" *\n', text)
        assert marker, 'no Neutral Player in ' + SAVE
        text = text[:marker.end()] + INJECT + text[marker.end():]
        (saves / NAME).write_text(text, encoding='latin-1', newline='')
        report = Path(tmp) / 'benchmark.json'
        config = {
            'gamePath': GAME,
            'gameVersion': 2,
            'userPath': str(Path(tmp) / 'user'),
            'musicEnabled': False,
            'soundEnabled': False,
            'benchmark': {'saveGame': NAME, 'warmupFrames': 30, 'frames': 30, 'paused': True,
                          'report': str(report)},
        }
        (Path(tmp) / 'wkconfig.json').write_text(json.dumps(config, indent=1))
        shutil.copytree(REPO / 'redata', Path(tmp) / 'redata')  # found next to the working directory
        p = subprocess.run([str(EXE)], cwd=tmp, capture_output=True, text=True, errors='replace', timeout=300)
        return p.returncode, p.stdout + p.stderr, report.exists()


class MissingBlueprint(unittest.TestCase):
    def test_skipped_with_children(self):
        code, out, reported = run()
        tail = out[-3000:]
        self.assertTrue('object 900001 "No Such Ruin" (CONTAINER): no such blueprint in the game set, skipped' in out,
                        'no skip warning\n' + tail)
        # the inner container went with the outer one: never looked up on its own
        self.assertFalse('object 900002' in out, 'the inner container was looked up\n' + tail)
        self.assertFalse('CRASH:' in out, tail)
        self.assertTrue(reported, 'no benchmark report: the game did not run\n' + tail)
        self.assertEqual(code, 0, tail)


if __name__ == '__main__':
    unittest.main()
