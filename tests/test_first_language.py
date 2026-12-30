"""The language at the first start (Localization.h, Loc::Init), in real windows at low settings, one
at a time, each with a user folder of its own. The system's language is simulated
("testSystemLanguage"); Windows' settings aren't touched.

    a system language without a complete translation: the main menu asks, again until it is
    answered; the click is saved in wkconfig.json and the next start doesn't ask
    a complete one (redata/lang/shipped.txt, each language in it): taken and saved, no question
    settings without a language: English, the file unchanged
    test runs with "auto": no question, English, the file unchanged

Run: python tests/test_first_language.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the
game folder, WKB_SHOTS a folder for the pictures)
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
LOW = {
    'displayMode': 0, 'windowWidth': 1280, 'windowHeight': 720, 'fpsLimit': 60, 'introVideo': False, 'musicEnabled': False,
    'graphicsPresetChosen': {'preset': 'Low', 'rule': 'test'}, 'tiltShift': 0, 'antiAliasing': 0, 'bloom': False,
}
ASKED = 'the player is asked'
FIRST = 'Localization: first start'
# the second language's button on the question's screen (FrontEndUI.lua, Screens.language), at 1280x720
SECOND = {'x': 640, 'y': 181, 'from': 20, 'to': 24}


class FirstLanguage(unittest.TestCase):
    def setUp(self):
        self.dir = Path(tempfile.mkdtemp(prefix='wkbai_language_'))
        shutil.copytree(REPO / 'redata', self.dir / 'redata')
        # (no language complete, whatever the releases have; test_complete_system_language takes theirs)
        self.shipped = self.dir / 'redata' / 'lang' / 'shipped.txt'
        self.shipped.write_text('# none\n', encoding='utf-8')

    def tearDown(self):
        shutil.rmtree(self.dir, ignore_errors=True)

    def config(self, **settings):
        """the wkconfig.json's settings, as a file"""
        self.path = self.dir / 'wkconfig.json'
        text = json.dumps(dict(LOW, gamePath=GAME, gameVersion=2, userPath=str(self.dir / 'user'), **settings), indent=1)
        self.path.write_text(text, encoding='utf-8')
        return text

    def saved(self):
        return json.loads(self.path.read_text(encoding='utf-8'))

    def start(self, shot, clicks=()):
        """a start with the settings there are -> (its log, whether it saved wkconfig.json)"""
        settings = self.saved()
        settings['menuTest'] = {'frames': 60, 'holds': list(clicks), 'screenshot': str(self.dir / 'shot.bmp')}
        text = json.dumps(settings, indent=1)
        self.path.write_text(text, encoding='utf-8')
        r = subprocess.run([str(EXE)], cwd=self.dir, stdin=subprocess.DEVNULL, capture_output=True, timeout=120)
        log = r.stdout.decode('utf-8', 'replace')
        self.assertEqual(r.returncode, 0, log[-3000:])
        self.assertNotRegex(log, 'DEVICE_REMOVED|DEVICE_HUNG')
        if os.environ.get('WKB_SHOTS'):
            shutil.copy(self.dir / 'shot.bmp', Path(os.environ['WKB_SHOTS']) / (shot + '.bmp'))
        return log, self.path.read_text(encoding='utf-8') != text

    def test_asked_once(self):
        # (English, German and French on the screen, whatever other translations there are: SECOND is German)
        for po in (self.dir / 'redata' / 'lang').glob('*.po'):
            if po.name.split('.')[0] not in ('de', 'fr'):
                po.unlink()
        self.config(language='auto', testSystemLanguage='fr')
        log, _ = self.start('asked')
        self.assertIn(ASKED, log)
        self.assertEqual(self.saved()['language'], 'auto', 'saved without an answer')
        log, _ = self.start('answered', [SECOND])
        self.assertIn(ASKED, log, 'an unanswered question is asked again')
        self.assertEqual(self.saved()['language'], 'de')
        log, _ = self.start('after')
        self.assertNotIn(FIRST, log)
        self.assertIn('Localization: de,', log)

    def test_unknown_system_language(self):
        self.config(language='auto', testSystemLanguage='xx')
        self.assertIn(ASKED, self.start('unknown')[0])

    def test_complete_system_language(self):
        text = (REPO / 'redata' / 'lang' / 'shipped.txt').read_text(encoding='utf-8')
        self.shipped.write_text(text, encoding='utf-8')
        codes = [c for c in (line.split('#')[0].strip() for line in text.splitlines()) if c]
        self.assertTrue(codes, 'shipped.txt has no language')
        for code in codes:
            with self.subTest(code):
                self.config(language='auto', testSystemLanguage=code)
                log, _ = self.start('complete-' + code)
                self.assertIn(FIRST, log)
                self.assertNotIn(ASKED, log)
                self.assertEqual(self.saved()['language'], code)

    def test_settings_without_language(self):
        self.config()
        log, changed = self.start('existing')
        self.assertNotIn('Localization:', log)
        self.assertFalse(changed, 'wkconfig.json was written')

    def test_scripted_run(self):
        self.config(language='auto')
        log, changed = self.start('scripted')
        self.assertNotIn('Localization:', log)
        self.assertFalse(changed, 'wkconfig.json was written')


if __name__ == '__main__':
    unittest.main()
