"""The update check (wkbai/UpdateCheck.h), in real windows at low settings, each with a folder of its
own and a web server on this computer instead of GitHub ("testUpdateUrl", 127.0.0.1 only: the game
then logs a page instead of opening the browser).

    asked at the first start; Yes and No are kept, Esc asks again at the next start
    No, or no redata/updates.json in the package: never a request
    a newer version: the note, its buttons, Skip; read once a day, remembered in between
    answers of any other kind, no answer, a slow one: the menu goes on, nothing shown

Run: python tests/test_update_check.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the
game folder, WKB_SHOTS a folder for the pictures, WKB_LANG the language)
"""
import http.server
import json
import os
import shutil
import subprocess
import tempfile
import threading
import time
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
LOW = {
    'displayMode': 0, 'windowWidth': 1280, 'windowHeight': 720, 'fpsLimit': 60, 'introVideo': False, 'musicEnabled': False,
    'graphicsPresetChosen': {'preset': 'Low', 'rule': 'test'}, 'tiltShift': 0, 'antiAliasing': 0, 'bloom': False,
    'language': os.environ.get('WKB_LANG', 'en'),
}
NEWS = {'format': 1, 'version': '99.1.2', 'net': 'wkbai-net-999', 'places': ['nexus', 'github']}


class Server(http.server.ThreadingHTTPServer):
    """answers every request with .status and .body after .wait seconds; .asked: the requests"""
    daemon_threads = True

    def __init__(self):
        self.status, self.body, self.wait, self.asked = 200, json.dumps(NEWS), 0, []

        class Handler(http.server.BaseHTTPRequestHandler):
            def do_GET(self):
                self.server.asked.append((self.path, dict(self.headers)))
                time.sleep(self.server.wait)
                data = self.server.body.encode()
                try:
                    self.send_response(self.server.status)
                    self.send_header('Content-Length', str(len(data)))
                    self.end_headers()
                    self.wfile.write(data)
                except OSError:
                    pass   # (the game has quit)

            def log_message(self, *args):
                pass
        super().__init__(('127.0.0.1', 0), Handler)
        threading.Thread(target=self.serve_forever, daemon=True).start()


