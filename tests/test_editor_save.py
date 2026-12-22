"""Test of the map editor's save when a file can't be written (a folder stands in its place, as a
full disk would have it), with wkbai's own test hook ("benchmark": {"editorFolderTest": ...}: a
stroke on the terrain, then Save map) and the null renderer: no window, no mouse.

    test_original_fails    the original's files ("editorSaveFormat": "original"): said so, and the
                           map's older .water and .wkbmap kept
    test_original_saves    nothing in the way: saved, the older map's .water and .wkbmap not left
                           beside the new one
    test_folder_fails      a .wkbai folder: said so, its older water kept

Run: python tests/test_editor_save.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the
    game folder)
"""
import re
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402

NAME = 'Editor Save Test'
OLD = b'an older map\'s\n'


class EditorSave(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix='wkbai_editorsave_'))
        self.instance = None

    def tearDown(self):
        if self.instance:
            self.instance.stop()
        shutil.rmtree(self.tmp, ignore_errors=True)

    def save(self, prepare, **config):
        """the editor's save after `prepare`(the map's folder) made what is there before it"""
        user = self.tmp / 'user'
        prepare(user / 'saved' / 'Maps')
        self.instance = i = tm.Instance(self.tmp, 'Run', dict(config, userPath=str(user), benchmark={
            'saveGame': tm.LEVEL, 'warmupFrames': 300, 'frames': 30,
            'report': str(self.tmp / 'benchmark.json'), 'editorFolderTest': {'save': NAME, 'at': [300, 300]}}))
        done = re.compile(r'EDITORFOLDER height after .*; saved (\d): (.*)')
        tm.wait_for(lambda: done.search(i.text()) or i.proc.poll() is not None, 240)
        m = done.search(i.text())
        self.assertTrue(m, 'the editor did not save\n' + i.text()[-3000:])
        self.assertEqual(list(user.rglob('*.tmp')), [], 'temporary files left')
        return m[1] == '1', m[2], user / 'saved' / 'Maps'

    @staticmethod
    def older(maps):
        folder = maps / NAME
        folder.mkdir(parents=True)
        for ext in ('.water', '.wkbmap'):
            (folder / (NAME + ext)).write_bytes(OLD)
        return folder

    def test_original_fails(self):
        ok, status, maps = self.save(lambda maps: (self.older(maps) / (NAME + '.bcm') / 'in the way').mkdir(parents=True),
                                     editorSaveFormat='original')
        self.assertFalse(ok, status)
        self.assertIn('failed', status)
        for ext in ('.water', '.wkbmap'):
            self.assertEqual((maps / NAME / (NAME + ext)).read_bytes(), OLD, ext)

    def test_original_saves(self):
        ok, status, maps = self.save(self.older, editorSaveFormat='original')
        self.assertTrue(ok, status)
        self.assertGreater((maps / NAME / (NAME + '.bcm')).stat().st_size, 1000)
        for ext in ('.water', '.wkbmap'):
            f = maps / NAME / (NAME + ext)
            self.assertFalse(f.exists() and f.read_bytes() == OLD, ext + ' of the older map left')

    def test_folder_fails(self):
        def prepare(maps):
            folder = maps / (NAME + '.wkbai')
            (folder / 'tiles.hand.json' / 'in the way').mkdir(parents=True)
            (folder / 'water.json').write_bytes(OLD)
        ok, status, maps = self.save(prepare)
        self.assertFalse(ok, status)
        self.assertIn('failed', status)
        self.assertEqual((maps / (NAME + '.wkbai') / 'water.json').read_bytes(), OLD)


if __name__ == '__main__':
    unittest.main()
