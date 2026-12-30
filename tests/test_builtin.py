"""wkbai's built-in tests (wkbai/test.cpp) that need no original game data.

Each runs in a folder of its own: a game folder with an empty data.bcp (the program asks for the
file before any test), a user folder, the repository's redata (the chronicle's phrases, the help
pages) and a wkconfig.json with "test": true; the test is chosen by its name's number in testList
(WKB_TEST), as tests/test_vfs.py does. It passes when the program ends with 0 and prints no
FAILED and no CRASH. For the builds without the game's files: CI on Linux and macOS
(.github/workflows/build-unix.yml), and anyone on Windows.

    python tests/test_builtin.py [-v]      (WKBRE2_EXE overrides the path of wkbai)
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
DEFAULT_EXE = (REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe') if os.name == 'nt' else (REPO / 'build' / 'wkbai' / 'wkbai')
EXE = Path(os.environ.get('WKBRE2_EXE', DEFAULT_EXE))

# the start of each test's name in testList: tests without data.bcp's contents
TESTS = [
    'Pathfinding',
    'PF Ray Traversal',
    'DDS textures decoded',
    'Moon phases',
    'Chronicle story',
    'Chronicle sweep',
    'Team colours of HD models',
    'Agent input',
    'Build identity',
    'Chimney smoke',
    'Environment clock',
    'Drips',
    'Wind:',
    'Help pages',
    'Waves by the wind',
    'Graphics presets',
    'Hostile relay',
    'Hostile guest JSON',
    'Frame rate limit',
    'Localization',
    'Update check',
]


def test_numbers():
    """Each test's number in testList (wkbai/test.cpp), by its name."""
    lines = (REPO / 'wkbai' / 'test.cpp').read_text(encoding='latin1').splitlines()
    start = next(i for i, l in enumerate(lines) if 'testList = {' in l)
    names = []
    for l in lines[start + 1:]:
        if l.startswith('};'):
            break
        # ({Test_X, "name"}, and an entry with a lambda of its own, the crash test)
        m = re.match(r'\s*\{.*, "(.*)"\},?\s*$', l)
        if m:
            names.append(m.group(1))
    return names


class BuiltinTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not EXE.exists():
            raise unittest.SkipTest(f'{EXE} not found; build wkbai first')
        cls.names = test_numbers()

    def run_test(self, name):
        found = [i for i, n in enumerate(self.names) if n.startswith(name)]
        self.assertEqual(len(found), 1, f'one test named "{name}..." in testList, found {len(found)}')
        number = found[0]
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp)
            (work / 'game').mkdir()
            (work / 'game' / 'data.bcp').write_bytes(b'')
            shutil.copytree(REPO / 'redata', work / 'redata')
            config = {'gamePath': str(work / 'game'), 'userPath': str(work / 'user'), 'test': True}
            (work / 'wkconfig.json').write_text(json.dumps(config), encoding='utf-8')
            env = dict(os.environ, WKB_TEST=str(number), PATH=str(EXE.parent) + os.pathsep + os.environ.get('PATH', ''))
            try:
                p = subprocess.run([str(EXE)], cwd=work, stdin=subprocess.DEVNULL, capture_output=True,
                                   timeout=180, env=env)
            except subprocess.TimeoutExpired as e:
                self.fail(f'{name}: still running after 180 s\n{(e.stdout or b"").decode("utf-8", "replace")[-3000:]}')
        out = p.stdout.decode('utf-8', 'replace') + p.stderr.decode('utf-8', 'replace')
        ran = out.split('Launch test number?', 1)[-1]
        # (Tracy's thread reads the list of loaded DLLs as the game starts; Windows refuses now and
        # then while one is being loaded, 0xc0000004: only Tracy's own symbol names miss)
        tracy = 'ERROR: SymInitialize FAILED with code 3221225476 (0xc0000004)'
        problems = [l for l in ran.splitlines() if ('FAIL' in l or 'CRASH' in l) and not l.startswith(tracy)]
        tail = '\n'.join(ran.strip().splitlines()[-30:])
        self.assertEqual(p.returncode, 0, f'{name} (test {number}) ended with {p.returncode}:\n{tail}')
        self.assertFalse(problems, f'{name} (test {number}):\n' + '\n'.join(problems[:30]))
        if '-v' in sys.argv:
            print(f'\n  {number}: {self.names[number][:70]} - {len(ran.splitlines())} lines', end='')

    def test_builtin(self):
        for name in TESTS:
            with self.subTest(name):
                self.run_test(name)


if __name__ == '__main__':
    unittest.main()