class UpdateCheck(unittest.TestCase):
    def setUp(self):
        self.dir = Path(tempfile.mkdtemp(prefix='wkbai_updates_'))
        shutil.copytree(REPO / 'redata', self.dir / 'redata')
        self.packaged = self.dir / 'redata' / 'updates.json'
        shutil.copy(REPO / 'packaging' / 'updates.json', self.packaged)
        self.server = Server()
        self.path = self.dir / 'wkconfig.json'

    def tearDown(self):
        self.server.shutdown()
        self.server.server_close()
        shutil.rmtree(self.dir, ignore_errors=True)

    def config(self, **settings):
        url = f'http://127.0.0.1:{self.server.server_port}/version.json'
        self.path.write_text(json.dumps(dict(LOW, gamePath=GAME, gameVersion=2, userPath=str(self.dir / 'user'), testUpdateUrl=url, **settings)), encoding='utf-8')

    def saved(self):
        return json.loads(self.path.read_text(encoding='utf-8'))

    def start(self, shot, click=None, frames=60, more=()):
        """a start; click: a point held and let go -> its log"""
        settings = self.saved()
        holds = [{'x': x, 'y': y, 'from': at, 'to': at + 3} for x, y, at in ([click + (30,)] if click else []) + list(more)]
        settings['menuTest'] = {'frames': frames, 'holds': holds, 'screenshot': str(self.dir / 'shot.bmp')}
        self.path.write_text(json.dumps(settings), encoding='utf-8')
        env = dict(os.environ, WKBAI_TITLE='wkbai test: update check')
        r = subprocess.run([str(EXE)], cwd=self.dir, stdin=subprocess.DEVNULL, capture_output=True, timeout=120, env=env)
        log = r.stdout.decode('utf-8', 'replace')
        self.assertEqual(r.returncode, 0, log[-3000:])
        self.assertNotRegex(log, 'DEVICE_REMOVED|DEVICE_HUNG|CRASH|lua error|Lua error')
        if os.environ.get('WKB_SHOTS'):
            shutil.copy(self.dir / 'shot.bmp', Path(os.environ['WKB_SHOTS']) / (shot + '.bmp'))
        return log

    # (points at 1280x720: 2/3 of FrontEndUI.lua's; found again by the pictures if a text's length moves them)
    def button(self, name):
        return tuple(int(v) for v in os.environ.get('WKB_UPDATE_' + name, POINTS[name]).split(','))

    def test_question(self):
        self.config()
        self.start('question')
        self.assertNotIn('updateCheck', self.saved(), 'saved without an answer')
        self.assertFalse(self.server.asked, 'asked GitHub before the player said yes')
        self.start('yes', self.button('YES'), 120)
        self.assertIs(self.saved()['updateCheck'], True)
        self.assertEqual(len(self.server.asked), 1)
        self.assertEqual(self.saved()['updateSkip'] if 'updateSkip' in self.saved() else None, None)

    def test_no(self):
        self.config()
        self.start('no', self.button('NO'), 120)
        self.assertIs(self.saved()['updateCheck'], False)
        self.start('after-no', frames=120)
        self.assertFalse(self.server.asked)

    def test_newer(self):
        self.config(updateCheck=True)
        log = self.start('news', frames=120)
        self.assertIn('Updates: the newest version is 99.1.2', log)
        path, headers = self.server.asked[0]
        self.assertEqual(path, '/version.json')
        self.assertLessEqual({k.lower() for k in headers}, {'connection', 'user-agent', 'host'}, 'more is sent than needed')
        self.assertEqual(headers.get('User-Agent'), 'wkbai')
        # the same day: not read again, still told; both pages, then Skip
        log = self.start('pages', self.button('NEXUS'), 120, [self.button('GITHUB') + (50,), self.button('SKIP') + (70,)])
        self.assertEqual(len(self.server.asked), 1, 'read twice in a day')
        self.assertIn('Updates: opening https://www.nexusmods.com/warriorkingsbattles/mods/3', log)
        self.assertIn('Updates: opening https://github.com/TobiWahnKenobi/wkbai/releases', log)
        self.assertEqual(self.saved()['updateSkip'], '99.1.2')
        # a day later: read again; the skipped version isn't told (no button there to click)
        settings = self.saved()
        settings['updateLast'] -= 86400
        self.path.write_text(json.dumps(settings), encoding='utf-8')
        log = self.start('skipped', self.button('NEXUS'), 120)
        self.assertEqual(len(self.server.asked), 2)
        self.assertNotIn('opening', log)

    def test_no_file(self):
        self.packaged.unlink()
        self.config(updateCheck=True, updateFound=json.dumps(NEWS))
        log = self.start('no-file', self.button('NEXUS'), 120)
        self.assertFalse(self.server.asked)
        self.assertNotIn('Updates', log)

    def test_other_answers(self):
        for name, status, body in (('missing', 404, '404: Not Found'), ('broken', 200, '{"format": 1, "vers'), ('huge', 200, 'x' * 300000),
                                   ('own', 200, json.dumps(dict(NEWS, version='0.9.0')))):
            with self.subTest(name):
                self.server.status, self.server.body, self.server.asked = status, body, []
                self.config(updateCheck=True)
                log = self.start('answer-' + name, self.button('NEXUS'), 120, [])
                self.assertEqual(len(self.server.asked), 1)
                self.assertIn('Updates: ', log)
                self.assertNotIn('opening', log)

    def test_slow_and_none(self):
        # quitting doesn't wait for a server that doesn't answer
        self.server.wait = 30
        self.config(updateCheck=True)
        self.start('warm-up', frames=2)
        begin = time.monotonic()
        self.start('slow', frames=120)
        slow = time.monotonic() - begin
        self.assertNotIn('updateLast', self.saved())
        settings = self.saved()
        settings['testUpdateUrl'] = 'http://127.0.0.1:9/version.json'   # (nobody there)
        self.path.write_text(json.dumps(settings), encoding='utf-8')
        begin = time.monotonic()
        self.start('offline', frames=120)
        self.assertLess(slow, time.monotonic() - begin + 3)
        self.assertNotIn('updateLast', self.saved(), 'offline counts as read')


POINTS = {'YES': '540,480', 'NO': '740,480', 'NEXUS': '873,350', 'GITHUB': '873,380', 'SKIP': '873,411'}

if __name__ == '__main__':
    unittest.main()
