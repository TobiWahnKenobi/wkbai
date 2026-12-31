"""Tries an update installer (packaging/make_installer.py's ...-update-x64.exe) on this machine,
silently and in scratch folders:

    each refusal changes nothing: no installed wkbai, a newer one, one that runs, a folder that can't
    be written, a sound that is missing or has another size
    from each older installer given: the result has exactly the files a full install of the same
    version has, byte for byte; settings, a mods folder and foreign files stay; a file only an older
    release had is deleted; uninstalled, only the player's own is left

The uninstall entry and the Start menu shortcuts are the current user's, so it stops when wkbai is
really installed, and removes what it made. No wkbai is started.

Usage: python -I packaging/test_update.py <update.exe> <full setup.exe of the same version> <older setup.exe> [...]
"""
import argparse
import hashlib
import importlib.util
import os
import shutil
import subprocess
import sys
import tempfile
import time
import winreg
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.dont_write_bytecode = True

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location('test_installer', ROOT / 'packaging' / 'test_installer.py')
installer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(installer)
SOUNDS = Path('redata/Warrior Kings Game Set/Sounds')
ok = True


def check(cond, what):
    global ok
    print(('ok    ' if cond else 'FAIL  ') + what, flush=True)
    ok &= bool(cond)


def tree(folder):
    """{path: SHA-256} of every file in the folder"""
    files = [p for p in folder.rglob('*') if p.is_file()]
    with ThreadPoolExecutor(4) as pool:
        digests = list(pool.map(lambda p: hashlib.sha256(p.read_bytes()).hexdigest(), files))
    return {p.relative_to(folder).as_posix(): d for p, d in zip(files, digests)}


def set_version(text):
    with winreg.OpenKey(winreg.HKEY_CURRENT_USER, installer.UNINSTKEY, 0, winreg.KEY_SET_VALUE) as k:
        winreg.SetValueEx(k, 'DisplayVersion', 0, winreg.REG_SZ, text)


def install(setup, folder, more=''):
    return subprocess.run(f'"{setup}" /S /LANG=en {more} /D={folder}', timeout=600).returncode


def update(setup, folder=None):
    """-> its exit code. /D= is a wrong folder on purpose: only the uninstall entry counts"""
    return subprocess.run(f'"{setup}" /S /LANG=en /D={folder}' if folder else f'"{setup}" /S /LANG=en', timeout=600).returncode


def uninstall(folder):
    subprocess.run([str(folder / 'uninstall.exe'), '/S'], timeout=120)
    for _ in range(240):  # (it copies itself to %TEMP% and returns at once)
        if not (folder / 'uninstall.exe').exists() and installer.reg_value('InstallLocation') is None:
            break
        time.sleep(0.25)
    time.sleep(1)


