"""Tests for matchmaking (wkbai/matchmaking): two wkbai instances on this machine, one hosting,
one finding the game in the list and joining it. Loopback only ("hostBind": "127.0.0.1", the
discovery sent to 127.0.0.1), so no firewall prompt; each instance has its own user folder; the
null renderer, so no window waits on the screen (the screenshot test opens one for a moment).

    local      the local network's discovery: the guest finds the host's game (name, map,
               players, mods) and joins it; the host starts, the guest plays its position
    nakama     the same through a Nakama server (tests/nakama_mock.py, a stand-in that speaks
               the parts of Nakama's API wkbai uses): listed there, joined directly by ENet
    relay      through Nakama with "relay": "always": the game's packets go through the server
    plugin     the Epic Online Services plugin (stub without the SDK) is loaded and listed

Run: python tests/test_matchmaking.py [-v]   (WKB_NAKAMA=http://127.0.0.1:7350 uses a real Nakama
    server instead of the mock)
       (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the
    game folder; WKB_SCREENSHOT=<path.bmp> also saves the multiplayer page's game list)
"""
import json
import os
import random
import shutil
import socket
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
LEVEL = '2 Player 4 Peaks.lvl'
# (an older exe runs with its own: WKB_REDATA)
REDATA = Path(os.environ.get('WKB_REDATA', REPO / 'redata'))


_ports_given = set()


def _port_free(port):
    """free on UDP and on TCP (the host's ENet listens on UDP; a TCP-only check gave ports another
    test run held over UDP, "Hosting: could not open port")"""
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as u, socket.socket() as t:
            u.bind(('127.0.0.1', port))
            t.bind(('127.0.0.1', port))
        return True
    except OSError:
        return False


def free_port():
    # a random port from 20000-31999, below every system's dynamic range (Linux 32768-, Windows
    # and macOS 49152-): the system's own picks came from that range, where outgoing connections
    # and the TIME_WAITs of other sessions' test runs hold so many TCP ports that 100 tries could
    # all miss ("no free port"); never one this run gave already
    rng = random.SystemRandom()
    for _ in range(2000):
        port = rng.randrange(20000, 32000)
        if port not in _ports_given and _port_free(port):
            _ports_given.add(port)
            return port
    raise RuntimeError('no free port in 20000-31999 (2000 tries)')


class Instance:
    def __init__(self, root, name, config, renderer='null'):
        self.dir = Path(root) / name
        self.dir.mkdir()
        base = {
            'gamePath': GAME, 'gameVersion': 2, 'userPath': str(self.dir / 'user'), 'musicEnabled': False,
            'renderer': renderer, 'hostBind': '127.0.0.1', 'playerName': name, 'windowWidth': 1280, 'windowHeight': 720,
            'language': 'en',  # (else the system's)
        }
        # the null renderer draws nothing: its window isn't shown (a key or a click meant for another
        # program could land in it: Esc leaves a guest's lobby)
        if renderer == 'null':
            base['hiddenWindow'] = True
        base.update(config)
        # the tests stay off the internet: no STUN server (the default is a public one) and no
        # matchmaking plugins (Epic's signs in as the program starts, once it has the product's ids)
        base['matchmaking'] = {'stun': '', 'plugins': False, **base.get('matchmaking', {})}
        (self.dir / 'wkconfig.json').write_text(json.dumps(base, indent=1))
        shutil.copytree(REDATA, self.dir / 'redata')
        self.log = open(self.dir / 'log.txt', 'w+', encoding='utf-8', errors='replace')
        self.proc = subprocess.Popen([str(EXE)], cwd=self.dir, stdout=self.log, stderr=subprocess.STDOUT)

    def text(self):
        self.log.flush()
        return (self.dir / 'log.txt').read_text(encoding='utf-8', errors='replace')

    def stop(self):
        if self.proc.poll() is None:
            self.proc.kill()
            self.proc.wait()
        self.log.close()


def wait_for(check, timeout):
    end = time.time() + timeout
    while time.time() < end:
        if check():
            return True
        time.sleep(0.5)
    return False


