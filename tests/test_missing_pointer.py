"""Test for rules that name a pointer picture nobody brings (window.cpp WndCreateCursor).

A player's mod had a command with CURSOR "interface\\c_paralys2.tga" but no such picture: wkbai 0.9.2
stopped at the start with a fatal error. Now the game's normal pointer is used, with a warning.

Adds such a command to a copy of one of wkbai's own rule files, then loads a save in a short paused
benchmark. Checks the warning and that the game ran (the benchmark report) without a crash. Also
that the program doesn't hold the folder it was built in (the player's error message showed it).

Run: python tests/test_missing_pointer.py [-v]   (WKBRE2_EXE overrides the path of wkbai.exe,
    WKB_GAME_DATA the game folder, WKB_SAVE the save game in its Save_Games)
"""
import json
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
SAVE = os.environ.get('WKB_SAVE', 'harness30.sav')
RULES = 'King of the Hill.cpp'
COMMAND = '\nCOMMAND "Test Missing Pointer"\n\tCURSOR "interface\\c_no_such_pointer.tga"\nEND_COMMAND\n'


def run():
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        saves = tmp / 'user' / 'saved' / 'Save_Games'
        saves.mkdir(parents=True)
        shutil.copy(Path(GAME) / 'saved' / 'Save_Games' / SAVE, saves / SAVE)
        shutil.copytree(REPO / 'redata', tmp / 'redata')  # found next to the working directory
        rules = next((tmp / 'redata').rglob(RULES))
        rules.write_text(rules.read_text(encoding='latin-1') + COMMAND, encoding='latin-1')
        report = tmp / 'benchmark.json'
        (tmp / 'wkconfig.json').write_text(json.dumps({
            'gamePath': GAME, 'gameVersion': 2, 'userPath': str(tmp / 'user'),
            'musicEnabled': False, 'soundEnabled': False,
            'displayMode': 0, 'windowWidth': 1280, 'windowHeight': 720, 'fpsLimit': 60,
            'benchmark': {'saveGame': SAVE, 'preset': 'Low', 'warmupFrames': 30, 'frames': 30, 'paused': True,
                          'report': str(report)},
        }, indent=1))
        p = subprocess.run([str(EXE)], cwd=tmp, capture_output=True, text=True, errors='replace', timeout=300)
        return p.returncode, p.stdout + p.stderr, report.exists()


class MissingPointer(unittest.TestCase):
    def test_normal_pointer_instead(self):
        code, out, reported = run()
        tail = out[-3000:]
        self.assertIn('pointer picture "interface\\c_no_such_pointer.tga" not found', out, tail)
        self.assertNotIn('CRASH:', out, tail)
        self.assertTrue(reported, 'no benchmark report: the game did not run\n' + tail)
        self.assertEqual(code, 0, tail)

    def test_no_build_folder_in_the_program(self):
        data = EXE.read_bytes().lower()
        # (the folder itself, and those of the libraries built with it, wherever they are)
        for folder in {str(REPO).lower(), REPO.as_posix().lower(), '\\diligentcore\\graphics', '\\tracy-src\\'}:
            for encoding in ('latin-1', 'utf-16le'):
                at = data.find(folder.encode(encoding))
                self.assertEqual(at, -1, data[max(at, 0):at + 200])


if __name__ == '__main__':
    unittest.main()
