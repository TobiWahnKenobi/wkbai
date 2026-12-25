"""Tries an installer from packaging/make_installer.py on this machine, without dialogs:
installs it silently into a scratch folder, checks the files, starts the installed wkbai once in
test mode (its own scratch working and user folders, "test": true, a built-in test that needs no
game data), uninstalls it silently and checks what is left. The game folder is only read: its
files' sizes and times are compared before and after.

The uninstall entry and Start menu shortcuts are the current user's (HKCU, %APPDATA%); the test
removes them again with the uninstaller. Don't run it while a real wkbai install is in the same
place.

Usage: python -I packaging/test_installer.py <setup.exe> [--game <Warrior Kings Battles folder>]
       [--scratch <folder>] [--keep] [--lang de] [--no-game]

Once per language of the installer with --lang, and once with --no-game (a PC without the game).
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import winreg
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
UNINSTKEY = r'Software\Microsoft\Windows\CurrentVersion\Uninstall\wkbai'


def snapshot(folder):
    """(relative path, size, mtime) of every file in the folder: to see that nothing changed."""
    out = []
    for p in sorted(folder.rglob('*')):
        if p.is_file():
            st = p.stat()
            out.append((str(p.relative_to(folder)), st.st_size, st.st_mtime_ns))
    return out


def reg_value(name):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, UNINSTKEY) as k:
            return winreg.QueryValueEx(k, name)[0]
    except OSError:
        return None


def test_number(name):
    lines = (ROOT / 'wkbai' / 'test.cpp').read_text(encoding='latin1').splitlines()
    start = next(i for i, l in enumerate(lines) if 'testList = {' in l)
    names = []
    for l in lines[start + 1:]:
        if l.startswith('};'):
            break
        m = re.match(r'\s*\{.*, "(.*)"\},?\s*$', l)
        if m:
            names.append(m.group(1))
    found = [i for i, n in enumerate(names) if n.startswith(name)]
    assert len(found) == 1, f'one test named {name}, found {len(found)}'
    return found[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('setup', type=Path)
    ap.add_argument('--game', type=Path, default=Path(r'C:\Games\Steam\steamapps\common\Warrior Kings Battles'))
    ap.add_argument('--scratch', type=Path)
    ap.add_argument('--keep', action='store_true', help='keep the scratch folder')
    ap.add_argument('--lang', default='en', help='install in this language (/LANG=), the same on every PC')
    ap.add_argument('--no-game', action='store_true', help='install with a game folder that has no game')
    args = ap.parse_args()
    if reg_value('InstallLocation'):
        sys.exit(f'wkbai is already installed ({reg_value("InstallLocation")}): not testing over it')

    scratch = args.scratch or Path(tempfile.mkdtemp(prefix='wkbai-setup-test-'))
    scratch.mkdir(parents=True, exist_ok=True)
    inst = scratch / 'install'
    ok = True

    def check(cond, what):
        nonlocal ok
        print(('ok    ' if cond else 'FAIL  ') + what)
        ok &= bool(cond)

    game_before = snapshot(args.game) if args.game.exists() else None
    appdata_wkbai = Path(os.environ['APPDATA']) / 'wkbai'
    appdata_before = appdata_wkbai.exists() and snapshot(appdata_wkbai)

    # 1. silent install (/D must be last and unquoted)
    game = scratch / 'no-game' if args.no_game else args.game
    r = subprocess.run(f'"{args.setup}" /S /LANG={args.lang} /GAMEDIR={game} /D={inst}', timeout=600)
    check(r.returncode == 0, f'installer exit code {r.returncode}')
    files = sorted(str(p.relative_to(inst)) for p in inst.rglob('*') if p.is_file())
    for need in ('wkbai.exe', 'uninstall.exe', 'LICENSE', 'THIRD-PARTY-NOTICES.md', 'SOURCE.txt',
                 'README.md', 'wkconfig.json', r'licenses\NSIS.txt', 'vcruntime140.dll', 'Source code (GitHub).url',
                 'dxcompiler.dll', r'licenses\DirectXShaderCompiler.txt', r'manual\en\index.html', r'manual\en\help.css'):
        check(need in files, f'installed {need}')
    check(not any(Path(f).name.lower() in ('dxil.dll', 'dxc.exe') for f in files), 'no dxil.dll or dxc.exe installed')
    check(any(f.startswith('redata\\') for f in files), 'installed redata\\')
    pages = [f for f in files if f.startswith('manual\\') and f.endswith('.html')]
    broken = [f'{page}: {link}' for page in pages
              for link in re.findall(r'(?:href|src)="([^"#:]+)[^":]*"', (inst / page).read_text(encoding='utf-8'))
              if not ((inst / page).parent / link).exists()]
    check(len(pages) > 100 and not broken, f'manual: {len(pages)} pages, {len(broken)} broken links {broken[:3]}')
    check(not any('class="noshot"' in (inst / page).read_text(encoding='utf-8') for page in pages), 'manual: no empty screenshot frames')
    menu = Path(os.environ['APPDATA']) / r'Microsoft\Windows\Start Menu\Programs\wkbai'
    for link in ('wkbai.lnk', 'wkbai help.lnk'):
        check((menu / link).exists(), f'Start menu: {link}')
    manual = args.lang if (inst / 'manual' / args.lang / 'index.html').exists() else 'en'
    target = subprocess.run(['powershell', '-NoProfile', '-Command', '(New-Object -ComObject WScript.Shell).CreateShortcut($env:LINK).TargetPath'],
                            env=dict(os.environ, LINK=str(menu / 'wkbai help.lnk')), capture_output=True, text=True, timeout=60).stdout.strip()
    check(target and Path(target).exists() and os.path.samefile(target, inst / 'manual' / manual / 'index.html'), f'Start menu help opens {target}')
    check(not any(f.lower().endswith('.bcp') for f in files), 'no game archive (.bcp) installed')
    config = json.loads((inst / 'wkconfig.json').read_text(encoding='utf-8'))
    # (an installer with English alone leaves it to wkbai's first start)
    languages = {f.split('\\')[-1].split('.')[0] for f in files if f.startswith('redata\\lang\\') and f.endswith('.po')}
    check(config.get('language') == (args.lang if languages else 'auto'), f'wkconfig.json language = {config.get("language")} (of {sorted(languages) or "English alone"})')
    check(args.lang == 'en' or args.lang in languages, f'the installer has "{args.lang}"')
    # (and keeps none: the first update with languages must ask)
    check(bool(reg_value('InstallerLanguage')) == bool(languages), f'the language kept for updates and the uninstaller: {reg_value("InstallerLanguage")}')
    check(Path(config.get('gamePath', '')) == (Path('.') if args.no_game else args.game), f'wkconfig.json gamePath = {config.get("gamePath")}')
    source = (inst / 'SOURCE.txt').read_text(encoding='utf-8')
    check('/tree/' in source and '(with local changes)' not in source, 'SOURCE.txt links the commit, built from a clean tree')
    check(reg_value('InstallLocation') == str(inst), 'uninstall entry (HKCU)')
    print(f'      {len(files)} files, {sum((inst / f).stat().st_size for f in files) / 1e6:.0f} MB; entry "{reg_value("DisplayName")}"')

    # 2. the installed wkbai, once: its own working folder (so its wkconfig.json, not the
    # installed one), a scratch user folder, an empty data.bcp, "test": true (no dialogs)
    work = scratch / 'run'
    (work / 'game').mkdir(parents=True, exist_ok=True)
    (work / 'game' / 'data.bcp').write_bytes(b'')
    shutil.copytree(inst / 'redata', work / 'redata', dirs_exist_ok=True)
    (work / 'wkconfig.json').write_text(json.dumps({'gamePath': str(work / 'game'), 'userPath': str(work / 'user'), 'test': True}), encoding='utf-8')
    env = dict(os.environ, WKB_TEST=str(test_number('Build identity')))
    p = subprocess.run([str(inst / 'wkbai.exe')], cwd=work, stdin=subprocess.DEVNULL, capture_output=True, timeout=180, env=env)
    out = p.stdout.decode('utf-8', 'replace') + p.stderr.decode('utf-8', 'replace')
    (scratch / 'run.log').write_text(out, encoding='utf-8')
    welcome = next((l for l in out.splitlines() if l.startswith('Welcome to wkbai')), '')
    check(p.returncode == 0 and 'FAIL' not in out and 'CRASH' not in out, f'installed wkbai ran the "Build identity" test (exit {p.returncode})')
    check('0.9.1 (prerelease)' in welcome, f'log: {welcome.strip()}')
    for line in out.splitlines():
        if line.startswith('This build:'):
            print('      ' + line.strip())
    check(not (appdata_wkbai.exists() and snapshot(appdata_wkbai) != appdata_before), '%APPDATA%\\wkbai unchanged by the test run')

    # 3. silent uninstall: the uninstaller copies itself to %TEMP% and returns at once; wait
    subprocess.run([str(inst / 'uninstall.exe'), '/S'], timeout=120)
    for _ in range(120):
        if not (inst / 'wkbai.exe').exists() and not (inst / 'uninstall.exe').exists():
            break
        time.sleep(0.5)
    time.sleep(1)
    left = sorted(str(p.relative_to(inst)) for p in inst.rglob('*')) if inst.exists() else []
    check(left == ['wkconfig.json'], f'after uninstall only the settings are left: {left}')
    check(reg_value('InstallLocation') is None, 'uninstall entry removed')
    check(not (Path(os.environ['APPDATA']) / r'Microsoft\Windows\Start Menu\Programs\wkbai').exists(), 'Start menu folder removed')
    check(not (appdata_wkbai.exists() and snapshot(appdata_wkbai) != appdata_before), '%APPDATA%\\wkbai left alone')

    if game_before is not None:
        check(snapshot(args.game) == game_before, f'game folder unchanged ({len(game_before)} files)')

    if not args.keep:
        shutil.rmtree(scratch, ignore_errors=True)
    print('PASSED' if ok else 'FAILED', f'(scratch: {scratch}{"" if args.keep else ", removed"})')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
