"""The host's map for its guests (wkbai/NetMaps.h) through the real menus: two wkbai instances on
this machine (the null renderer, loopback only, each with its own user folder, as
tests/test_lockstep.py). The host's user folder has a map folder (made and compiled by wkbai's
MapFolderNew test); the host hosts it as a lockstep game.

    test_missing   the guest has no such map: it downloads the host's (lobbyTest "downloadMap",
                   as its player's Download), the host waits for it before the start, both play
                   in step on the host's copy (the guest's netmaps\\<hash>)
    test_missing_through_nakama   the same with every packet through Nakama's relay (the mock's:
                   it ends the connection of who sends more than 4096 bytes in a message)
    test_differs   the guest has a map of that name that differs: it downloads the host's and
                   plays that, its own folder untouched
    test_same      the guest has the same map: nothing is sent
    test_join_running  a classic game (not lockstep) the host plays alone with an AI: a guest who
                   lacks the map joins it, downloads the map, then gets the game's state and the
                   AI's place

Run: python tests/test_net_maps.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the game folder)
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402

MAP = 'Net Map Test'
GAME_RUNS = 'Loading: done in'  # the host's game runs


class NetMapsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        # the map folder, made once: a user folder to copy it from
        cls.root = Path(tempfile.mkdtemp(prefix='wkbai_netmaps_'))
        cls.maker_user = cls.root / 'MakerUser'
        os.environ['WKB_TEST'] = 'MapFolderNew'
        try:
            maker = tm.Instance(cls.root, 'Maker', {'userPath': str(cls.maker_user), 'test': True, 'mapFolderNewName': MAP})
            maker.proc.wait(timeout=600)
            text = maker.text()
            maker.stop()
        finally:
            del os.environ['WKB_TEST']
        cls.folder = cls.maker_user / 'saved' / 'Maps' / (MAP + '.wkbai')
        assert 'MAPFOLDERNEW compiled 1' in text and (cls.folder / 'build' / 'map.bcm').exists(), text[-3000:]

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.root, ignore_errors=True)

    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='wkbai_netmaps_', dir=self.root)
        self.instances = []

    def tearDown(self):
        for i in self.instances:
            i.stop()

    def start(self, name, config):
        i = tm.Instance(self.tmp, name, config, renderer=os.environ.get('WKB_LOCKSTEP_RENDERER', 'null'))
        self.instances.append(i)
        return i

    def user_with_map(self, name):
        user = Path(self.tmp) / name
        shutil.copytree(self.folder, user / 'saved' / 'Maps' / (MAP + '.wkbai'))
        return user

    def play(self, guest_user, matchmaking=None):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': matchmaking or {'local': {'targets': []}}, 'plugins': False}
        host_user = self.user_with_map('HostUser')
        host = self.start('Host', dict(common, userPath=str(host_user), lockstepMultiplayer=True, lobbyTest={
            'host': MAP + '.wkbai', 'guestSlot': 2, 'startAfter': 3000, 'offer': ['nakama'] if matchmaking else []}))
        # (the guest joins at once: the host's lobby, its first look at the map in a new user
        # folder, makes the ground transitions for a minute, its connections kept up meanwhile)
        guest = self.start('Guest', dict(common, userPath=str(guest_user), lobbyTest=dict(
            {'find': 'nakama'} if matchmaking else {'join': '127.0.0.1:%d' % port}, downloadMap=True)))

        def compared():
            found = re.findall(r'LOCKSTEP host at step (\d+): (\d+) guest hashes compared', host.text())
            return (int(found[-1][0]), int(found[-1][1])) if found else (0, 0)

        ok = tm.wait_for(lambda: compared()[0] >= 1500 or 'LOCKSTEP STOP' in host.text() or 'LOCKSTEP STOP' in guest.text(), 600)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-5000:] + '\n--- guest\n' + g[-5000:]
        self.assertTrue(ok, 'the game did not reach step 1500' + tail)
        self.assertNotIn('LOCKSTEP STOP', h + g, tail)
        self.assertIn('LOCKSTEP host: every guest is ready, the game goes', h, tail)
        self.assertIn('Map: offering Maps\\%s.wkbai to the guests' % MAP, h, tail)
        step, hashes = compared()
        print('\n  host at step %d, %d guest hashes compared' % (step, hashes))
        self.assertGreater(hashes, step // 10 // 2, tail)
        return h, g, tail

    def assert_downloaded(self, h, g, tail, guest_user):
        self.assertIn('Map: sending %s' % MAP, h, tail)
        self.assertIn('Map: %s sent to Guest' % MAP, h, tail)
        self.assertRegex(g, r"Map: the host's %s received \(\d+ kB, [0-9a-f]{16}\)" % MAP, tail)
        self.assertIn("Map: the host's copy of Maps\\%s.wkbai for this game" % MAP, g, tail)
        copies = list((guest_user / 'netmaps').glob('*/%s.wkbai/build/received.hash' % MAP))
        self.assertEqual(len(copies), 1, tail)
        # the start waited for it
        self.assertLess(h.find('Map: %s sent to Guest' % MAP), h.find('LOCKSTEP host: the guests load'), tail)

    def test_missing(self):
        guest_user = Path(self.tmp) / 'GuestUser'
        h, g, tail = self.play(guest_user)
        self.assert_downloaded(h, g, tail, guest_user)

    def test_missing_through_nakama(self):
        port = tm.free_port()
        log_path = Path(self.tmp) / 'nakama.txt'
        with open(log_path, 'w', encoding='utf-8') as log:
            mock = subprocess.Popen([sys.executable, '-I', str(tm.REPO / 'tests' / 'nakama_mock.py'), str(port), '--slow'], stdout=log, stderr=subprocess.STDOUT)
        try:
            time.sleep(1)
            guest_user = Path(self.tmp) / 'GuestUser'
            h, g, tail = self.play(guest_user, {'local': {'targets': []}, 'stun': '', 'nakama': {'server': 'http://127.0.0.1:%d' % port, 'relay': 'always'}})
            self.assert_downloaded(h, g, tail, guest_user)
            self.assertIn('Matchmaking: a guest joins through the Nakama relay', h, tail)
        finally:
            mock.kill()
            mock.wait()
        served = log_path.read_text(encoding='utf-8', errors='replace')
        self.assertNotIn('message too large', served)
        # (a slow line: no more on its way than Nakama keeps waiting for a player)
        self.assertNotIn('outgoing queue full', served)

    def test_differs(self):
        guest_user = self.user_with_map('GuestUser')
        # another map of that name: its level differs (its cache still fresh)
        own = guest_user / 'saved' / 'Maps' / (MAP + '.wkbai') / 'build' / 'level.txt'
        changed = own.read_bytes() + b'\r\n// the guest\'s own\r\n'
        own.write_bytes(changed)
        h, g, tail = self.play(guest_user)
        self.assert_downloaded(h, g, tail, guest_user)
        self.assertEqual(own.read_bytes(), changed, 'the guest\'s own map changed')

    def test_same(self):
        guest_user = self.user_with_map('GuestUser')
        h, g, tail = self.play(guest_user)
        self.assertNotIn('Map: sending', h, tail)
        self.assertNotIn('Map: downloading', g, tail)
        self.assertFalse((guest_user / 'netmaps').exists(), tail)

    def test_join_running(self):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, userPath=str(self.user_with_map('HostUser')), lockstepMultiplayer=False, lobbyTest={
            'host': MAP + '.wkbai', 'solo': True, 'slots': 'H;c1|A;c2'}))
        ok = tm.wait_for(lambda: GAME_RUNS in host.text(), 600)
        self.assertTrue(ok, 'the host did not start\n--- host\n' + host.text()[-5000:])
        guest_user = Path(self.tmp) / 'GuestUser'
        guest = self.start('Guest', dict(common, userPath=str(guest_user), lobbyTest={
            'join': '127.0.0.1:%d' % port, 'downloadMap': True, 'takeSeat': 1}))
        ok = tm.wait_for(lambda: 'Client: controlling player' in guest.text(), 600)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-5000:] + '\n--- guest\n' + g[-5000:]
        self.assertTrue(ok, 'the guest did not take the place' + tail)
        self.assertIn('joins the running game', h, tail)
        self.assert_downloaded_running(h, g, tail, guest_user)

    def assert_downloaded_running(self, h, g, tail, guest_user):
        self.assertIn('Map: %s sent to Guest' % MAP, h, tail)
        self.assertRegex(g, r"Map: the host's %s received \(\d+ kB, [0-9a-f]{16}\)" % MAP, tail)
        copies = list((guest_user / 'netmaps').glob('*/%s.wkbai/build/received.hash' % MAP))
        self.assertEqual(len(copies), 1, tail)
        # the game's state waited for the map
        sent = h.find("Multiplayer: sent the running game's state to a guest")
        self.assertGreater(sent, 0, tail)
        self.assertLess(h.find('Map: %s sent to Guest' % MAP), sent, tail)


if __name__ == '__main__':
    unittest.main()
