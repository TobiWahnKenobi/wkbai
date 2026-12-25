"""Damaged save games: wkbai either loads one and plays on, or refuses it with its own "Error:"
message. It must never crash (an access violation, a hang).

The base save is a skirmish with a Lua AI after 60 s (test.cpp's Test_SaveFuzz). Each case is that
save changed one way: cut short, a line dropped, doubled or swapped, a number made huge, negative,
NaN or infinite, a word made into garbage. Each loads, plays 5 s and saves again.

--replay: a damaged recording instead (the base's 20 s after the save, the human's characters
ordered to move): events.bin cut, bytes changed, a field of an event made odd, events dropped or
doubled; ai.txt or fingerprint.txt changed as a save; a file removed. Each plays to its end (at
most 5000 steps) or is refused.

--map: a damaged map from a host instead (2 Player 4 Peaks imported into a map folder, its
package as NetMaps sends it): a binary file (map.bcm, map.wkbmap, map.water) cut, bytes changed or a
4-byte value made odd; map.json or level.txt changed as a save; a file removed. Each is stored and
used as a guest's copy, loaded and played 5 s, or refused.

--names: one case per kind of line that names something, with names the game set doesn't have (as
after a mod was removed); the number of cases follows from the save.

Run: python tests/test_save_fuzz.py [--replay | --map | --names] [cases=200] [seed=1] [workers=6]
    (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the game folder)
Prints one line per case that crashed or hung, then "SAVEFUZZ <n> cases: <ok> loaded, <refused>
refused, <crashed> crashed, <hung> hung"; exits 1 if any crashed or hung.
"""
import os
import random
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402

ODD_NUMBERS = ['-1', '0', '4294967295', '4294967296', '-2147483648', '1e30', '-1e30', 'nan', 'inf', '-inf',
               '99999999', '1e-40', '65536', '255', '256']
NUMBER = re.compile(r'(?<![\w.])-?\d+(?:\.\d+)?(?:e-?\d+)?(?![\w.])')
WORD = re.compile(r'[A-Za-z_][A-Za-z_0-9]*')


def mutate(text, rng):
    lines = text.split('\n')
    kind = rng.choice(['cut', 'drop', 'double', 'swap', 'number', 'number', 'number', 'word', 'bytes'])
    if kind == 'cut':
        at = rng.randrange(len(text))
        return kind, text[:at]
    if kind == 'drop':
        i = rng.randrange(len(lines))
        return kind + ' ' + str(i), '\n'.join(lines[:i] + lines[i + 1:])
    if kind == 'double':
        i = rng.randrange(len(lines))
        return kind + ' ' + str(i), '\n'.join(lines[:i + 1] + lines[i:])
    if kind == 'swap':
        i, j = rng.randrange(len(lines)), rng.randrange(len(lines))
        lines[i], lines[j] = lines[j], lines[i]
        return kind + ' %d %d' % (i, j), '\n'.join(lines)
    if kind == 'number':
        # several numbers on one line changed
        for _ in range(50):
            i = rng.randrange(len(lines))
            found = list(NUMBER.finditer(lines[i]))
            if found:
                m = rng.choice(found)
                odd = rng.choice(ODD_NUMBERS)
                lines[i] = lines[i][:m.start()] + odd + lines[i][m.end():]
                return '%s %d %s->%s' % (kind, i, m.group(), odd), '\n'.join(lines)
        return kind + ' none', text
    if kind == 'word':
        for _ in range(50):
            i = rng.randrange(len(lines))
            found = list(WORD.finditer(lines[i]))
            if found:
                m = rng.choice(found)
                lines[i] = lines[i][:m.start()] + rng.choice(['XYZZY', '', '"', '{', '}', '\\']) + lines[i][m.end():]
                return '%s %d %s' % (kind, i, m.group()), '\n'.join(lines)
        return kind + ' none', text
    # a few bytes anywhere
    b = bytearray(text.encode('latin-1', errors='replace'))
    for _ in range(rng.randrange(1, 8)):
        b[rng.randrange(len(b))] = rng.randrange(256)
    return kind, b.decode('latin-1')


