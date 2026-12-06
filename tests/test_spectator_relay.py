"""The spectator relay (docs/engine/spectator-relay.md): wkbai-relay and wkbai instances on this
machine (the null renderer, loopback only, each with its own user folder, as
tests/test_lockstep.py). The host hosts 2 Player 4 Peaks in lockstep with a guest; its spectators
watch through the relay.

    test_watch          the host puts the game on the relay (its key), 5 s late; a spectator
                        with the spectators' password watches from the relay (a snapshot), its
                        state checked against the host's hashes and the host's signatures of
                        them (the host key's fingerprint given as the host's chat shows it); one
                        given another fingerprint is stopped; its chat reaches the relay's
                        spectators only; a wrong password is refused; a guest of the host is sent
                        to the relay by the places screen; the players' game goes on unchanged
    test_wrong_key      a host with a wrong relay key is refused, the game goes on without it
    test_mods           a host that sends its logic mods (modPolicy 1) puts them on the relay; a
                        spectator without them gets them there, mounts them and watches
    test_direct_password  direct spectators: a guest who gives the spectators' password may only
                        watch (no place), one with the players' password may play

Run: python tests/test_spectator_relay.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKBAI_RELAY_EXE
the relay (else beside the build's wkbai), WKB_GAME_DATA the game folder)
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from datetime import datetime
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402

RELAY_EXE = Path(os.environ.get('WKBAI_RELAY_EXE', tm.EXE.parents[2] / 'relay' / tm.EXE.parent.name / 'wkbai-relay.exe'))


class Relay:
    def __init__(self, root, port, key):
        self.dir = Path(root) / 'Relay'
        self.dir.mkdir()
        self.log = open(self.dir / 'log.txt', 'w+', encoding='utf-8', errors='replace')
        args = [str(RELAY_EXE), '--port', str(port), '--bind', '127.0.0.1']
        if key:
            args += ['--key', key]
        self.proc = subprocess.Popen(args, cwd=self.dir, stdout=self.log, stderr=subprocess.STDOUT)

    def text(self):
        self.log.flush()
        return (self.dir / 'log.txt').read_text(encoding='utf-8', errors='replace')

    def stop(self):
        if self.proc.poll() is None:
            self.proc.kill()
            self.proc.wait()
        self.log.close()


def stamp(text, pattern):
    """the time of the relay's first line matching pattern"""
    for line in text.splitlines():
        if re.search(pattern, line):
            return datetime.strptime(line[:19], '%Y-%m-%d %H:%M:%S')
    return None


class SpectatorRelayTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='wkbai_relay_')
        self.instances = []

    def tearDown(self):
        for i in self.instances:
            i.stop()
        shutil.rmtree(self.tmp, ignore_errors=True)

    def start(self, name, config):
        i = tm.Instance(self.tmp, name, config, renderer=os.environ.get('WKB_LOCKSTEP_RENDERER', 'null'))
        self.instances.append(i)
        return i

    def relay(self, key):
        port = tm.free_port()
        r = Relay(self.tmp, port, key)
        self.instances.append(r)
        self.assertTrue(tm.wait_for(lambda: 'RELAY wkbai-relay-1 on' in r.text(), 20), 'the relay did not start\n' + r.text())
        return r, port

    def host_and_guest(self, relay_port, key, extra_settings=(), delay=5):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, spectatorRelay='127.0.0.1:%d' % relay_port,
                                       spectatorRelayKey=key, spectatorRelayGame='testgame', lobbyTest={
                                           'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'spectatorPassword': 'peek',
                                           'settings': ['allowSpectators=1', 'spectatorMode=1', 'spectatorDelay=%d' % delay,
                                                        'maxSpectators=3'] + list(extra_settings)}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        return host, guest, port, common

    def test_watch(self):
        relay, relay_port = self.relay('k3y')
        host, guest, port, common = self.host_and_guest(relay_port, 'k3y')
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not start' + tail)
        self.assertIn('RELAY game testgame registered', relay.text(), tail)
        self.assertIn('the game is on the spectator relay', host.text(), tail)
        # the host holds the delay: the relay gets the game's start no sooner than 5 s after it registered
        ok = tm.wait_for(lambda: 'RELAY game testgame: a snapshot at step' in relay.text() or 'RELAY game testgame: the start at step' in relay.text(), 60)
        r = relay.text()
        self.assertTrue(ok, 'the relay got no start' + tail)
        registered = stamp(r, 'RELAY game testgame registered')
        based = stamp(r, r'RELAY game testgame: (a snapshot|the start) at step')
        self.assertGreaterEqual((based - registered).total_seconds(), 4, r)

        # the host key's fingerprint, as the host's chat shows it (relay/game/key)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text())
        self.assertTrue(key, 'no host key shown' + tail)
        key = key.group(1)
        watcher = self.start('Watcher', dict(common, lobbyTest={'watch': '127.0.0.1:%d\ttestgame\t%s' % (relay_port, key), 'password': 'peek',
                                                                 'gameChat': 'watching through the relay'}))
        # another key than the host's: the relay's game isn't trusted
        forged = 'f' * 20 if key != 'f' * 20 else 'e' * 20
        other = self.start('Other', dict(common, lobbyTest={'watch': '127.0.0.1:%d\ttestgame\t%s' % (relay_port, forged), 'password': 'peek'}))
        wrong = self.start('Wrong', dict(common, lobbyTest={'watch': '127.0.0.1:%d\ttestgame' % relay_port, 'password': 'nope'}))
        ok = tm.wait_for(lambda: 'caught up at step' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 240)
        w = watcher.text()
        tail = '\n--- watcher\n' + w[-5000:] + '\n--- relay\n' + relay.text()[-3000:] + '\n--- host\n' + host.text()[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in w, 'the spectator did not catch up' + tail)
        self.assertIn('Client: watching testgame through the spectator relay, 5 s late', w, tail)
        self.assertNotIn('Menu script error', w + host.text(), tail)
        # the game as its host lists it, in the relay's welcome
        self.assertIn("Client: the relay's game: ", w, tail)
        # (its client reads the spectator's view a moment after its server caught up)
        self.assertTrue(tm.wait_for(lambda: 'Client: watching the game' in watcher.text(), 30), tail)
        w = watcher.text()
        self.assertEqual(re.findall(r'Client: controlling player (\d+)', w)[-1], '0', tail)
        # its state checked against the host's (the relay passes the host's hashes on)
        ok = tm.wait_for(lambda: 'host hashes compared, all the same' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 120)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in watcher.text(), 'no host hash compared' + tail)
        # ... and the host's signatures of them, with the key given
        self.assertIn("LOCKSTEP spectator: the host's key %s, as given" % key, watcher.text(), tail)
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 120)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in watcher.text(), 'no host signature checked' + tail)
        # the spectator given another key: stopped
        ok = tm.wait_for(lambda: 'LOCKSTEP STOP' in other.text(), 240)
        self.assertTrue(ok, 'a spectator given another key went on\n' + other.text()[-4000:])
        self.assertIn("names another key than the host's", other.text())
        # the wrong password: refused by the relay
        self.assertTrue(tm.wait_for(lambda: 'Client: the host turned us away: Wrong password' in wrong.text(), 60), wrong.text()[-3000:])
        self.assertIn('refused: Wrong password', relay.text())
        # the spectators' chat: on the relay's spectators' screens, nowhere else
        ok = tm.wait_for(lambda: 'watching through the relay' in relay.text(), 60)
        self.assertTrue(ok, 'the spectator chat did not reach the relay' + tail)
        self.assertNotIn('watching through the relay', host.text())
        self.assertNotIn('watching through the relay', guest.text())
        # a guest of the host is sent to the relay by the places screen
        seated = self.start('Seated', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'watchFromSeats': True, 'password': 'peek'}))
        ok = tm.wait_for(lambda: 'caught up at step' in seated.text() or 'LOCKSTEP STOP' in seated.text(), 240)
        s = seated.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in s, 'the guest sent to the relay did not catch up\n' + s[-5000:] + '\n--- host\n' + host.text()[-3000:])
        self.assertIn('Lobby test: watching through the spectator relay (127.0.0.1:%d|testgame|%s)' % (relay_port, key), s)
        self.assertIn("LOCKSTEP spectator: the host's key %s, as given" % key, s)
        # the players play on, in step, and the relay never held the game back
        h = host.text()
        at = max(int(x) for x in re.findall(r'LOCKSTEP host at step (\d+)', h))
        ok = tm.wait_for(lambda: any(int(x) >= at + 1500 for x in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not go on\n' + host.text()[-4000:])
        self.assertTrue(re.search(r'RELAY host: [23] spectators on the relay', host.text()), host.text()[-3000:])
        # the relay's status lists the game with its listing
        self.assertTrue(tm.wait_for(lambda: re.search(r'RELAY   game testgame: .* players', relay.text()), 70), relay.text()[-3000:])
        print('\n  spectators caught up from the relay, host hashes compared: %s' % re.findall(r'(\d+) host hashes compared', watcher.text())[-1])

    def test_wrong_key(self):
        relay, relay_port = self.relay('right')
        host, guest, port, common = self.host_and_guest(relay_port, 'wrong')
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        h = host.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on\n' + h[-4000:])
        self.assertIn('refused the game: Wrong relay key', h, h[-4000:] + relay.text())
        self.assertIn('Wrong relay key', relay.text())
        self.assertNotIn('registered', relay.text())

    def test_mods(self):
        # the host's logic mod (a game set file of its own), sent to its guests (modPolicy 1): its
        # spectators get it from the relay
        mods = Path(self.tmp) / 'HostModsFolder'
        f = mods / 'relaytest' / 'Warrior Kings Game Set' / 'relaytest.txt'
        f.parent.mkdir(parents=True)
        f.write_text('// the spectator relay test mod\n')
        relay, relay_port = self.relay('k3y')
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, modsPath=str(mods), spectatorRelay='127.0.0.1:%d' % relay_port,
                                       spectatorRelayKey='k3y', spectatorRelayGame='modgame', lobbyTest={
                                           'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000,
                                           'settings': ['allowSpectators=1', 'spectatorMode=1', 'spectatorDelay=5', 'modPolicy=1']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:] + '\n--- guest\n' + guest.text()[-2000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not start' + tail)
        self.assertTrue(tm.wait_for(lambda: "RELAY game modgame: the host's mods are here (1 mods with files" in relay.text(), 60), tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/modgame/([0-9a-f]{20})', host.text()).group(1)
        watcher = self.start('Watcher', dict(common, lobbyTest={'watch': '127.0.0.1:%d\tmodgame\t%s' % (relay_port, key)}))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 300)
        w = watcher.text()
        tail = '\n--- watcher\n' + w[-5000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in w, 'the spectator with the host mod did not watch' + tail)
        self.assertIn("Client: the host's 1 logic mods, 1 to fetch from the spectator relay", w, tail)
        self.assertIn("Mods: the host's 1 mods mounted for this game", w, tail)
        self.assertIn("RELAY game modgame: the host's mods to Watcher (1 mods, 1 files", relay.text(), tail)
        self.assertTrue((watcher.dir / 'user' / 'HostMods' / '0' / 'Warrior Kings Game Set' / 'relaytest.txt').exists(), tail)
        self.assertNotIn('Menu script error', w, tail)

    def test_direct_password(self):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'password': 'play', 'spectatorPassword': 'peek',
            'settings': ['allowSpectators=1', 'aiTakeOver=1']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'password': 'play'}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n' + host.text()[-4000:] + '\n--- guest\n' + guest.text()[-3000:])
        # the spectators' password, asking for a place: none; then it watches
        watcher = self.start('Watcher', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'password': 'peek', 'takeSeat': 1}))
        ok = tm.wait_for(lambda: 'Lobby test: taking place' in watcher.text(), 120)
        w, h = watcher.text(), host.text()
        self.assertTrue(ok, 'no places screen\n' + w[-4000:])
        self.assertIn("gave the spectators' password: it may only watch", h)
        self.assertIn('Lobby test: taking place 1 (player 0)', w, 'a place was offered to a spectator\n' + w[-3000:])
        ok = tm.wait_for(lambda: 'Client: watching the game' in watcher.text(), 240)
        self.assertTrue(ok, 'the spectator did not catch up\n' + watcher.text()[-4000:])
        # a wrong one: refused
        wrong = self.start('Wrong', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'password': 'nope'}))
        self.assertTrue(tm.wait_for(lambda: 'Client: the host turned us away: Wrong password' in wrong.text(), 60), wrong.text()[-3000:])


if __name__ == '__main__':
    unittest.main()
