"""Damaged save games: wkbai either loads one and plays on, or refuses it with its own "Error:"
message. It must never crash (an access violation, a hang).

The base save is a skirmish with a Lua AI after 60 s (test.cpp's Test_SaveFuzz). Each case is that
save changed one way: cut short, a line dropped, doubled or swapped, a number made huge, negative,
NaN or infinite, a word made into garbage. Each loads, plays 5 s and saves again.

Run: python tests/test_save_fuzz.py [cases=200] [seed=1] [workers=6]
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


def main():
    cases = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    workers = int(sys.argv[3]) if len(sys.argv) > 3 else 6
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
            if code is None:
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
    return 1 if counts['crashed'] or counts['hung'] else 0


if __name__ == '__main__':
    sys.exit(main())