def events_of(data):
    """(offset, type, length) of each event of events.bin, after its header"""
    out = []
    at = 8 + 4 * data[7]
    sizes = {ord('S'): 9, ord('R'): 10, ord('H'): 12}
    while at < len(data):
        t = data[at]
        if t == ord('M'):
            n = 1 + 3 + int.from_bytes(data[at + 2:at + 4], 'little')
        else:
            n = 1 + sizes.get(t, 0)
        out.append((at, chr(t), n))
        at += n
    return out


ODD_U32 = [0, 1, 0xffffffff, 0x7fffffff, 0x80000000, 1000000, 255, 256]


def mutate_replay(files, rng):
    """files: name -> bytes; changed in place; returns what was done"""
    kind = rng.choice(['cut', 'bytes', 'field', 'field', 'field', 'drop', 'double', 'text', 'remove', 'header'])
    ev = files['events.bin']
    events = events_of(ev)
    if kind == 'cut':
        at = rng.randrange(len(ev))
        files['events.bin'] = ev[:at]
        return 'cut %d' % at
    if kind == 'bytes':
        b = bytearray(ev)
        for _ in range(rng.randrange(1, 8)):
            b[rng.randrange(8, len(b))] = rng.randrange(256)
        files['events.bin'] = bytes(b)
        return 'bytes'
    if kind == 'header':
        b = bytearray(ev)
        b[7] = rng.choice([0, 1, 2, 9, 255])
        files['events.bin'] = bytes(b)
        return 'header clients %d' % b[7]
    if kind == 'field':
        at, t, n = rng.choice(events)
        b = bytearray(ev)
        if t == 'S':
            off, size = rng.choice([(1, 4), (5, 1), (6, 4)])
        elif t == 'H':
            off, size = rng.choice([(1, 4), (5, 8)])
        elif t == 'R':
            off, size = rng.choice([(1, 1), (2, 1), (3, 4), (7, 4)])
        else:
            off, size = rng.choice([(1, 1), (2, 2), (4, 1), (4 + rng.randrange(max(1, n - 4)), 1)])
        value = rng.choice(ODD_U32) & ((1 << (8 * size)) - 1) if size > 1 else rng.randrange(256)
        b[at + off:at + off + size] = value.to_bytes(size, 'little')
        files['events.bin'] = bytes(b)
        return 'field %s@%d+%d=%d' % (t, at, off, value)
    if kind in ('drop', 'double'):
        at, t, n = rng.choice(events)
        piece = ev[at:at + n]
        files['events.bin'] = ev[:at] + (piece * 2 if kind == 'double' else b'') + ev[at + n:]
        return '%s %s@%d' % (kind, t, at)
    if kind == 'text':
        name = rng.choice([n for n in ('ai.txt', 'fingerprint.txt', 'start.json') if n in files])
        what, text = mutate(files[name].decode('latin-1'), rng)
        files[name] = text.encode('latin-1', errors='replace')
        return '%s %s' % (name, what)
    name = rng.choice(sorted(files))
    del files[name]
    return 'remove ' + name


def finish(root, counts):
    """The folder (half a GB) is kept only when a case crashed or hung: its files are in it."""
    if counts['crashed'] or counts['hung']:
        print('SAVEFUZZ kept', root)
        return 1
    shutil.rmtree(root, ignore_errors=True)
    return 0


