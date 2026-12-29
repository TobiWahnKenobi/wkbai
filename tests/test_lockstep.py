"""Lockstep multiplayer through the real menus: two wkbai instances on this machine (the null
renderer, loopback only, each with its own user folder, as tests/test_matchmaking.py). The host
has "lockstepMultiplayer" on and hosts 2 Player 4 Peaks; the guest joins by address. Every
computer then runs the game itself (Server::LockNet): the guest's own server is set up from the
host's start, both play the host's turns, the host compares the guest's state hashes.

    test_play   the guest sets the game up, both play a minute in step (the host's "hashes
                compared" lines, no "LOCKSTEP STOP"), the guest's chat in the game reaches the
                host through a turn

Run: python tests/test_lockstep.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the game folder)
"""
import os
import re
import shutil
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402


def suspend(pid, on):
    """the whole process stops (as a computer frozen) or goes on"""
    import ctypes
    ntdll = ctypes.windll.ntdll
    h = ctypes.windll.kernel32.OpenProcess(0x0800, False, pid)  # PROCESS_SUSPEND_RESUME
    (ntdll.NtSuspendProcess if on else ntdll.NtResumeProcess)(h)
    ctypes.windll.kernel32.CloseHandle(h)


class LockstepTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='wkbai_lockstep_')
        self.instances = []

    def tearDown(self):
        for i in self.instances:
            i.stop()
        shutil.rmtree(self.tmp, ignore_errors=True)

    def start(self, name, config):
        # WKB_LOCKSTEP_RENDERER=diligent: real windows (a game drawn on the screen), else none
        i = tm.Instance(self.tmp, name, config, renderer=os.environ.get('WKB_LOCKSTEP_RENDERER', 'null'))
        self.instances.append(i)
        return i

    def test_play(self):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={
            'join': '127.0.0.1:%d' % port, 'gameChat': 'in the lockstep game', 'gameChatFlood': 8,
            'gameMessageFlood': 25000}))

        def compared():
            found = re.findall(r'LOCKSTEP host at step (\d+): (\d+) guest hashes compared', host.text())
            return (int(found[-1][0]), int(found[-1][1])) if found else (0, 0)

        ok = tm.wait_for(lambda: compared()[0] >= 3000 or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok, 'the game did not reach step 3000' + tail)
        self.assertNotIn('LOCKSTEP STOP', h, tail)
        self.assertNotIn('LOCKSTEP STOP', g, tail)
        self.assertIn('LOCKSTEP host: every guest is ready, the game goes', h, tail)
        self.assertIn('the game set up as the host\'s', g, tail)
        step, hashes = compared()
        print('\n  host at step %d, %d guest hashes compared' % (step, hashes))
        self.assertGreater(hashes, step // 10 // 2, tail)
        self.assertIn('Server got message: Guest: in the lockstep game', h, tail)
        self.assertIn('Client: controlling player', g, tail)
        # a burst of 9 lines of 400 letters: the host takes 5 (each cut to 250 bytes), the other 4 dropped, the guest told
        floods = re.findall(r'Server got message: (Guest: flood \d+ w*)', h)
        self.assertEqual(len(floods), 4, tail)
        self.assertTrue(all(len(f) == 250 for f in floods), [len(f) for f in floods])
        self.assertEqual(h.count("Multiplayer: client 1's chat line dropped"), 4, tail)
        self.assertIn('Client chat: (Too many lines at once: wait a moment.)', g, tail)
        # a changed client's flood of messages for the turns (25000 and one of 1000 bytes): the host
        # drops what is past its burst (20000) before any turn, the game plays on the same everywhere
        dropped = [int(n) for n in re.findall(r"guest \d+'s message dropped \(\d+ bytes; (\d+) dropped so far\)", h)]
        self.assertTrue(dropped, 'no message dropped' + tail)

    # a guest whose own options that change the game are not its host's ("Improved mixed formations" in the
    # options menu, two of the config's); the host puts a mixed formation together ("gameFormation")
    def own_options(self, keep):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'gameFormation': True}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, improvedFormations=False, formationsFaceAttacks=True, threatAvoidance=True,
                                         lobbyTest={'join': '127.0.0.1:%d' % port, 'keepOwnOptions': keep}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 3000' in host.text() or 'LOCKSTEP STOP' in host.text()
                         or 'out of sync' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok, 'the game did not reach step 3000' + tail)
        self.assertRegex(h, r'Lobby test: a formation of \d+ units of [2-9] kinds', tail)
        self.assertIn("LOCKSTEP guest: the host's options: improvedFormations 1, formationsFaceAttacks 0, threatAvoidance 0", g, tail)
        return h, tail

    def test_own_options(self):
        """it plays by the host's, in step"""
        h, tail = self.own_options(False)
        self.assertNotIn('LOCKSTEP STOP', h, tail)
        self.assertNotIn('out of sync', h, tail)

    def test_own_options_noticed(self):
        """keeping its own, as before 2026-12-25 ("keepOwnOptions"), it goes out of sync: the test above can fail"""
        h, tail = self.own_options(True)
        self.assertIn('out of sync', h, tail)

    def test_languages(self):
        """a German host and an English guest, with AI Generals: the same game on both (the host
        compares the guest's state hashes), whatever the language"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, language='de', lockstepMultiplayer=True, lobbyTest={
            'host': '6 Player Tribes Unite.lvl', 'guestSlot': 2, 'startAfter': 3000, 'aiGeneral': 'Kingmaker Player'}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, language='en', lobbyTest={'join': '127.0.0.1:%d' % port}))

        def compared():
            found = re.findall(r'LOCKSTEP host at step (\d+): (\d+) guest hashes compared', host.text())
            return (int(found[-1][0]), int(found[-1][1])) if found else (0, 0)

        ok = tm.wait_for(lambda: compared()[0] >= 6000 or 'LOCKSTEP STOP' in host.text(), 400)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok, 'the game did not reach step 6000' + tail)
        self.assertNotIn('LOCKSTEP STOP', h + g, tail)
        self.assertNotIn('differs', h + g, tail)
        self.assertRegex(h, r"Localization: de, \d+ texts, \d+ of the original's", tail)
        self.assertNotIn('Localization: de,', g, tail)
        self.assertIn('A:Kingmaker Player', h, tail)
        step, hashes = compared()
        print('\n  German host, English guest: step %d, %d guest hashes compared' % (step, hashes))
        self.assertGreater(hashes, step // 10 // 2, tail)

    def test_save_start(self):
        # a save game of a two humans' skirmish (made by wkbai's LockstepGuest test in the host's user folder)
        user = str(Path(self.tmp) / 'HostUser')
        os.environ['WKB_TEST'] = 'LockstepGuest'
        os.environ['WKB_LS_MAKESAVE'] = '1'
        try:
            maker = self.start('Maker', {'userPath': user, 'test': True})
            maker.proc.wait(timeout=300)
        finally:
            del os.environ['WKB_TEST']
            del os.environ['WKB_LS_MAKESAVE']
        self.assertIn('LSGUEST save made:', maker.text())
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, userPath=user, lobbyTest={'load': 'wkbai lockstep start.sav', 'loadGuests': 1}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok, 'the saved game did not go on' + tail)
        self.assertNotIn('LOCKSTEP STOP', h, tail)
        self.assertIn('Save game: player 1030 to client 1', h, tail)
        self.assertIn('the game set up as the host\'s', g, tail)
        self.assertIn('Client: controlling player 1030', g, tail)

    def test_leave_and_rejoin(self):
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000}))
        time.sleep(2)
        first = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + first.text()[-3000:])
        # the first guest's computer goes away: an AI General takes its player
        first.stop()
        ok = tm.wait_for(lambda: 'an AI General takes over' in host.text(), 90)
        self.assertTrue(ok, 'no AI took over\n--- host\n' + host.text()[-3000:])
        # another joins the running game, takes that place, catches up and plays
        second = self.start('Late', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 1}))
        ok = tm.wait_for(lambda: 'caught up at step' in second.text() or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), second.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- late guest\n' + g[-4000:]
        self.assertTrue(ok, 'the late guest did not catch up' + tail)
        at = int(re.findall(r'caught up at step (\d+)', g)[-1])
        ok = tm.wait_for(lambda: any(int(s) >= at + 1500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), second.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- late guest\n' + g[-4000:]
        self.assertTrue(ok, 'the game did not go on' + tail)
        self.assertNotIn('LOCKSTEP STOP', h, tail)
        self.assertIn('LOCKSTEP host: guest 2 is ready', h, tail)
        self.assertIn('Client: controlling player', g, tail)
        print('\n  the late guest caught up at step %d' % at)

    def test_dropped_and_join_again(self):
        """the guest's computer stops (suspended) longer than "lockstepDropStalledAfter": the host
        drops it, an AI General plays its side; the guest's "Join again" gets it back in the game"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lockstepDropStalledAfter=3, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 1,
                                                            'rejoinWhenDropped': True}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        suspend(guest.proc.pid, True)
        time.sleep(7)
        suspend(guest.proc.pid, False)
        again = lambda: guest.text().split('joining the game again', 1)[1] if 'joining the game again' in guest.text() else ''
        ok = tm.wait_for(lambda: 'caught up at step' in again() or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok, 'the guest did not come back' + tail)
        self.assertIn('held the game back too long', h, tail)
        self.assertIn('Lobby test: Join again', g, tail)
        at = int(re.findall(r'caught up at step (\d+)', g)[-1])
        ok = tm.wait_for(lambda: any(int(s) >= at + 1000 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        h = host.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on\n--- host\n' + h[-4000:])
        # (read now: the guest logs that it caught up before the host hears of it)
        self.assertIn('LOCKSTEP host: guest 2 is ready', h)
        print('\n  dropped, joined again and caught up at step %d' % at)

    def test_host_leaves(self):
        # the host's computer goes: the guest saves the game ("lockstepSaveOnHostLeft"); that player
        # hosts the save, another joins, and they play on
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        host.stop()
        ok = tm.wait_for(lambda: re.search(r'the game saved to .*\\(Host left [^\\]*)\.sav', guest.text()), 90)
        g = guest.text()
        self.assertTrue(ok, 'the guest saved nothing\n--- guest\n' + g[-3000:])
        name = re.findall(r'the game saved to .*\\(Host left [^\\]*)\.sav', g)[-1]
        self.assertIn('lost its connection to it; it is saved as', g)
        print('\n  the guest saved "%s"' % name)
        guest.stop()
        # the guest's player hosts the save (its user folder), a new guest joins
        port2 = tm.free_port()
        common2 = {'hostPort': port2, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        user = str(Path(self.tmp) / 'Guest' / 'user')
        # (the same players: the save's lobby gives each their place by name)
        resumed = self.start('Resumer', dict(common2, userPath=user, playerName='Guest', lobbyTest={'load': name + '.sav', 'loadGuests': 1}))
        time.sleep(2)
        other = self.start('Other', dict(common2, playerName='Host', lobbyTest={'join': '127.0.0.1:%d' % port2}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in resumed.text() or 'LOCKSTEP STOP' in resumed.text(), 240)
        h, o = resumed.text(), other.text()
        tail = '\n--- resumed host\n' + h[-4000:] + '\n--- other\n' + o[-4000:]
        self.assertTrue(ok, 'the saved game did not go on' + tail)
        self.assertNotIn('LOCKSTEP STOP', h, tail)
        self.assertIn('the game set up as the host\'s', o, tail)
        self.assertIn('Client: controlling player', o, tail)

    def test_connection_lost_and_join_again(self):
        """the guest's connection is gone for longer than the host waits for a silent guest (15 s;
        "lockstepDropStalledAfter" 0, so not dropped as too slow first): the host plays on with an
        AI General, the guest sees the host gone (saves the game) and "Join again" gets it back"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lockstepDropStalledAfter=0, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 1,
                                                            'rejoinWhenDropped': True}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        suspend(guest.proc.pid, True)
        ok = tm.wait_for(lambda: 'an AI General takes over' in host.text(), 90)
        time.sleep(2)
        suspend(guest.proc.pid, False)
        self.assertTrue(ok, 'the host did not let the silent guest go\n--- host\n' + host.text()[-3000:])
        again = lambda: guest.text().split('joining the game again', 1)[1] if 'joining the game again' in guest.text() else ''
        ok = tm.wait_for(lambda: 'caught up at step' in again() or 'LOCKSTEP STOP' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the guest did not come back' + tail)
        self.assertIn('lost its connection to it', g, tail)
        self.assertIn('Lobby test: Join again', g, tail)
        at = int(re.findall(r'caught up at step (\d+)', g)[-1])
        ok = tm.wait_for(lambda: any(int(s) >= at + 1000 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        h = host.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on\n--- host\n' + h[-4000:])
        print('\n  the connection lost, joined again and caught up at step %d' % at)

    def test_frozen_guest_others_stay(self):
        """one of two guests freezes for 30 s (the game waits for it; "lockstepDropStalledAfter" 60,
        so it is let go after 15 s of silence): only it leaves, the other guest, which had no turn to
        play all that time, stays in the game"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': '6 Player Tribes Unite.lvl', 'guestSlots': [2, 3], 'startAfter': 3000}))
        time.sleep(2)
        first = self.start('First', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        time.sleep(1)
        second = self.start('Second', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 300)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not start\n--- host\n' + host.text()[-3000:])
        suspend(first.proc.pid, True)
        time.sleep(30)
        suspend(first.proc.pid, False)
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 4500' in host.text() or 'LOCKSTEP STOP' in host.text(), 240)
        h, b = host.text(), second.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- second\n' + b[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on' + tail)
        self.assertEqual(h.count('says nothing for 15 s'), 1, tail)
        self.assertEqual(h.count('an AI General takes over'), 1, tail)
        self.assertNotIn('lost its connection', b, tail)
        print('\n  the frozen guest let go after 15 s, the other stayed')

    def test_host_leaves_finished_game(self):
        """the game is over (the host's player won: REMOVE_MULTIPLAYER_PLAYER, through the turns on
        every computer), then the host leaves: the guest says the game is over, saves nothing and
        offers no "Join again\""""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'gameCommand': '!REMOVE_MULTIPLAYER_PLAYER FINDER_SELF'}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'FINISHED' in guest.text() and 'LOCKSTEP host at step 1500' in host.text(), 240)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-3000:] + '\n--- guest\n' + g[-3000:]
        self.assertTrue(ok, 'the host\'s player did not finish on the guest' + tail)
        self.assertRegex(g, r'FINISHED t=[\d.]+ player \d+ won', tail)
        host.stop()
        ok = tm.wait_for(lambda: 'the game is over and the host left it' in guest.text(), 90)
        g = guest.text()
        self.assertTrue(ok, 'the guest did not see the game over\n--- guest\n' + g[-3000:])
        self.assertNotIn('the game saved to', g)
        print('\n  the game over, the host left: no save')

    def test_recorded_and_replayed(self):
        """the host records the game (a guest, 4 AI Generals, the guest's chat), its program is killed
        at 90 s (the recording never stopped: on the disk every 5 s); the recording, replayed on
        another computer, plays to its end with every recorded hash the same"""
        import json
        import struct
        import subprocess
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': '6 Player Tribes Unite.lvl', 'guestSlot': 2, 'startAfter': 3000,
            'aiGeneral': 'Siz the Dead Kingmaker', 'settings': ['recordGame=1']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'gameChat': 'guest says hi'}))
        # (600 s: lockstep goes at the slower computer's pace, and a machine busy with other tests
        # played these 90 s of six players well below real time)
        began = time.time()
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 4500' in host.text() or 'LOCKSTEP STOP' in host.text(), 600)
        steps = re.findall(r'LOCKSTEP host at step (\d+)', host.text())
        print('\n  the game reached step %s in %.0f s' % (steps[-1] if steps else 0, time.time() - began))
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the game did not go on\n--- host\n' + host.text()[-3000:]
                        + '\n--- guest\n' + guest.text()[-3000:])
        guest.stop()
        host.stop()
        recs = list((Path(self.tmp) / 'Host' / 'user' / 'saved' / 'Recordings').iterdir())
        self.assertEqual(len(recs), 1)
        # the guest recorded the game too (the same turns): its recording, replayed the same way
        guest_recs = list((Path(self.tmp) / 'Guest' / 'user' / 'saved' / 'Recordings').iterdir())
        self.assertEqual(len(guest_recs), 1, 'the guest recorded nothing')
        self.replay_check(guest_recs[0], 'GuestReplayer')
        # the guest's messages are in it, and the hashes
        data = (recs[0] / 'events.bin').read_bytes()
        at, hashes, guest_messages = 8 + 4 * data[7], 0, 0
        while at < len(data):
            t = data[at:at + 1]
            at += 1
            if t == b'S':
                at += 9
            elif t == b'M':
                client, length = struct.unpack_from('<BH', data, at)
                guest_messages += client == 1
                at += 3 + length
            elif t == b'R':
                at += 10
            elif t == b'H':
                hashes += 1
                at += 12
            else:
                self.fail('the recording is damaged at byte %d' % at)
        self.assertGreater(hashes, 350)  # 90 s: 450, but the last seconds
        self.assertGreater(guest_messages, 0)
        host_ms = self.replay_check(recs[0], 'Replayer')
        print('\n  recorded %d hashes and %d guest messages; the host\'s replayed to %s ms, the guest\'s too, all the same'
              % (hashes, guest_messages, host_ms))

    def test_guests_record_alone(self):
        """the host records nothing; a guest and a late spectator with "recordJoinedGames" record the
        game on their own computers (the spectator from where it joined); both replay to their end"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'settings': ['allowSpectators=1']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, recordJoinedGames=True, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:])
        watcher = self.start('Watcher', dict(common, recordJoinedGames=True, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 0}))
        ok = tm.wait_for(lambda: 'caught up at step' in watcher.text() or 'LOCKSTEP STOP' in host.text(), 240)
        self.assertTrue(ok and 'LOCKSTEP STOP' not in host.text(), 'the spectator did not catch up\n--- watcher\n' + watcher.text()[-3000:])
        at = int(re.findall(r'caught up at step (\d+)', watcher.text())[-1])
        ok = tm.wait_for(lambda: any(int(s) >= at + 1500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text())), 240)
        self.assertTrue(ok)
        for i in (watcher, guest, host):
            i.stop()
        self.assertFalse((Path(self.tmp) / 'Host' / 'user' / 'saved' / 'Recordings').exists(), 'the host recorded')
        lengths = []
        for name in ('Guest', 'Watcher'):
            recs = list((Path(self.tmp) / name / 'user' / 'saved' / 'Recordings').iterdir())
            self.assertEqual(len(recs), 1, name + ' recorded nothing')
            lengths.append(int(self.replay_check(recs[0], name + 'Replayer')))
        self.assertGreater(lengths[0], lengths[1])  # the spectator's starts where it joined
        print('\n  the guest\'s recording %d ms, the late spectator\'s %d ms, both replayed the same' % tuple(lengths))

    def replay_check(self, rec, folder):
        """a recording replayed in a folder of its own (8x, no window): to its end, every hash the same"""
        import json
        import subprocess
        rp = Path(self.tmp) / folder
        (rp / 'user' / 'saved' / 'Recordings').mkdir(parents=True)
        shutil.copytree(rec, rp / 'user' / 'saved' / 'Recordings' / rec.name)
        shutil.copytree(tm.REPO / 'redata', rp / 'redata')
        (rp / 'wkconfig.json').write_text(json.dumps({
            'gamePath': tm.GAME, 'gameVersion': 2, 'userPath': str(rp / 'user'), 'musicEnabled': False, 'soundEnabled': False,
            'renderer': 'null', 'benchmark': {'replay': rec.name, 'replaySpeed': 8, 'warmupFrames': 600, 'replayToEnd': True, 'frames': 5,
                                               'report': str(rp / 'bench.json')}}, indent=1))
        out = subprocess.run([str(tm.EXE)], cwd=rp, capture_output=True, text=True, errors='replace', timeout=900).stdout
        played = re.findall(r'REPLAY frame \d+: played \S+ of \S+ \((\d+) of (\d+) ms\)', out)
        self.assertTrue(played, folder + ': the replay did not play\n' + out[-3000:])
        self.assertEqual(played[-1][0], played[-1][1], folder + ': the replay did not reach the end')
        self.assertNotIn('REPLAY DESYNC', out, folder + ': ' + '\n'.join(l for l in out.splitlines() if 'DESYNC' in l))
        self.assertNotIn('fingerprint differs', out, folder)
        return played[-1][1]

    def test_spectator(self):
        """a spectator joins the running game ("allowSpectators"): it catches up, its state is
        checked as a guest's, it plays nobody; it leaves and the game goes on (no AI takes over)"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000, 'settings': ['allowSpectators=1']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        watcher = self.start('Watcher', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 0,
                                                                'gameChat': 'watching now'}))
        ok = tm.wait_for(lambda: 'caught up at step' in watcher.text() or 'LOCKSTEP STOP' in host.text(), 240)
        h, w = host.text(), watcher.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- watcher\n' + w[-4000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the spectator did not catch up' + tail)
        self.assertIn('Lobby test: taking place 0', w, tail)
        self.assertIn('Client: watching the game', w, tail)
        # (the host's server shows it the host's player's view first; its own game then gives it none)
        self.assertEqual(re.findall(r'Client: controlling player (\d+)', w)[-1], '0', tail)
        at = int(re.findall(r'caught up at step (\d+)', w)[-1])
        before = int(re.findall(r'(\d+) guest hashes compared', h)[-1]) if re.findall(r'(\d+) guest hashes compared', h) else 0
        ok = tm.wait_for(lambda: any(int(s) >= at + 1500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        h = host.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on with the spectator' + tail)
        after = int(re.findall(r'(\d+) guest hashes compared', h)[-1])
        # two guests' hashes now: the player's and the spectator's (150 a step of 1500 each)
        self.assertGreater(after - before, 250, tail)
        # the spectator's chat: relayed by the host to the spectators (its own screen), not a turn:
        # no player's screen shows it, no player's server plays it
        w, g = watcher.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-3000:] + '\n--- watcher\n' + w[-4000:]
        self.assertIn("Multiplayer: spectators' chat (to 1): Watcher (spectators): watching now", h, tail)
        self.assertIn('Client chat: Watcher (spectators): watching now', w, tail)
        self.assertNotIn('Client chat: Watcher (spectators)', h, tail)
        self.assertNotIn('watching now', g, tail)
        watcher.stop()
        ok = tm.wait_for(lambda: any(int(s) >= at + 4500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                         or 'LOCKSTEP STOP' in host.text(), 240)
        h = host.text()
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on after the spectator left\n--- host\n' + h[-4000:])
        self.assertNotIn('an AI General takes over', h)
        print('\n  the spectator caught up at step %d, its hashes checked (%d), left' % (at, after - before))

    def test_banks_held(self):
        """the cloud cover's unevenness held at 200 % ("weatherBanks", the environment panel's Cloud banks):
        the guest that set the game up and a spectator joining the running game both get the held
        value (the environment message's byte after the cover's), and the game stays in step"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000,
            'settings': ['allowSpectators=1', 'dayNight=1', 'seasons=1', 'weatherBanks=200']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        watcher = self.start('Watcher', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 0}))
        ok = tm.wait_for(lambda: 'caught up at step' in watcher.text() or 'LOCKSTEP STOP' in host.text(), 240)
        at = int(re.findall(r'caught up at step (\d+)', watcher.text())[-1]) if ok and 'LOCKSTEP STOP' not in host.text() else 0
        ok = ok and tm.wait_for(lambda: any(int(s) >= at + 1500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                                or 'LOCKSTEP STOP' in host.text(), 240)
        h, g, w = host.text(), guest.text(), watcher.text()
        tail = '\n--- host\n' + h[-3000:] + '\n--- guest\n' + g[-3000:] + '\n--- watcher\n' + w[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game with held cloud banks did not stay in step' + tail)
        for name, text in (('host', h), ('guest', g), ('watcher', w)):
            said = re.findall(r'Client: cloud banks (.*)', text)
            self.assertTrue(said and said[-1].strip() == 'held at 200 %', '%s: %s%s' % (name, said, tail))
        print('\n  cloud banks held at 200 %%: host, guest and a spectator joining at step %d' % at)

    def test_clouds_held(self):
        """the low clouds' base and growth held ("weatherBase", "weatherGrowth", the environment panel's):
        the guest that set the game up and a spectator joining the running game both get the held
        values (the environment message's three bytes after the banks'), and the game stays in step"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 3000,
            'settings': ['allowSpectators=1', 'dayNight=1', 'seasons=1', 'weatherBase=333', 'weatherGrowth=170']}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text(), 240)
        self.assertTrue(ok, 'the game did not start\n--- host\n' + host.text()[-3000:] + '\n--- guest\n' + guest.text()[-3000:])
        watcher = self.start('Watcher', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'takeSeat': 0}))
        ok = tm.wait_for(lambda: 'caught up at step' in watcher.text() or 'LOCKSTEP STOP' in host.text(), 240)
        at = int(re.findall(r'caught up at step (\d+)', watcher.text())[-1]) if ok and 'LOCKSTEP STOP' not in host.text() else 0
        ok = ok and tm.wait_for(lambda: any(int(s) >= at + 1500 for s in re.findall(r'LOCKSTEP host at step (\d+)', host.text()))
                                or 'LOCKSTEP STOP' in host.text(), 240)
        h, g, w = host.text(), guest.text(), watcher.text()
        tail = '\n--- host\n' + h[-3000:] + '\n--- guest\n' + g[-3000:] + '\n--- watcher\n' + w[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game with held clouds did not stay in step' + tail)
        for name, text in (('host', h), ('guest', g), ('watcher', w)):
            said = re.findall(r'Client: cloud base (.*)', text)
            self.assertTrue(said and said[-1].strip() == '333, growth 170 (-1: not held)', '%s: %s%s' % (name, said, tail))
        print('\n  cloud base held at 333, growth at 170 %%: host, guest and a spectator joining at step %d' % at)

    def test_three_humans(self):
        """a host and two guests (and 3 AI Generals) through the menus: in step for a minute; one
        guest's computer goes, an AI General takes its place, the other guest plays on"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        host = self.start('Host', dict(common, lockstepMultiplayer=True, lobbyTest={
            'host': '6 Player Tribes Unite.lvl', 'guestSlots': [2, 3], 'startAfter': 3000,
            'aiGeneral': 'Siz the Dead Kingmaker'}))
        time.sleep(2)
        first = self.start('First', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'gameChat': 'first here', 'gameChatAllies': 'flank left'}))
        time.sleep(1)
        second = self.start('Second', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port, 'gameChat': 'second here',
            'gameCommand': 'First: I give up'}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 3000' in host.text() or 'LOCKSTEP STOP' in host.text(), 300)
        h, a, b = host.text(), first.text(), second.text()
        tail = '\n--- host\n' + h[-3000:] + '\n--- first\n' + a[-3000:] + '\n--- second\n' + b[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on' + tail)
        self.assertRegex(h, r'slots H;c1\|G\d+;c2\|G\d+;c3\|A:', tail)
        self.assertIn('Client: controlling player', a, tail)
        self.assertIn('Client: controlling player', b, tail)
        # each guest's chat reached the host and the other guest (through the turns)
        self.assertIn('first here', b, tail)
        self.assertIn('second here', a, tail)
        # the first guest's line to its allies: on its own screen, on no enemy's (each computer's
        # server decides for its own screen, at the same step)
        self.assertIn('Client chat: First (to allies): flank left', a, tail)
        self.assertNotIn('Client chat: First (to allies)', h, tail)
        self.assertNotIn('Client chat: First (to allies)', b, tail)
        # a line signed with another's name (a changed client's): its sender's own name put first, on
        # every computer (the names come with the turns)
        self.assertIn('Client chat: Second: First: I give up', a, tail)
        self.assertIn('Client chat: Second: First: I give up', h, tail)
        self.assertNotIn('Client chat: First: I give up', a, tail)
        compared = int(re.findall(r'LOCKSTEP host at step 3000: (\d+) guest hashes compared', h)[-1])
        self.assertGreaterEqual(compared, 500, tail)  # both guests, every 10 steps
        # the first guest's computer goes: an AI General takes its player, the second plays on
        first.stop()
        ok = tm.wait_for(lambda: 'an AI General takes over' in host.text(), 90)
        self.assertTrue(ok, 'no AI took over\n--- host\n' + host.text()[-3000:])
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 6000' in host.text() or 'LOCKSTEP STOP' in host.text(), 300)
        h, b = host.text(), second.text()
        tail = '\n--- host\n' + h[-3000:] + '\n--- second\n' + b[-3000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on without the first guest' + tail)
        print('\n  three humans in step to step 3000 (%d guest hashes), then two to step 6000' % compared)

    def test_custom_general(self):
        """the host's AI General Editor general (in its user folder only) plays an AI position: the
        guest gets the host's AI General files for the game; the save keeps them, so another
        computer without that file hosts the save, a third joins, and they play on"""
        port = tm.free_port()
        common = {'hostPort': port, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        user = Path(self.tmp) / 'HostUser'
        folder = user / 'saved' / 'Warrior Kings Game Set' / 'AI Generals'
        folder.mkdir(parents=True)
        (folder / 'Testy.gsf').write_text(
            '// Made with the wkbai AI General Editor\n\n\tPLAYER "Testy Kingmaker"\n\n'
            '\t\tINHERITS_FROM "Kingmaker Player"\n\t\tSTARTS_WITH_NAME "Testy"\n\n'
            '\t\tGENERAL_CATEGORY VETERAN\n\t\tGENERAL_ALIGNMENT "Renaissance"\n\n'
            '\t\tSTARTS_WITH_ITEM "I Am A Player Designed AI General" 1\n'
            '\t\tSTARTS_WITH_ITEM "Greediness AI Stat" 13\n'
            '\t\tSTARTS_WITH_ITEM "Economic - Military AI Stat" 87\n\n\tEND_PLAYER\n')
        level = '6 Player Tribes Unite.lvl'
        host = self.start('Host', dict(common, userPath=str(user), lockstepMultiplayer=True, lobbyTest={
            'host': level, 'guestSlot': 2, 'startAfter': 3000, 'aiGeneral': 'Testy Kingmaker'}))
        time.sleep(2)
        guest = self.start('Guest', dict(common, lobbyTest={'join': '127.0.0.1:%d' % port}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in host.text() or 'LOCKSTEP STOP' in host.text(), 300)
        h, g = host.text(), guest.text()
        tail = '\n--- host\n' + h[-4000:] + '\n--- guest\n' + g[-4000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in h, 'the game did not go on' + tail)
        self.assertIn('slots H;c1|G', h, tail)
        self.assertIn('A:Testy Kingmaker', h, tail)
        self.assertRegex(g, r'Client: \d+ AI General files from the host', tail)
        self.assertNotIn('differs', h + g, tail)
        # the host goes: the guest's save keeps the general
        host.stop()
        ok = tm.wait_for(lambda: re.search(r'the game saved to .*\\(Host left [^\\]*)\.sav', guest.text()), 90)
        g = guest.text()
        self.assertTrue(ok, 'the guest saved nothing\n--- guest\n' + g[-3000:])
        name = re.findall(r'the game saved to .*\\(Host left [^\\]*)\.sav', g)[-1]
        guest.stop()
        guest_user = Path(self.tmp) / 'Guest' / 'user'
        saved = (guest_user / 'saved' / 'Save_Games' / (name + '.sav')).read_bytes()
        self.assertIn(b'"Greediness AI Stat" 13', saved)
        self.assertFalse((guest_user / 'saved' / 'Warrior Kings Game Set' / 'AI Generals' / 'Testy.gsf').exists(),
                         'the host\'s general was written to the guest\'s folder')
        # the guest's player (no Testy.gsf) hosts the save, another (none either) joins
        port2 = tm.free_port()
        common2 = {'hostPort': port2, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        resumed = self.start('Resumer', dict(common2, userPath=str(guest_user), playerName='Guest', lobbyTest={'load': name + '.sav', 'loadGuests': 1}))
        time.sleep(2)
        other = self.start('Other', dict(common2, playerName='Host', lobbyTest={'join': '127.0.0.1:%d' % port2}))
        ok = tm.wait_for(lambda: 'LOCKSTEP host at step 1500' in resumed.text() or 'LOCKSTEP STOP' in resumed.text(), 300)
        r, o = resumed.text(), other.text()
        tail = '\n--- resumed host\n' + r[-4000:] + '\n--- other\n' + o[-4000:]
        self.assertTrue(ok and 'LOCKSTEP STOP' not in r, 'the saved game did not go on' + tail)
        self.assertRegex(r, r'Save game: \d+ AI General files as saved', tail)
        self.assertRegex(o, r'Client: \d+ AI General files from the host', tail)
        self.assertIn('Client: controlling player', o, tail)
        print('\n  the custom general played, was saved and played on from the save: ' + '; '.join(
            re.findall(r'(?:Lobby: sent|Client:|Save game:) \d+ AI General files[^\n]*', h + g + r + o)))
        resumed.stop()
        other.stop()
        # a host (no Testy.gsf) with a guest in its lobby picks that save instead of a map: the
        # guest gets the save's AI General files instead of the ones it had
        port3 = tm.free_port()
        common3 = {'hostPort': port3, 'matchmaking': {'local': {'targets': []}}, 'plugins': False}
        switch_user = Path(self.tmp) / 'SwitchUser'
        (switch_user / 'saved' / 'Save_Games').mkdir(parents=True)
        (switch_user / 'saved' / 'Save_Games' / (name + '.sav')).write_bytes(saved)
        switcher = self.start('Switcher', dict(common3, userPath=str(switch_user), lockstepMultiplayer=True, lobbyTest={
            'host': tm.LEVEL, 'guestSlot': 2, 'startAfter': 600000, 'selectAfterJoin': name + '.sav'}))
        time.sleep(2)
        watcher = self.start('Watcher', dict(common3, lobbyTest={'join': '127.0.0.1:%d' % port3}))
        ok = tm.wait_for(lambda: 'Client: 1 AI General files from the host' in watcher.text(), 240)
        s, w = switcher.text(), watcher.text()
        tail = '\n--- switching host\n' + s[-3000:] + '\n--- its guest\n' + w[-3000:]
        self.assertTrue(ok, 'the guest did not get the save\'s AI General' + tail)
        self.assertIn('Client: 0 AI General files from the host', w, tail)
        self.assertIn('its AI General files to every guest again', s, tail)


if __name__ == '__main__':
    unittest.main()
