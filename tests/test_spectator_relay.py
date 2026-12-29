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
    test_snapshot_refresh  the relay's base grown old (20 s of turns here, 5 minutes by default): a
                        spectator who comes gets it and the relay asks the host for a fresh
                        snapshot, which those who come later start from
    test_end_flush      the host leaves (once watched) while the relay holds 20 s: the rest goes to the relay at
                        once, played out on time; the spectator sees the game to its end
    test_relay_dropped  the relay killed in the middle of the game and started again on its port:
                        the players play on, the host puts the game on it again (same id and
                        key), the old spectator is told, a new one watches
    test_host_dropped   only the host's connection to the relay drops (cut, no word to the relay):
                        the relay keeps the game, the host takes it back (its key's signature),
                        the old spectator is told to join again, a new one watches
    test_map_download   the host plays a map of its own (made by wkbai's MapFolderNew test): the
                        relay keeps it, a spectator who lacks it downloads it there and watches
    test_direct_password  direct spectators: a guest who gives the spectators' password may only
                        watch (no place), one with the players' password may play
    test_relay_full     a relay that takes one game: the second host is refused for now and puts
                        its game on the relay by itself once the first is gone
    test_protocol       no game: wkbai-relay-probe's host and spectators send the relay what a
                        changed or broken client might (bad hellos, a map asked for while it
                        comes or twice, one too large, a mod asked for again and again, a huge
                        listing and list of mods, a line break in a name, 20000 turns for a
                        late spectator, a game that sends too much, JSON nested 100000 deep, a line break in a
                        version, thousands of 1-byte packets, the map's offer when they filled
                        maxModMB, the map sent again by a host back from a drop, a full relay); the relay
                        answers each as it should and its log has no forged line

Run: python tests/test_spectator_relay.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKBAI_RELAY_EXE
the relay (else beside the build's wkbai), WKB_GAME_DATA the game folder)
"""
import json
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
PROBE_EXE = RELAY_EXE.with_name('wkbai-relay-probe' + RELAY_EXE.suffix)


class Relay:
    def __init__(self, root, port, key, extra=(), name='Relay', config=None):
        self.dir = Path(root) / name
        self.dir.mkdir()
        if config:
            (self.dir / 'relay.json').write_text(json.dumps(config), encoding='utf-8')
        self.log = open(self.dir / 'log.txt', 'w+', encoding='utf-8', errors='replace')
        args = [str(RELAY_EXE), '--port', str(port), '--bind', '127.0.0.1'] + list(extra)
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


def host_step(host):
    """the last step the host has logged (it logs one every 1500 steps), 0 before the first"""
    return max((int(x) for x in re.findall(r'LOCKSTEP host at step (\d+)', host.text())), default=0)


def host_step_after(host, at, seconds=180):
    """waits until the host logs a step more than 1500 past at; the last step it logged"""
    tm.wait_for(lambda: host_step(host) > at + 1500, seconds)
    return host_step(host)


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

    def logs(self, *instances, chars=4000):
        """for a failure's message: each program's exit code (None: still running) and its log's end
        (read from the file: a stopped one's too)"""
        out = ''
        for i in instances:
            text = (i.dir / 'log.txt').read_text(encoding='utf-8', errors='replace')
            out += '\n--- %s, exit code %s\n%s' % (i.dir.name, i.proc.poll(), text[-chars:])
        return out

    def relay(self, key, extra=(), port=None, name='Relay', config=None):
        port = port or tm.free_port()
        r = Relay(self.tmp, port, key, extra, name, config)
        self.instances.append(r)
        self.assertTrue(tm.wait_for(lambda: 'RELAY wkbai-relay-1 on' in r.text(), 20), 'the relay did not start\n' + r.text())
        return r, port

    def host_and_guest(self, relay_port, key, extra_settings=(), delay=5, host_test=None):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, spectatorRelay='127.0.0.1:%d' % relay_port,
                                       spectatorRelayKey=key, spectatorRelayGame='testgame', lobbyTest=dict({
                                           'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'spectatorPassword': 'peek',
                                           'settings': ['allowSpectators=1', 'spectatorMode=1', 'spectatorDelay=%d' % delay,
                                                        'maxSpectators=3'] + list(extra_settings)}, **(host_test or {}))))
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

    def test_protocol(self):
        # (seconds: no game, the relay alone)
        if not PROBE_EXE.exists():
            self.skipTest('no %s' % PROBE_EXE)
        # (10 log lines an address a minute: started first, so its minute is over when the rest is)
        budget, budget_port = self.relay('', name='RelayBudget', config={'logLinesPerMinute': 10})
        run6 = subprocess.run([str(PROBE_EXE), str(budget_port), 'logbudget'], capture_output=True, text=True, timeout=60)
        # (the checks' lines all in the log: they all come from this address)
        relay, port = self.relay('', name='RelayProbe', config={'connectionsPerAddress': 64, 'maxMapMB': 1, 'maxModMB': 1, 'maxGameMB': 2,
                                                                'logLinesPerMinute': 1000000})
        checks = ['badhello', 'maplate', 'maptoolarge', 'modsonce', 'limits', 'logname', 'turns', 'gametoolarge', 'deepjson', 'lognet', 'tinyextras', 'offerkept', 'mapagain',
                  'idinuse', 'chatflood', 'badmods', 'stopped', 'restart', 'rematchproof', 'chatutf8', 'largepacket',
                  'logflood']
        run = subprocess.run([str(PROBE_EXE), str(port)] + checks, capture_output=True, text=True, timeout=120)
        full, full_port = self.relay('', name='RelayFull', config={'maxGames': 1})
        run2 = subprocess.run([str(PROBE_EXE), str(full_port), 'full'], capture_output=True, text=True, timeout=60)
        few, few_port = self.relay('', name='RelayFew', config={'connectionsPerAddress': 2})
        run3 = subprocess.run([str(PROBE_EXE), str(few_port), 'gamesperaddress', 'peersperaddress'], capture_output=True, text=True, timeout=60)
        # (random packets for 20 s: the seed in the output, WKB_FUZZ_SEED to run it again)
        fuzz, fuzz_port = self.relay('', name='RelayFuzz', config={'connectionsPerAddress': 200, 'maxGames': 4095, 'maxMapMB': 1, 'maxModMB': 1,
                                                                    'maxGameMB': 2})
        run4 = subprocess.run([str(PROBE_EXE), str(fuzz_port), 'fuzz'], capture_output=True, text=True, timeout=120)
        # (all games together, maxTotalMB: 3 MB)
        total, total_port = self.relay('', ['--host-return', '0'], name='RelayTotal', config={'connectionsPerAddress': 64, 'maxTotalMB': 3,
                                                                                            'maxMapMB': 2})
        run5 = subprocess.run([str(PROBE_EXE), str(total_port), 'totalmemory'], capture_output=True, text=True, timeout=60)
        out = (run.stdout + run.stderr + run2.stdout + run2.stderr + run3.stdout + run3.stderr + run4.stdout + run4.stderr + run5.stdout +
               run5.stderr + run6.stdout + run6.stderr)
        tail = ('\n--- probe\n' + out + '\n--- relay\n' + relay.text()[-4000:] + '\n--- full relay\n' + full.text()[-2000:] + '\n--- few relay\n' +
                few.text()[-2000:] + '\n--- fuzz relay\n' + fuzz.text()[-3000:] + '\n--- total relay\n' + total.text()[-2000:] +
                '\n--- budget relay\n' + budget.text()[-2000:])
        for check in checks + ['full', 'gamesperaddress', 'peersperaddress', 'fuzz', 'totalmemory', 'logbudget']:
            self.assertIn('PROBE %s: ok' % check, out, tail)
        self.assertEqual(run.returncode + run2.returncode + run3.returncode + run4.returncode + run5.returncode + run6.returncode, 0, tail)
        # (60 refused from one address: 10 lines, then one with the other 50 counted)
        self.assertTrue(tm.wait_for(lambda: 'lines more of what its connections did not logged' in budget.text(), 75), tail)
        self.assertEqual(budget.text().count('refused: No such game'), 10, tail)
        self.assertRegex(budget.text(), r'RELAY 127\.0\.0\.1: 50 lines more of what its connections did not logged', tail)
        # (and a host that sent its start 300 times: 10 lines of its games)
        self.assertTrue(tm.wait_for(lambda: 'lines more of what its games did not logged' in budget.text(), 75), tail)
        self.assertLess(budget.text().count(': the start at step'), 11, tail)
        self.assertGreater(budget.text().count(': the start at step'), 5, tail)
        self.assertIsNone(fuzz.proc.poll(), 'the fuzz relay ended' + tail)
        # (the logs are UTF-8: what spectators and hosts sent that isn't, '?')
        for r in (relay, fuzz):
            r.log.flush()
            try:
                (r.dir / 'log.txt').read_bytes().decode('utf-8')
            except UnicodeDecodeError as e:
                self.fail('%s: the log is not UTF-8: %s%s' % (r.dir.name, e, tail))
        # (a name's line break written as ?, not a line of its own)
        self.assertNotRegex(relay.text(), r'(?m)^RELAY forged', tail)
        self.assertIn('Eve?RELAY forged line', relay.text(), tail)
        self.assertIn('2?RELAY forged version', relay.text(), tail)
        # (a spectator told to join again when the host started the stream again: not started
        # on the new stream on its way out)
        self.assertEqual(relay.text().count('Restarter gets the start'), 1, tail)
        # (a host sending its listing and 'mods done' 300 times: the first of each in the log, a
        # listing more each 5 s)
        self.assertLessEqual(relay.text().count('the listing: LogFlood'), 2, tail)
        self.assertGreaterEqual(relay.text().count('the listing: LogFlood'), 1, tail)
        self.assertLess(relay.text().count("the host's mods are here"), 50, tail)
        self.assertIsNone(relay.proc.poll(), 'the relay ended' + tail)
        # (--help lists every relay.json setting, with its default)
        help_text = subprocess.run([str(RELAY_EXE), '--help'], capture_output=True, text=True, timeout=10).stdout
        for key in ('key', 'bind', 'port', 'maxGames', 'maxSpectators', 'maxSpectatorsPerGame', 'connectionsPerAddress', 'maxMapMB',
                    'maxModMB', 'maxGameMB', 'maxTotalMB', 'snapshotAgeSeconds', 'hostReturnSeconds', 'logLinesPerMinute'):
            self.assertIn('"%s"' % key, help_text)
        self.assertIn('default 256', help_text)
        print('\n  ' + out.strip().replace('\n', '\n  '))

    def test_relay_full(self):
        # a relay that takes one game: the second host is refused for now ("The relay is full",
        # 60 s), not for good, and puts its game on the relay once the first game is gone
        relay, relay_port = self.relay('k3y', ['--host-return', '0'], config={'maxGames': 1})
        first, first_guest, _, _ = self.host_and_guest(relay_port, 'k3y')
        self.assertTrue(tm.wait_for(lambda: 'RELAY game testgame registered' in relay.text(), 240), relay.text())
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host2', dict(common, lockstepMultiplayer=True, spectatorRelay='127.0.0.1:%d' % relay_port,
                                        spectatorRelayKey='k3y', spectatorRelayGame='second', lobbyTest={
                                            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000,
                                            'settings': ['allowSpectators=1', 'spectatorMode=1', 'spectatorDelay=5']}))
        time.sleep(2)
        guest = self.start('Guest2', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'refused the game for now: The relay is full; trying again in 60 s' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        tail = self.logs(host, guest, relay)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the second host was not refused for now' + tail)
        first.stop()
        first_guest.stop()
        self.assertTrue(tm.wait_for(lambda: 'RELAY game testgame ended' in relay.text(), 60), tail)
        ok = tm.wait_for(lambda: 'RELAY game second registered' in relay.text(), 120)
        tail = self.logs(host, guest, relay)
        self.assertTrue(ok, 'the second host did not try again' + tail)
        self.assertIn('the game is on the spectator relay', host.text(), tail)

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

    def test_snapshot_refresh(self):
        # the relay asks for a fresh snapshot when its base is more than 20 s of turns old (5
        # minutes but for the test); spectators who come after it start there
        relay, relay_port = self.relay('k3y', ['--snapshot-age', '20'])
        host, guest, port, common = self.host_and_guest(relay_port, 'k3y')
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 3000' in host.text() or 'LOCKSTEP STOP' in host.text(), 300)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not go on' + tail)
        first = [int(s) for s in re.findall(r'RELAY game testgame: (?:a snapshot|the start) at step (\d+)', relay.text())]
        self.assertTrue(first, 'the relay has no base' + tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text()).group(1)
        watch = {'watch': '127.0.0.1:%d\ttestgame\t%s' % (relay_port, key), 'password': 'peek'}
        early = self.start('Early', dict(common, lobbyTest=watch))
        ok = tm.wait_for(lambda: len(re.findall(r'RELAY game testgame: (?:a snapshot|the start) at step', relay.text())) > len(first), 120)
        r = relay.text()
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + r[-4000:]
        self.assertTrue(ok, 'no fresh snapshot came' + tail)
        self.assertIn('a fresh snapshot asked of the host', r, tail)
        self.assertRegex(host.text(), r'RELAY host: a fresh snapshot for the relay at step \d+', tail)
        fresh = int(re.findall(r'RELAY game testgame: a snapshot at step (\d+)', r)[-1])
        self.assertGreater(fresh, first[0] + 20 * 50 - 1, tail)
        # (the one who asked started from the old base; who comes now, from the fresh one)
        late = self.start('Late', dict(common, lobbyTest=watch))
        for w in (early, late):
            ok = tm.wait_for(lambda: 'host signatures checked, all the host' in w.text() or 'LOCKSTEP STOP' in w.text(), 300)
            self.assertTrue(ok and 'LOCKSTEP STOP' not in w.text(), 'a spectator did not watch\n' + w.text()[-4000:] + tail)
        self.assertIn('RELAY game testgame: Late gets the snapshot at step %d' % fresh, relay.text(), relay.text()[-3000:])
        self.assertRegex(relay.text(), r'RELAY game testgame: Early gets (the snapshot|the start) at step %d ' % first[-1])
        print('\n  the relay started at step %d, a fresh snapshot at step %d' % (first[0], fresh))

    def test_end_flush(self):
        # the host leaves once its spectator watches, while the relay holds the last 20 s: they go
        # to the relay at once ('Q'), which plays them out on time; its spectators see the game to
        # its end (the host leaves when the test writes leave_file: not at a fixed step, as a
        # first start in a new user folder can take minutes, making the ground's transitions)
        leave_file = Path(self.tmp) / 'host-leaves'
        relay, relay_port = self.relay('k3y')
        host, guest, port, common = self.host_and_guest(relay_port, 'k3y', delay=20, host_test={'leaveFile': str(leave_file)})
        ok = tm.wait_for(lambda: 'RELAY game testgame: the start at step' in relay.text() or 'RELAY game testgame: a snapshot at step' in relay.text(), 180)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok, 'the relay got no game' + tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text()).group(1)
        # (joined with the address as the host's chat gives it)
        watcher = self.start('Watcher', dict(common, lobbyTest={'join': '127.0.0.1:%d/testgame/%s' % (relay_port, key), 'password': 'peek'}))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in watcher.text(), 'the spectator did not watch\n' + watcher.text()[-4000:] + tail)
        leave_file.write_text('')
        ok = tm.wait_for(lambda: "RELAY host: the game's last" in host.text(), 240)
        h = host.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- relay\n' + relay.text()[-3000:] + '\n--- watcher\n' + watcher.text()[-3000:]
        self.assertTrue(ok, 'the host did not leave the relay' + tail)
        leave = int(re.search(r'Lobby test: the host leaves the game at step (\d+)', h).group(1))
        held = int(re.search(r"RELAY host: the game's last (\d+) packets sent to the relay", h).group(1))
        self.assertGreater(held, 50, tail)
        self.assertNotIn('the relay did not confirm', h, tail)
        ok = tm.wait_for(lambda: 'RELAY game testgame ended' in relay.text(), 90)
        r = relay.text()
        self.assertTrue(ok, 'the relay never ended the game' + tail)
        left, ended = stamp(r, 'RELAY game testgame: the host left'), stamp(r, 'RELAY game testgame ended')
        self.assertRegex(r, r'RELAY game testgame: the host left \((\d{2,}) packets still held', tail)
        # (played out on time: the last of it 20 s after it was played)
        self.assertGreaterEqual((ended - left).total_seconds(), 12, r[-3000:])
        # the spectator saw the game to the step the host left at
        ok = tm.wait_for(lambda: 'LOCKSTEP STOP' in watcher.text(), 60)
        w = watcher.text()
        self.assertTrue(ok, 'the spectator was not told the game ended\n' + w[-4000:])
        stop = re.search(r'LOCKSTEP STOP at step (\d+): (.*)', w)
        self.assertIn("the game's host left", stop.group(2), w[-3000:])
        self.assertGreaterEqual(int(stop.group(1)), leave, w[-3000:])
        print('\n  %d packets held at the end, played out %d s after the host left, the spectator stopped at step %s'
              % (held, (ended - left).total_seconds(), stop.group(1)))

    def test_relay_dropped(self):
        # the relay goes away in the middle of the game (killed) and comes back on its port: the
        # players play on; the host finds it again and puts the game on it again (the same id, the
        # same key); its spectators were told, a new one watches
        relay, relay_port = self.relay('k3y')
        host, guest, port, common = self.host_and_guest(relay_port, 'k3y')
        ok = tm.wait_for(lambda: 'RELAY game testgame: the start at step' in relay.text() or 'RELAY game testgame: a snapshot at step' in relay.text(), 180)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok, 'the relay got no game' + tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text()).group(1)
        watch = {'watch': '127.0.0.1:%d\ttestgame\t%s' % (relay_port, key), 'password': 'peek'}
        before = self.start('Before', dict(common, lobbyTest=watch))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in before.text() or 'LOCKSTEP STOP' in before.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in before.text(), 'the first spectator did not watch\n' + before.text()[-4000:] + tail)
        # the relay gone (a spectator may watch before the host has logged its first step)
        tm.wait_for(lambda: host_step(host) > 0, 120)
        at = host_step(host)
        relay.stop()
        ok = tm.wait_for(lambda: 'RELAY host: lost the spectator relay' in host.text() or "RELAY host: the spectator relay 127.0.0.1:%d said nothing" % relay_port in host.text()
                         or 'RELAY host: the spectator relay said nothing for too long' in host.text(), 120)
        self.assertTrue(ok, 'the host did not notice the relay was gone\n' + host.text()[-4000:])
        ok = tm.wait_for(lambda: 'LOCKSTEP STOP' in before.text(), 120)
        self.assertTrue(ok, 'the spectator was not told the relay was gone\n' + before.text()[-4000:])
        self.assertIn("the spectator relay's connection was lost", before.text())
        # back on its port: the host puts the game on it again
        again, _ = self.relay('k3y', port=relay_port, name='Relay2')
        ok = tm.wait_for(lambda: 'RELAY game testgame registered' in again.text(), 90)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay again\n' + again.text()[-3000:]
        self.assertTrue(ok, 'the host did not put the game on the relay again' + tail)
        self.assertTrue(tm.wait_for(lambda: 'RELAY game testgame: a snapshot at step' in again.text(), 60), 'no snapshot on the relay again' + tail)
        self.assertEqual(re.findall(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text())[-1], key, tail)
        after = self.start('After', dict(common, lobbyTest=watch))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in after.text() or 'LOCKSTEP STOP' in after.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in after.text(), 'a spectator of the relay again did not watch\n' + after.text()[-4000:] + tail)
        # the players' game went on all along
        h = host.text()
        self.assertNotIn('LOCKSTEP STOP', h + guest.text(), tail)
        self.assertGreater(host_step_after(host, at), at + 1500, tail)
        print('\n  the relay gone at step %d; the game on it again, a new spectator watches' % at)

    def test_host_dropped(self):
        # only the host's connection to the relay drops (lobbyTest "dropRelayFile": cut at once,
        # no word to the relay, as a lost network): the relay keeps the game (hostReturnSeconds,
        # its spectators wait); the host connects again in 10 s and takes the game back with its
        # key's signature of the relay's nonce; its new start (another "you") starts the old
        # spectator over (told to join again); a new one watches; the players play on
        relay, relay_port = self.relay('k3y')
        drop = Path(self.tmp) / 'drop-relay'
        host, guest, port, common = self.host_and_guest(relay_port, 'k3y', host_test={'dropRelayFile': str(drop)})
        ok = tm.wait_for(lambda: 'RELAY game testgame: the start at step' in relay.text() or 'RELAY game testgame: a snapshot at step' in relay.text(), 180)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:]
        self.assertTrue(ok, 'the relay got no game' + tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', host.text()).group(1)
        watch = {'watch': '127.0.0.1:%d\ttestgame\t%s' % (relay_port, key), 'password': 'peek'}
        before = self.start('Before', dict(common, lobbyTest=watch))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in before.text() or 'LOCKSTEP STOP' in before.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in before.text(), 'the first spectator did not watch\n' + before.text()[-4000:] + tail)
        # the host's connection cut (a spectator may watch before the host has logged its first step)
        tm.wait_for(lambda: host_step(host) > 0, 120)
        at = host_step(host)
        drop.write_text('drop')
        ok = tm.wait_for(lambda: "Lobby test: the host's relay connection drops" in host.text(), 30)
        self.assertTrue(ok, 'the host did not drop its relay connection\n' + host.text()[-4000:])
        ok = tm.wait_for(lambda: 'RELAY game testgame: the host is back' in relay.text(), 90)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-4000:] + '\n--- before\n' + before.text()[-2000:]
        self.assertTrue(ok, 'the host did not take its game back' + tail)
        h = host.text()
        self.assertNotIn('refused the game', h, tail)
        self.assertEqual(len(re.findall(r'RELAY host: the game is on the spectator relay 127\.0\.0\.1:\d+ as "testgame"', h)), 2, tail)
        self.assertEqual(re.findall(r'watch it as 127\.0\.0\.1:\d+/testgame/([0-9a-f]{20})', h)[-1], key, tail)
        ok = tm.wait_for(lambda: 'RELAY game testgame: the host started the stream again: 1 spectators join again' in relay.text(), 90)
        self.assertTrue(ok, "the host's new start did not reach the relay" + tail)
        ok = tm.wait_for(lambda: 'LOCKSTEP STOP' in before.text(), 60)
        self.assertTrue(ok, 'the old spectator was not told\n' + before.text()[-4000:] + tail)
        self.assertIn('lost the host for a moment', before.text(), tail)
        # the game stayed on the relay: never ended, nothing refused
        r = relay.text()
        self.assertNotIn('RELAY game testgame ended', r, tail)
        self.assertNotIn('the host did not come back', r, tail)
        stale = 'its old connection dropped' in r
        after = self.start('After', dict(common, lobbyTest=watch))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in after.text() or 'LOCKSTEP STOP' in after.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in after.text(), 'a spectator after the host came back did not watch\n' + after.text()[-4000:] + tail)
        # the players' game went on all along
        h = host.text()
        self.assertNotIn('LOCKSTEP STOP', h + guest.text(), tail)
        self.assertGreater(host_step_after(host, at), at + 1500, tail)
        print("\n  the host's connection cut at step %d; the host took the game back (%s), a new spectator watches"
              % (at, 'the relay still had the old connection' if stale else 'the relay had noticed the drop'))

    def test_map_download(self):
        # the host's own map (a map folder, made by wkbai's MapFolderNew test, as
        # tests/test_net_maps.py): the relay keeps it; a spectator who lacks it downloads it there
        # (lobbyTest "downloadMap", as its player's Download), then watches on that copy
        name = 'Relay Map Test'
        maker_user = Path(self.tmp) / 'MakerUser'
        os.environ['WKB_TEST'] = 'MapFolderNew'
        try:
            maker = tm.Instance(self.tmp, 'Maker', {'userPath': str(maker_user), 'test': True, 'mapFolderNewName': name})
            maker.proc.wait(timeout=600)
            made = maker.text()
            maker.stop()
        finally:
            del os.environ['WKB_TEST']
        folder = maker_user / 'saved' / 'Maps' / (name + '.wkbai')
        self.assertTrue('MAPFOLDERNEW compiled 1' in made and (folder / 'build' / 'map.bcm').exists(), made[-3000:])
        users = {}
        for who in ('HostUser', 'GuestUser'):
            users[who] = Path(self.tmp) / who
            shutil.copytree(folder, users[who] / 'saved' / 'Maps' / (name + '.wkbai'))
        relay, relay_port = self.relay('k3y')
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, userPath=str(users['HostUser']), lockstepMultiplayer=True,
                                       spectatorRelay='127.0.0.1:%d' % relay_port, spectatorRelayKey='k3y', spectatorRelayGame='mapgame',
                                       lobbyTest={'host': name + '.wkbai', 'guestSlot': 2, 'startAfter': 3000,
                                                  'settings': ['allowSpectators=1', 'spectatorMode=1', 'spectatorDelay=5']}))
        guest = self.start('Guest', dict(common, userPath=str(users['GuestUser']), lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'RELAY host: the map is on the relay' in host.text() or 'LOCKSTEP STOP' in host.text(), 600)
        tail = '\n--- host\n' + host.text()[-4000:] + '\n--- relay\n' + relay.text()[-3000:] + '\n--- guest\n' + guest.text()[-2000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the map did not go to the relay' + tail)
        # (a map folder in a new user folder: the guest makes its ground transitions first, minutes)
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 600)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not start' + tail)
        ok = tm.wait_for(lambda: 'RELAY game mapgame: a snapshot at step' in relay.text() or 'RELAY game mapgame: the start at step' in relay.text(), 120)
        self.assertTrue(ok, 'the relay got no game' + tail)
        key = re.search(r'watch it as 127\.0\.0\.1:\d+/mapgame/([0-9a-f]{20})', host.text()).group(1)
        watcher_user = Path(self.tmp) / 'WatcherUser'
        watcher = self.start('Watcher', dict(common, userPath=str(watcher_user), lobbyTest={
            'watch': '127.0.0.1:%d\tmapgame\t%s' % (relay_port, key), 'downloadMap': True}))
        ok = tm.wait_for(lambda: 'host signatures checked, all the host' in watcher.text() or 'LOCKSTEP STOP' in watcher.text(), 600)
        w = watcher.text()
        tail = '\n--- watcher\n' + w[-5000:] + '\n--- relay\n' + relay.text()[-3000:] + '\n--- host\n' + host.text()[-2000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in w, 'the spectator did not watch on the downloaded map' + tail)
        self.assertRegex(relay.text(), r'RELAY game mapgame: the map to Watcher \(\d+ kB\)', tail)
        self.assertRegex(w, r"Map: the host's %s received \(\d+ kB, [0-9a-f]{16}\)" % name, tail)
        self.assertEqual(len(list((watcher_user / 'netmaps').glob('*/%s.wkbai/build/received.hash' % name))), 1, tail)
        # (the game came after the map)
        r = relay.text()
        self.assertLess(r.find('the map to Watcher'), r.find('Watcher gets'), tail)
        print('\n  the map downloaded from the relay: %s' % re.search(r'the map to Watcher \((\d+ kB)\)', r).group(1))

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