def refused(setup, folder, code, what, before):
    got = update(setup)
    check(got == code and tree(folder) == before, f'{what}: refused (exit {got}, wanted {code}), nothing changed')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('update', type=Path)
    ap.add_argument('full', type=Path)
    ap.add_argument('older', type=Path, nargs='+')
    args = ap.parse_args()
    if installer.reg_value('InstallLocation'):
        sys.exit(f'wkbai is already installed ({installer.reg_value("InstallLocation")}): not testing over it')
    scratch = Path(tempfile.mkdtemp(prefix='wkbai-update-test-'))
    game = scratch / 'no-game'
    appdata = Path(os.environ['APPDATA']) / 'wkbai'
    appdata_before = appdata.exists() and installer.snapshot(appdata)
    folder = None
    try:
        code = update(args.update, scratch / 'nothing')
        check(code == 3 and not (scratch / 'nothing').exists(), f'no installed wkbai: refused (exit {code}), nothing made')

        folder = scratch / 'full'
        check(install(args.full, folder, f'/GAMEDIR={game}') == 0, 'the full installer')
        want = tree(folder)
        version = installer.reg_value('DisplayVersion')
        uninstall(folder)

        for n, old in enumerate(args.older):
            folder = scratch / f'from {n}'  # (a space in the folder's name)
            check(install(old, folder, f'/GAMEDIR={game}') == 0, f'--- {old.name}')
            was = installer.reg_value('DisplayVersion')
            # the player's own, and a file that only an older release had
            (folder / 'wkconfig.json').write_text('{"gamePath": "X:\\\\my game", "language": "fr"}', encoding='utf-8')
            (folder / 'mods' / 'mine').mkdir(parents=True)
            (folder / 'mods' / 'mine' / 'mod.txt').write_text('mine')
            (folder / 'redata' / 'my notes.txt').write_text('mine')
            (folder / 'START HERE.txt').write_text('an older release\'s')
            before = tree(folder)
            if n == 0:
                set_version('99.0.0 (prerelease)')
                refused(args.update, folder, 4, 'a newer version', before)
                set_version(was)
                for exe in ('wkbai.exe', 'wkbai-relay.exe'):  # (locked as Windows locks a running one: no writing)
                    lock = subprocess.Popen(['powershell', '-NoProfile', '-Command',
                                             '$f = [IO.File]::Open($env:LOCKED, "Open", "Read", "Read"); "locked"; [Console]::In.ReadLine() | Out-Null'],
                                            stdin=subprocess.PIPE, stdout=subprocess.PIPE, env=dict(os.environ, LOCKED=str(folder / exe)))
                    lock.stdout.readline()
                    refused(args.update, folder, 6, f'{exe} runs', before)
                    if exe == 'wkbai.exe':
                        got = install(args.full, folder)
                        check(got == 6 and tree(folder) == before, f'{exe} runs: the full installer refuses too (exit {got})')
                    lock.communicate(b'\n')
                user = f'{os.environ["USERDOMAIN"]}\\{os.environ["USERNAME"]}'
                subprocess.run(['icacls', str(folder), '/deny', f'{user}:(WD)'], capture_output=True, check=True)
                try:
                    refused(args.update, folder, 5, 'a folder that can\'t be written', before)
                finally:
                    subprocess.run(['icacls', str(folder), '/remove:d', user], capture_output=True, check=True)
                sound = sorted((folder / SOUNDS).rglob('*.wav'))[-1]
                data = sound.read_bytes()
                sound.unlink()
                refused(args.update, folder, 7, 'a sound is missing', {k: v for k, v in before.items() if k != sound.relative_to(folder).as_posix()})
                sound.write_bytes(data[:-1])
                refused(args.update, folder, 7, 'a sound is too short', tree(folder))
                sound.write_bytes(data)

            code = update(args.update, scratch / 'elsewhere')
            after = tree(folder)
            check(code == 0 and not (scratch / 'elsewhere').exists(), f'updated {was} (exit {code})')
            mine = {'wkconfig.json', 'mods/mine/mod.txt', 'redata/my notes.txt'}
            check(all(after.get(p) == before[p] for p in mine), 'settings, mods and foreign files are the same')
            check('START HERE.txt' not in after, 'the file only an older release had is gone')
            # (the uninstaller differs: each installer writes its own)
            a = {k: v for k, v in after.items() if k not in mine | {'uninstall.exe'}}
            b = {k: v for k, v in want.items() if k not in ('wkconfig.json', 'uninstall.exe')}
            differ = sorted(k for k in a.keys() | b.keys() if a.get(k) != b.get(k))
            check(not differ, f'the same {len(b)} files as a full install, {len(differ)} differ {differ[:4]}')
            check(installer.reg_value('DisplayVersion') == version and installer.reg_value('InstallLocation') == str(folder),
                  f'uninstall entry: {installer.reg_value("DisplayVersion")}')
            check(update(args.update) == 0 and tree(folder).keys() == after.keys(), 'the same update once more')
            uninstall(folder)
            left = set(tree(folder))
            check(left == mine, f'uninstalled: only the player\'s own is left {sorted(left)}')
            check(installer.reg_value('InstallLocation') is None, 'uninstall entry removed')
    finally:
        if folder and (folder / 'uninstall.exe').exists() and installer.reg_value('InstallLocation'):
            uninstall(folder)
    check((appdata.exists() and installer.snapshot(appdata)) == appdata_before, '%APPDATA%\\wkbai unchanged')
    shutil.rmtree(scratch, ignore_errors=True)
    print('PASSED' if ok else 'FAILED')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