def main_replay(cases, seed, workers):
    root = Path(tempfile.mkdtemp(prefix='wkbai_replayfuzz_'))
    os.environ['WKB_TEST'] = 'SaveFuzz'
    os.environ.pop('WKB_FUZZ_FILE', None)
    base = tm.Instance(root, 'base', {'test': True})
    try:
        base.proc.wait(timeout=900)
    except subprocess.TimeoutExpired:
        base.stop()
        print('SAVEFUZZ the base timed out')
        return 1
    out = base.text()
    base.stop()
    m = re.search(r'^SAVEFUZZ recording (.*) 1$', out, re.M)
    if not m:
        print('SAVEFUZZ no base recording:\n' + out[-2000:])
        return 1
    rec = Path(m.group(1))
    files = {p.relative_to(rec).as_posix(): p.read_bytes() for p in rec.rglob('*') if p.is_file()}
    print('SAVEFUZZ recording: %s, %d events' % (', '.join('%s %d' % (k, len(v)) for k, v in sorted(files.items())),
                                                 len(events_of(files['events.bin']))), flush=True)
    dirs = []
    for w in range(workers):
        d = root / ('w%d' % w)
        shutil.copytree(root / 'base', d, ignore=shutil.ignore_patterns('log.txt', 'Recordings'))
        cfg = (d / 'wkconfig.json').read_text().replace(str(root / 'base'), str(d)).replace(
            str(root / 'base').replace('\\', '\\\\'), str(d).replace('\\', '\\\\'))
        (d / 'wkconfig.json').write_text(cfg)
        dirs.append(d)
    rng = random.Random(seed)
    work = []
    for i in range(cases):
        f = dict(files)
        work.append((i, mutate_replay(f, rng), f))
    import threading
    lock = threading.Lock()
    free = list(range(workers))

    def run(item):
        i, what, f = item
        with lock:
            w = free.pop()
        d = dirs[w] / 'case'
        try:
            shutil.rmtree(d, ignore_errors=True)
            for name, data in f.items():
                (d / name).parent.mkdir(parents=True, exist_ok=True)
                (d / name).write_bytes(data)
            env = dict(os.environ, WKB_TEST='ReplayFuzz', WKB_FUZZ_REPLAY=str(d))
            try:
                p = subprocess.run([str(tm.EXE)], cwd=dirs[w], env=env, capture_output=True, timeout=180)
                log = p.stdout.decode('utf-8', errors='replace')
                code = p.returncode
            except subprocess.TimeoutExpired as e:
                log = (e.stdout or b'').decode('utf-8', errors='replace')
                code = None
            # (a refusal's abort under load: the crash reporter's symbols can take minutes)
            if code is None and 'Error:' in log:
                verdict = 'refused'
            elif code is None:
                verdict = 'hung'
            elif 'SAVEFUZZ replayed' in log:
                verdict = 'loaded'
            elif 'SAVEFUZZ replay refused' in log or 'Error:' in log:
                verdict = 'refused'
            else:
                verdict = 'crashed'
            if verdict in ('crashed', 'hung'):
                keep = root / ('case%d' % i)
                shutil.rmtree(keep, ignore_errors=True)
                shutil.copytree(d, keep)
                tail = ' | '.join(log.strip().splitlines()[-3:])
                print('SAVEFUZZ case %d %s (exit %s): %s; kept %s; last: %s' % (
                    i, verdict, hex(code & 0xffffffff) if code is not None else '-', what, keep, tail[-300:]), flush=True)
            return verdict
        finally:
            with lock:
                free.append(w)

    with ThreadPoolExecutor(workers) as ex:
        verdicts = list(ex.map(run, work))
    counts = {v: verdicts.count(v) for v in ('loaded', 'refused', 'crashed', 'hung')}
    print('SAVEFUZZ %d replay cases: %d played, %d refused, %d crashed, %d hung' % (
        cases, counts['loaded'], counts['refused'], counts['crashed'], counts['hung']))
    return finish(root, counts)


ODD_F32 = [b'\x00\x00\xc0\x7f', b'\x00\x00\x80\x7f', b'\x00\x00\x80\xff', b'\xff\xff\x7f\x7f', b'\x00\x00\x80\xbf']