class Matchmaking(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='wkbai-mm-')
        self.procs = []
        self.mock = None

    def tearDown(self):
        for p in self.procs:
            p.stop()
        if self.mock:
            self.mock.kill()
            self.mock.wait()
            self.mock_log.close()
        if os.environ.get('WKB_KEEP_LOGS'):
            print('logs kept in', self.tmp)
        else:
            shutil.rmtree(self.tmp, ignore_errors=True)

    def start(self, name, config, renderer='null'):
        p = Instance(self.tmp, name, config, renderer)
        self.procs.append(p)
        return p

    def nakama_server(self):
        """WKB_NAKAMA=http://127.0.0.1:7350: a real Nakama server, else the mock"""
        real = os.environ.get('WKB_NAKAMA')
        return real if real else 'http://127.0.0.1:%d' % self.start_mock()

    def start_mock(self, port=None, *options):
        port = port or free_port()
        self.mock_log = open(Path(self.tmp) / 'nakama.txt', 'w+', encoding='utf-8')
        self.mock = subprocess.Popen([sys.executable, '-I', str(REPO / 'tests' / 'nakama_mock.py'), str(port), *options],
                                     stdout=self.mock_log, stderr=subprocess.STDOUT)
        time.sleep(1)
        return port

    def mock_text(self):
        if not self.mock:
            return None
        self.mock_log.flush()
        return (Path(self.tmp) / 'nakama.txt').read_text(encoding='utf-8', errors='replace')

    def play(self, matchmaking, find, offer=(), expect_link='ENet 127.0.0.1:1234'):
        host = self.start('Host', {'matchmaking': matchmaking, 'lobbyTest': {
            'host': LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'offer': list(offer)}})
        time.sleep(2)
        guest = self.start('Guest', {'matchmaking': matchmaking, 'lobbyTest': {
            'find': find, 'chat': 'hello through ' + find, 'gameChat': 'in game through ' + find}})
        ok = wait_for(lambda: 'Server got message: Guest: in game through ' + find in host.text(), 300)
        h, g = host.text(), guest.text()
        if not ok:
            self.fail('the game was not played\n--- host\n' + h[-3000:] + '\n--- guest\n' + g[-3000:])
        listing = [l for l in g.splitlines() if l.startswith('MATCHMAKING listing ' + find + ':')]
        print('\n  ' + '\n  '.join(listing))
        self.assertTrue(listing, 'the guest listed no game of ' + find)
        self.assertIn('"Host\'s game" host "Host" map "4 Peaks (2)" players 1/2', listing[0])
        self.assertRegex(listing[0], r'password 0 running 0 version wkbai-net-\d+ mods match')
        self.assertIn('Lobby test: joining Host\'s game listed by ' + find, g)
        self.assertIn('Connected (' + expect_link, g)
        self.assertIn('Lobby: Guest joined', h)
        self.assertIn('Server got message: Guest: hello through ' + find, h)
        self.assertIn('Client: controlling player', g)
        return h, g

    def test_local(self):
        self.play({'local': {'targets': ['127.0.0.1:1234']}, 'plugins': False}, 'local')

    def test_nakama(self):
        # the local network finds nothing (no targets): the game comes through Nakama only
        mm = {'local': {'targets': []}, 'nakama': {'server': self.nakama_server()}, 'plugins': False}
        h, g = self.play(mm, 'nakama', offer=['nakama'], expect_link='Nakama, then ENet 127.0.0.1:1234')
        self.assertIn('Matchmaking: the game is offered on Nakama', h)
        n = self.mock_text()
        if n is None:
            return
        self.assertIn('storage write wkbai_games game', n)
        self.assertIn('match op 3', n.replace('match data op', 'match op'))  # the guest's addresses for the punch

    def test_relay(self):
        mm = {'local': {'targets': []}, 'nakama': {'server': self.nakama_server(), 'relay': 'always'}, 'plugins': False}
        h, g = self.play(mm, 'nakama', offer=['nakama'], expect_link='Nakama relay')
        self.assertIn('Matchmaking: a guest joins through the Nakama relay', h)
        if self.mock:
            self.assertIn('match data relayed', self.mock_text())
            self.assertIn('packets acknowledged', self.mock_text())

    def test_relay_older_side(self):
        """A relayed game with a build that doesn't acknowledge the packets' messages: both sides send
        as before, and nothing waits for an acknowledgement that never comes"""
        port = self.start_mock(None, '--no-acks')
        mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % port, 'relay': 'always'}, 'plugins': False}
        self.play(mm, 'nakama', offer=['nakama'], expect_link='Nakama relay')
        self.assertIn('match data relayed', self.mock_text())
        self.assertNotIn('packets acknowledged', self.mock_text())

    def test_damaged_listings(self):
        """Listings with numbers for texts, damaged mod lists: who looks for games goes on"""
        port = self.start_mock(None, '--damaged')
        mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % port}, 'plugins': False}
        p = self.start('Looker', {'matchmaking': mm, 'lobbyTest': {'find': 'nakama', 'findOnly': True}})
        ok = wait_for(lambda: p.proc.poll() is not None or p.text().count('MATCHMAKING listing nakama: "Damaged"') >= 2, 60)
        time.sleep(3)
        text = p.text()
        self.assertIsNone(p.proc.poll(), 'the game ended\n' + text[-3000:])
        self.assertTrue(ok, text[-3000:])

    def test_reconnect(self):
        """The server goes away and comes back: the host signs in and lists its game again"""
        port = self.start_mock()
        mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % port}, 'plugins': False}
        host = self.start('Host', {'matchmaking': mm, 'lobbyTest': {'host': LEVEL, 'startAfter': 600000, 'offer': ['nakama']}})
        self.assertTrue(wait_for(lambda: 'storage write wkbai_games game' in self.mock_text(), 90), host.text()[-3000:])
        self.mock.kill()
        self.mock.wait()
        self.mock_log.close()
        self.assertTrue(wait_for(lambda: 'Nakama: the connection to the server was lost' in host.text(), 60), host.text()[-3000:])
        self.start_mock(port)
        ok = wait_for(lambda: 'storage write wkbai_games game' in self.mock_text(), 90)
        self.assertTrue(ok and host.proc.poll() is None, host.text()[-3000:] + self.mock_text())
        self.assertEqual(host.text().count('Matchmaking: Nakama signed in at'), 2, host.text()[-3000:])

    def test_other_clock(self):
        """A server whose clock is ten minutes off this computer's, tokens that end soon, 150 listings
        of games long gone: the game that is there is found, and still after the first token's end"""
        for clock in (-600, 600):
            with self.subTest(clock=clock):
                port = self.start_mock(None, '--crowded', '--clock=%d' % clock, '--token-life=25')
                mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % port}, 'plugins': False}
                p = self.start('Looker%d' % clock, {'matchmaking': mm, 'lobbyTest': {'find': 'nakama', 'findOnly': True}})
                ok = wait_for(lambda: 'MATCHMAKING listing nakama: "Fresh"' in p.text(), 60)
                time.sleep(35)
                text = p.text()
                p.stop()
                self.mock.kill()
                self.mock.wait()
                self.mock_log.close()
                self.assertTrue(ok, text[-3000:])
                self.assertNotIn('MATCHMAKING listing nakama: "Gone"', text)
                self.assertNotIn("the games weren't listed", text)

    def test_late_server(self):
        """The server isn't there when the game starts: the host signs in once it is, and lists its game"""
        port = free_port()
        mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % port}, 'plugins': False}
        host = self.start('Host', {'matchmaking': mm, 'lobbyTest': {'host': LEVEL, 'startAfter': 600000, 'offer': ['nakama']}})
        self.assertTrue(wait_for(lambda: 'Matchmaking: Nakama sign-in failed' in host.text(), 60), host.text()[-3000:])
        self.start_mock(port)
        self.assertTrue(wait_for(lambda: 'storage write wkbai_games game' in self.mock_text(), 90), host.text()[-3000:] + self.mock_text())

    def test_quit_unanswered(self):
        """A server that takes the connection and never answers: the game still quits at once (it
        waited for the sign-in's ten seconds)"""
        with socket.socket() as silent:
            silent.bind(('127.0.0.1', 0))
            silent.listen()
            silent.settimeout(60)
            mm = {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:%d' % silent.getsockname()[1]}, 'plugins': False}
            p = self.start('Quitter', {'matchmaking': mm, 'fpsLimit': 60, 'menuTest': {'open': [], 'frames': 180}})
            asked, _ = silent.accept()
            since = time.time()
            with asked:
                p.proc.wait(60)
            took = time.time() - since
        print('\n  quit %.1f s after the server was asked' % took)
        self.assertEqual(p.proc.returncode, 0, p.text()[-3000:])
        self.assertLess(took, 8, p.text()[-3000:])

    def test_plugin(self):
        plugins = EXE.parent / 'plugins'
        if not (plugins / 'wkbai_eos.dll').exists():
            self.skipTest('no plugins/wkbai_eos.dll beside the exe')
        p = self.start('Lister', {'matchmaking': {'local': {'targets': []}, 'plugins': True}, 'lobbyTest': {'find': 'eos', 'findOnly': True}})
        ok = wait_for(lambda: 'Matchmaking: plugin Epic Online Services' in p.text(), 30)
        self.assertTrue(ok, p.text()[-2000:])

    def test_options(self):
        """The Options page's Online tab: a new server typed in and OK makes Nakama again with it"""
        server = self.nakama_server()
        p = self.start('Options', {'matchmaking': {'local': {'targets': []}, 'nakama': {'server': 'http://127.0.0.1:9'}, 'plugins': False},
                                   'menuTest': {'open': ['options.online', 'options.set=nakamaServer=' + server,
                                                         'options.set=nakamaTitle=Test League', 'options.set=nakamaServerKey=',
                                                         'options.save'], 'frames': 10 ** 7}})
        ok = wait_for(lambda: 'Matchmaking: Nakama signed in at ' + server in p.text(), 60)
        text = p.text()
        self.assertTrue(ok, text[-3000:])
        self.assertIn('Matchmaking: Nakama made again with the new settings', text)
        saved = json.loads((p.dir / 'wkconfig.json').read_text(encoding='utf-8'))['matchmaking']
        self.assertEqual(saved['nakama'], {'server': server, 'title': 'Test League'})
        self.assertEqual(saved['stun'], '')

    @unittest.skipUnless(os.environ.get('WKB_SCREENSHOT'), 'WKB_SCREENSHOT not set')
    def test_screenshot(self):
        server = self.nakama_server()
        targets = {'targets': ['127.0.0.1:1234', '127.0.0.1:1240']}
        nakama = {'server': server}
        # a game on the local network with a password, one offered on Nakama too
        self.start('Anna', {'matchmaking': {'local': targets, 'nakama': nakama, 'plugins': False},
                            'lobbyTest': {'host': LEVEL, 'startAfter': 600000, 'password': 'secret'}})
        self.start('Bertram', {'hostPort': 1240, 'matchmaking': {'local': targets, 'nakama': nakama, 'plugins': False},
                               'lobbyTest': {'host': LEVEL, 'startAfter': 600000, 'offer': ['nakama']}})
        time.sleep(6)
        shot = os.environ['WKB_SCREENSHOT']
        viewer = self.start('Viewer', {'matchmaking': {'local': targets, 'nakama': nakama, 'plugins': True},
                                       'menuTest': {'open': ['multiplayer.games'], 'frames': 900, 'screenshot': shot}},
                            renderer='diligent')
        ok = wait_for(lambda: viewer.proc.poll() is not None or Path(shot).exists(), 120)
        time.sleep(1)
        self.assertTrue(Path(shot).exists(), viewer.text()[-2000:])


if __name__ == '__main__':
    unittest.main()
