"""Two copies of wkbai on this computer, to play a lockstep multiplayer game against yourself.

Each copy has its own folder (its own wkconfig.json and user folder, kept between runs) and its
own game port; they find each other's games through the local network's discovery, on this
computer only (127.0.0.1, so no firewall prompt).

    python tools/play_two.py [--exe <wkbai.exe>] [--game <the game's folder>] [--dir <folder>]

Both windows open in the middle of the screen, one over the other: drag one aside. Then in the
first window: Multiplayer, host a game (a map, a place for the other player). In the
second: Multiplayer, the first one's game is in the list: join it. The host starts the game.
To see what happens when a player's computer stalls, suspend one copy (Task Manager, Resource
Monitor's "Suspend Process"): the other shows "Waiting for ..." and, after 60 s, plays on without
it. Each copy's output goes to log.txt in its folder.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--exe', default=os.environ.get('WKBRE2_EXE', str(REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe')))
    ap.add_argument('--game', default=os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig'), help="the original game's folder")
    ap.add_argument('--dir', default=str(Path(os.environ.get('LOCALAPPDATA', REPO)) / 'wkbai-play-two'),
                    help='where the two copies keep their settings and saves')
    ap.add_argument('--width', type=int, default=1280)
    ap.add_argument('--height', type=int, default=720)
    a = ap.parse_args()
    exe = Path(a.exe)
    if not exe.exists():
        sys.exit('no %s (build wkbai first, or pass --exe)' % exe)
    if not Path(a.game).exists():
        sys.exit('no game folder %s (pass --game)' % a.game)
    ports = [27015, 27016]
    targets = ['127.0.0.1:%d' % p for p in ports]
    procs = []
    for i, (name, port) in enumerate(zip(['Player 1', 'Player 2'], ports)):
        d = Path(a.dir) / ('copy%d' % (i + 1))
        d.mkdir(parents=True, exist_ok=True)
        cfg_path = d / 'wkconfig.json'
        cfg = json.loads(cfg_path.read_text(encoding='utf-8')) if cfg_path.exists() else {}
        # the settings these copies need (the rest, as the game saved them, kept)
        cfg.update({
            'gamePath': a.game, 'userPath': str(d / 'user'), 'hostPort': port, 'hostBind': '127.0.0.1',
            'windowWidth': a.width, 'windowHeight': a.height, 'lockstepMultiplayer': True,
        })
        cfg.setdefault('gameVersion', 2)
        cfg.setdefault('playerName', name)
        mm = cfg.setdefault('matchmaking', {})
        mm['local'] = {'targets': targets}
        mm.setdefault('stun', '')
        cfg_path.write_text(json.dumps(cfg, indent=1), encoding='utf-8')
        # the game's own data as this build has it
        shutil.copytree(REPO / 'redata', d / 'redata', dirs_exist_ok=True)
        log = open(d / 'log.txt', 'w', encoding='utf-8', errors='replace')
        procs.append((subprocess.Popen([str(exe)], cwd=d, stdout=log, stderr=subprocess.STDOUT), log, d))
        print('%s: %s (port %d)' % (cfg['playerName'], d, port))
    print('close both windows (or Ctrl+C here) to end')
    try:
        for p, _, _ in procs:
            p.wait()
    except KeyboardInterrupt:
        for p, _, _ in procs:
            p.kill()
    for _, log, _ in procs:
        log.close()


if __name__ == '__main__':
    main()
