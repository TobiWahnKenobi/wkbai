"""The rules wkbai loads against the game set's own text: for each order its tasks, flags, conditions
and sequences, for each command its conditions, for each commission its requirements, for each work
order its assignments. A parser's mistake that drops some of them shows here at once.

Needs the game set's files as text: WKB_GS_TEXT, the folder that holds "Warrior Kings Game Set"
(default C:\\Dev\\gsfull, unpacked from data.bcp); skipped without it.
Run: python tests/test_loaded_rules.py
"""
import collections
import os
import re
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import test_matchmaking as tm

TEXT = Path(os.environ.get('WKB_GS_TEXT', r'C:\Dev\gsfull')) / 'Warrior Kings Game Set'
SEQS = ('INITIALISATION', 'START', 'RESUMPTION', 'SUSPENSION', 'TERMINATION', 'CANCELLATION')


def loaded():
    os.environ['WKB_TEST'] = 'LoadedRules'
    try:
        root = tempfile.mkdtemp(prefix='wkbai_rules_')
        i = tm.Instance(root, 'Rules', {'test': True})
    finally:
        del os.environ['WKB_TEST']
    try:
        i.proc.wait(timeout=180)
    finally:
        text = i.text()
        i.stop()
    if 'RULES end' not in text:
        raise RuntimeError('no rules printed (%s):\n%s' % (root, text[-1500:]))
    shutil.rmtree(root, ignore_errors=True)
    rules = {}
    for line in text.splitlines():
        if line.startswith('RULES ') and '|' in line:
            kind, name, *values = line[6:].split('|')
            rules[kind, name.lower()] = values
    return rules


def written():
    """The same from the text, by block; a block's own lines only (not those of a sequence in it)."""
    blocks = collections.defaultdict(list)
    for path in sorted(TEXT.rglob('*')):
        if path.suffix.lower() not in ('.cpp', '.gsf', '.h'):
            continue
        kind = None
        for line in path.read_text(encoding='latin-1').splitlines():
            line = line.split('//')[0].strip()
            if not kind:
                m = re.match(r'(ORDER|COMMAND|COMMISSION|WORK_ORDER)\s+"([^"]+)"', line)
                if m:
                    kind, key, own = m.group(1), (m.group(1), m.group(2).lower()), []
            elif re.match('END_%s\\b' % kind, line):
                blocks[key].append(own)
                kind = None
            else:
                own.append(line)
    return blocks


def count(own, tag, rest=''):
    return sum(1 for l in own if re.match(r'%s\b\s*%s' % (tag, rest), l))


def expect(kind, own):
    if kind == 'ORDER':
        flag = lambda f: str(min(1, count(own, 'FLAG', '"?' + f)))
        expected = [str(count(own, 'USE_TASK')), flag('CYCLE_ORDER'), flag('CANNOT_INTERRUPT_ORDER'), flag('OVERRIDE_NON_INTERRUPTIBLE_ORDERS'),
                    str(min(1, count(own, 'REPLACES_SPAWN_ORDER'))), str(count(own, 'PRE_CONDITION'))]
        seqs = ''
        for s in SEQS:
            at = [n for n, l in enumerate(own) if re.match(s + r'_SEQUENCE\b', l)]
            end = [n for n, l in enumerate(own) if re.match('END_' + s + r'_SEQUENCE\b', l)]
            seqs += str(int(any(re.match(r'ACTION\b', l) for a, e in zip(at, end) for l in own[a:e])))
        expected.append(seqs)
    elif kind == 'COMMAND':
        expected = [str(min(1, count(own, 'USE_ORDER'))), str(count(own, 'CONDITION_IMPOSSIBLE')), str(count(own, 'CONDITION_WAIT')),
                    str(count(own, 'CONDITION_WARNING')), str(count(own, 'CURSOR_AVAILABLE'))]
    elif kind == 'COMMISSION':
        expected = [str(count(own, t + '_REQUIREMENT')) for t in ('CHARACTER', 'BUILDING', 'UPGRADE')]
    else:
        expected = [str(count(own, 'ASSIGN_WORKERS'))]
    return expected


class LoadedRules(unittest.TestCase):
    def test_against_the_text(self):
        if not TEXT.is_dir():
            self.skipTest('no game set text at %s' % TEXT)
        rules, blocks = loaded(), written()
        wrong, seen = [], collections.Counter()
        for (kind, name), values in rules.items():
            if (kind, name) not in blocks:
                seen[kind + ' without a block'] += 1
                continue
            # (a name written more than once: files the game set doesn't use are in the folder too)
            versions = [expect(kind, own) for own in blocks[kind, name]]
            seen[kind] += 1
            if values not in versions:
                wrong.append('%s "%s": loaded %s, written %s' % (kind, name, values, versions))
        print('  compared:', dict(seen))
        self.assertGreater(seen['ORDER'], 100)
        self.assertFalse(wrong, '%d differ:\n%s' % (len(wrong), '\n'.join(wrong[:20])))


if __name__ == '__main__':
    unittest.main()