def mutate_map(files, rng):
    """files: name -> bytes; changed in place; returns what was done"""
    binary = [n for n in files if not n.endswith(('.json', '.txt', '.water'))] + (['build/map.water'] if 'build/map.water' in files and rng.random() < 0.15 else [])
    text = [n for n in files if n.endswith(('.json', '.txt', '.water'))]
    kind = rng.choice(['cut', 'bytes', 'value', 'value', 'value', 'text', 'text', 'remove'])
    if kind in ('cut', 'bytes', 'value') and binary:
        name = rng.choice(binary)
        data = bytearray(files[name])
        if not data:
            return 'empty ' + name
        if kind == 'cut':
            at = rng.randrange(len(data))
            files[name] = bytes(data[:at])
            return 'cut %s %d' % (name, at)
        if kind == 'bytes':
            for _ in range(rng.randrange(1, 8)):
                data[rng.randrange(len(data))] = rng.randrange(256)
            files[name] = bytes(data)
            return 'bytes ' + name
        # a 4-byte value near the start (the headers, counts, sizes) or anywhere
        at = rng.randrange(min(len(data), 256)) if rng.random() < 0.6 else rng.randrange(len(data))
        at -= at % 4
        v = rng.choice(ODD_F32) if rng.random() < 0.3 else (rng.choice(ODD_U32) & 0xffffffff).to_bytes(4, 'little')
        data[at:at + 4] = v
        files[name] = bytes(data[:len(files[name])])
        return 'value %s@%d=%s' % (name, at, v.hex())
    if kind == 'remove':
        name = rng.choice(sorted(files))
        del files[name]
        return 'remove ' + name
    name = rng.choice(text)
    what, t = mutate(files[name].decode('latin-1'), rng)
    files[name] = t.encode('latin-1', errors='replace')
    return '%s %s' % (name, what)


def main_map(cases, seed, workers):
    root = Path(tempfile.mkdtemp(prefix='wkbai_mapfuzz_'))
    os.environ['WKB_TEST'] = 'MapFuzz'
    os.environ.pop('WKB_FUZZ_MAP', None)
    base = tm.Instance(root, 'base', {'test': True})
    try:
        base.proc.wait(timeout=900)
    except subprocess.TimeoutExpired:
        base.stop()
        print('SAVEFUZZ the base timed out')
        return 1
    out = base.text()
    base.stop()
    m = re.search(r'^SAVEFUZZ map (.*) 1$', out, re.M)
    if not m:
        print('SAVEFUZZ no base map:\n' + out[-2000:])
        return 1
    src = Path(m.group(1))
    files = {p.relative_to(src).as_posix(): p.read_bytes() for p in src.rglob('*') if p.is_file()}
    # 4 Peaks has neither: a water design (a sloped river, a waterfall, far land) and the map
    # extras (height fractions, lakes) made here, so that their readers are tried too
    import json
    import struct
    bcm = files['build/map.bcm']
    w, h = struct.unpack_from('<ii', bcm, 12)
    rows = []
    for z in range(h):
        rows.append(''.join('R' if abs(x - w // 2) <= 1 and z < h // 2 else ('L' if (x - 20) ** 2 + (z - 20) ** 2 < 25 else '.')
                            for x in range(w)))
    files.setdefault('build/map.water', json.dumps({
        'format': 'wkbai water', 'version': 2, 'tiles': [w, h], 'surface': rows,
        'seas': [{'name': 'Sea', 'wind': 30, 'waves': 1.5}],
        'waterways': [{'points': [[w * 2.5, 10.0, 30.0], [w * 2.5, h * 1.2, 25.0], [w * 2.5, h * 2.4, 20.0]],
                       'width': 12, 'speed': 2, 'speeds': [1, 2, 3]}],
        'waterfalls': [{'from': [w * 2.5, h * 1.2], 'to': [w * 2.5, h * 1.3]}],
        'autoWaterfalls': True,
        'farland': [{'kind': 'sea', 'toward': 'east', 'spread': 90, 'from': 100, 'weight': 0.5,
                     'at': [10, 10], 'level': 5}]}, indent=1).encode())
    verts = (w + 1) * (h + 1)
    lakes = [(100.0, 12.0, 100.0, 1), (w * 2.5, 8.0, h * 2.5, 0)]
    extras = b'WKBMAP\0\0' + struct.pack('<I', 1)
    extras += b'HFRC' + struct.pack('<I', verts) + bytes((i * 37) % 256 for i in range(verts))
    extras += b'LAKE' + struct.pack('<II', 4 + 13 * len(lakes), len(lakes)) + b''.join(
        struct.pack('<fffB', *l) for l in lakes)
    files.setdefault('build/map.wkbmap', extras)
    print('SAVEFUZZ map: %s' % ', '.join('%s %d' % (k, len(v)) for k, v in sorted(files.items())), flush=True)
    dirs = []
    for w in range(workers):
        d = root / ('w%d' % w)
        shutil.copytree(root / 'base', d, ignore=shutil.ignore_patterns('log.txt', 'mapfuzz base', 'netmaps'))
        cfg = (d / 'wkconfig.json').read_text().replace(str(root / 'base'), str(d)).replace(
            str(root / 'base').replace('\\', '\\\\'), str(d).replace('\\', '\\\\'))
        (d / 'wkconfig.json').write_text(cfg)
        dirs.append(d)
    rng = random.Random(seed)
    work = []
    for i in range(cases):
        f = dict(files)
        work.append((i, mutate_map(f, rng), f))
    import threading
    lock = threading.Lock()
    free = list(range(workers))

    def run(item):
        i, what, f = item
        with lock:
            w = free.pop()
        d = dirs[w] / 'case'
        try:
            shutil.rmtree(d, ignore_errors=True)
            for name, data in f.items():
                (d / name).parent.mkdir(parents=True, exist_ok=True)
                (d / name).write_bytes(data)
            env = dict(os.environ, WKB_TEST='MapFuzz', WKB_FUZZ_MAP=str(d))
            try:
                p = subprocess.run([str(tm.EXE)], cwd=dirs[w], env=env, capture_output=True, timeout=180)
                log = p.stdout.decode('utf-8', errors='replace')
                code = p.returncode
            except subprocess.TimeoutExpired as e:
                log = (e.stdout or b'').decode('utf-8', errors='replace')
                code = None
            if code is None and 'Error:' in log:
                verdict = 'refused'
            elif code is None:
                verdict = 'hung'
            elif 'SAVEFUZZ map played' in log:
                verdict = 'loaded'
            elif 'SAVEFUZZ map refused' in log or 'Error:' in log:
                verdict = 'refused'
            else:
                verdict = 'crashed'
            if verdict in ('crashed', 'hung'):
                keep = root / ('case%d' % i)
                shutil.rmtree(keep, ignore_errors=True)
                shutil.copytree(d, keep)
                tail = ' | '.join(log.strip().splitlines()[-3:])
                print('SAVEFUZZ case %d %s (exit %s): %s; kept %s; last: %s' % (
                    i, verdict, hex(code & 0xffffffff) if code is not None else '-', what, keep, tail[-300:]), flush=True)
            return verdict
        finally:
            with lock:
                free.append(w)

    with ThreadPoolExecutor(workers) as ex:
        verdicts = list(ex.map(run, work))
    counts = {v: verdicts.count(v) for v in ('loaded', 'refused', 'crashed', 'hung')}
    print('SAVEFUZZ %d map cases: %d played, %d refused, %d crashed, %d hung' % (
        cases, counts['loaded'], counts['refused'], counts['crashed'], counts['hung']))
    return finish(root, counts)


def unknown_names(text):
    """One case per kind of line that names something: a name the game set doesn't have, on every
    line of that kind. (A work order's, found by luck in one case of 60, ended the game.)"""
    kinds = {}
    for line in text.splitlines():
        m = re.match(r'\s*([A-Z][A-Z0-9_]+)\b.*"[^"]+"', line)
        if m:
            kinds[m.group(1)] = kinds.get(m.group(1), 0) + 1
    for kind in sorted(kinds):
        spoiled = re.sub(r'(?m)^(\s*%s\b[^\r\n]*)$' % kind, lambda m: re.sub(r'"([^"]+)"', r'"No such \1"', m.group(1)), text)
        yield 'names of %s (%d lines)' % (kind, kinds[kind]), spoiled


def main():
    if '--map' in sys.argv:
        args = [a for a in sys.argv[1:] if a != '--map']
        return main_map(int(args[0]) if args else 200, int(args[1]) if len(args) > 1 else 1, int(args[2]) if len(args) > 2 else 6)
    args = [a for a in sys.argv[1:] if a not in ('--replay', '--names')]
    cases = int(args[0]) if len(args) > 0 else 200
    seed = int(args[1]) if len(args) > 1 else 1
    workers = int(args[2]) if len(args) > 2 else 6
    if '--replay' in sys.argv:
        return main_replay(cases, seed, workers)
    root = Path(tempfile.mkdtemp(prefix='wkbai_savefuzz_'))
    os.environ['WKB_TEST'] = 'SaveFuzz'
    os.environ.pop('WKB_FUZZ_FILE', None)
    base = tm.Instance(root, 'base', {'test': True})
    try:
        base.proc.wait(timeout=900)
    except subprocess.TimeoutExpired:
        base.stop()
        print('SAVEFUZZ the base save timed out')
        return 1
    out = base.text()
    base.stop()
    m = re.search(r'^SAVEFUZZ base (.*) 1$', out, re.M)
    if not m:
        print('SAVEFUZZ no base save:\n' + out[-2000:])
        return 1
    base_text = Path(m.group(1)).read_text(encoding='latin-1')
    print('SAVEFUZZ base: %d bytes, %d lines' % (len(base_text), base_text.count('\n')), flush=True)
    # a user folder per worker, the base's copied (its ground transitions made once)
    dirs = []
    for w in range(workers):
        d = root / ('w%d' % w)
        shutil.copytree(root / 'base', d, ignore=shutil.ignore_patterns('log.txt'))
        cfg = (d / 'wkconfig.json').read_text().replace(str(root / 'base'), str(d)).replace(
            str(root / 'base').replace('\\', '\\\\'), str(d).replace('\\', '\\\\'))
        (d / 'wkconfig.json').write_text(cfg)
        dirs.append(d)
    rng = random.Random(seed)
    if '--names' in sys.argv:
        work = [(i,) + c for i, c in enumerate(unknown_names(base_text))]
        cases = len(work)
    else:
        work = [(i,) + mutate(base_text, rng) for i in range(cases)]
    results = {}
    free = list(range(workers))
    import threading
    lock = threading.Lock()

    def run(item):
        i, what, text = item
        with lock:
            w = free.pop()
        d = dirs[w]
        try:
            saves = d / 'user' / 'saved' / 'Save_Games'
            saves.mkdir(parents=True, exist_ok=True)
            (saves / 'wkbai fuzz case.sav').write_bytes(text.encode('latin-1', errors='replace'))
            env = dict(os.environ, WKB_TEST='SaveFuzz', WKB_FUZZ_FILE='wkbai fuzz case.sav')
            try:
                p = subprocess.run([str(tm.EXE)], cwd=d, env=env, capture_output=True, timeout=180)
                log = p.stdout.decode('utf-8', errors='replace')
                code = p.returncode
            except subprocess.TimeoutExpired as e:
                log = (e.stdout or b'').decode('utf-8', errors='replace')
                code = None
            # (a refusal's abort under load: the crash reporter's symbols can take minutes)
            if code is None and 'Error:' in log:
                verdict = 'refused'
            elif code is None:
                verdict = 'hung'
            elif 'SAVEFUZZ loaded' in log:
                verdict = 'loaded'
            elif 'Error:' in log:
                verdict = 'refused'
            else:
                verdict = 'crashed'
            if verdict in ('crashed', 'hung'):
                keep = root / ('case%d.sav' % i)
                keep.write_bytes(text.encode('latin-1', errors='replace'))
                tail = ' | '.join(log.strip().splitlines()[-3:])
                print('SAVEFUZZ case %d %s (exit %s): %s; kept %s; last: %s' % (
                    i, verdict, hex(code & 0xffffffff) if code is not None else '-', what, keep, tail[-300:]), flush=True)
            elif verdict == 'refused':
                err = [l for l in log.splitlines() if l.startswith('Error:')]
                results.setdefault('errors', []).append(err[0] if err else '?')
            return verdict
        finally:
            with lock:
                free.append(w)

    with ThreadPoolExecutor(workers) as ex:
        verdicts = list(ex.map(run, work))
    counts = {v: verdicts.count(v) for v in ('loaded', 'refused', 'crashed', 'hung')}
    errs = {}
    for e in results.get('errors', []):
        errs[e] = errs.get(e, 0) + 1
    for e, n in sorted(errs.items(), key=lambda x: -x[1])[:10]:
        print('SAVEFUZZ refused %dx: %s' % (n, e))
    print('SAVEFUZZ %d cases: %d loaded, %d refused, %d crashed, %d hung' % (
        cases, counts['loaded'], counts['refused'], counts['crashed'], counts['hung']))
    return finish(root, counts)


if __name__ == '__main__':
    sys.exit(main())
