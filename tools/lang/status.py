"""The translations of wkbai's texts (redata/lang/<code>.po; docs: redata/lang/TRANSLATING.md).

    python tools/lang/status.py                    what is missing or outdated, per language
    python tools/lang/status.py update [code ...]  brings the .po files up to the code's texts: new
                                                   ones added empty, changed ones marked "fuzzy" with
                                                   the old English kept, unused ones removed
    python tools/lang/status.py fill <code> <list> takes translations from a text file, a line
                                                   "<key>|<text>" each ("||" between plural forms,
                                                   \\n for a line break), and marks them "machine"
    python tools/lang/status.py game-fill <code> <list>
                                                   the same for the original game's texts, by their
                                                   keys, for the originals in game-texts.tsv
                                                   ("<key>@<hash>" where a key has several)
    python tools/lang/status.py --release          the release gate: fails while any text of a
                                                   language in redata/lang/shipped.txt is missing,
                                                   outdated or has other places than the English.
                                                   Languages not in it are left out of releases

    python tools/lang/status.py game-list <Language.txt ...>
                                                   writes tools/lang/game-texts.tsv from the original
                                                   game's texts (your own copy's): per text its key,
                                                   its hash and its printf places, never the text

    --exe <wkbai.exe>   asks this build for the options', pages' and keys' texts and writes them to
                        tools/lang/interface.tsv; without it that file is used as it is

The texts are read from the calls tr, trk, trn (Lua) and Tr, TrN (C++), whose key and English are
written out as literals. The original game's texts have files of their own (<code>.game.po), which
hold no English: only each text's key and a hash of the original (Loc::GameTextHash).
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
LANG = ROOT / 'redata' / 'lang'
INTERFACE = Path(__file__).resolve().parent / 'interface.tsv'
# the installer's texts (packaging/wkbai.nsi), in the same .po files
INSTALLER = ROOT / 'packaging' / 'installer-texts.tsv'
# the languages releases have; the others in redata/lang are left out until they are complete
SHIPPED = LANG / 'shipped.txt'  # (the game reads it too: Loc::IsComplete)
# the timeline's chronicle: a book of its own per language (<code>.txt, English english.txt)
CHRONICLE = ROOT / 'redata' / 'chronicle'
GAME = Path(__file__).resolve().parent / 'game-texts.tsv'
# Sources whose texts players see but which have no keys yet: no release with a language in it
# while one is left. Remove a line once its texts are tr(...) calls. (The help has a folder per language
# instead: tools/package.py checks it with tools/help/translation.py and check_translation.py)
WITHOUT_KEYS = {}
# What writes the sentences HostText.cpp knows
HOST_SOURCES = ['plugins/eos/eos_plugin.cpp', 'wkbai/server.cpp', 'wkbai/ServerLockstep.cpp', 'wkbai/ServerRelay.cpp', 'wkbai/BuildIdentity.cpp', 'wkbai/file.cpp',
                'wkbai/client.cpp', 'wkbai/interface/QuickStartMenu.cpp', 'wkbai/interface/FrontEnd.cpp', 'relay/RelayServer.cpp', 'wkbai/NetMaps.cpp',
                'wkbai/matchmaking/NakamaService.cpp', 'wkbai/matchmaking/HttpClient.cpp']
# and those of its other sentences: the map compiler's, the frame's passes
WRITERS = {'host.': HOST_SOURCES, 'mapc.': ['wkbai/MapFolder.cpp', 'wkbai/MapMaterials.cpp', 'wkbai/MapObjects.cpp', 'wkbai/MapWater.cpp', 'wkbai/WaterDesign.cpp'],
           'pass.': ['wkbai'], 'err.': ['wkbai']}
STRING = r'"((?:[^"\\]|\\.)*)"'
# whole numbers' plural forms (Localization.cpp's KnownLanguages), where not 2
FORMS = {'zh-CN': 1, 'zh-TW': 1, 'ja': 1, 'ko': 1, 'th': 1, 'vi': 1, 'id': 1, 'ru': 3, 'uk': 3, 'pl': 3, 'cs': 3,
         'ro': 3, 'es': 3, 'fr': 3, 'it': 3, 'pt-BR': 3, 'pt-PT': 3}


def unescape(s):
    out, i = [], 0
    while i < len(s):
        if s[i] == '\\' and i + 1 < len(s):
            i += 1
            out.append({'n': '\n', 't': '\t', 'r': '\r'}.get(s[i], s[i]))
        else:
            out.append(s[i])
        i += 1
    return ''.join(out)


def escape(s):
    return s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\t', '\\t').replace('\r', '\\r')


class Text:
    def __init__(self, key, english, plural, where):
        self.key, self.english, self.plural, self.where = key, english, plural, [where]


class Entry:
    def __init__(self):
        self.comments, self.flags, self.previous = [], set(), None
        self.key, self.id, self.plural, self.text = None, '', None, []


def source_texts(problems):
    """{key: Text} of every call in the sources."""
    texts = {}

    def add(key, english, plural, where):
        known = texts.get(key)
        if known and (known.english, known.plural) != (english, plural):
            problems.append(f'{where}: "{key}" has another English here than in {known.where[0]}')
        elif known:
            known.where.append(where)
        else:
            texts[key] = Text(key, english, plural, where)

    files = sorted((ROOT / 'redata').glob('*.lua')) + sorted((ROOT / 'wkbai').rglob('*.cpp')) + sorted((ROOT / 'wkbai').rglob('*.h'))
    skip = {'Localization.cpp', 'Localization.h', 'LocalizationLua.h', 'test.cpp'}
    for path in files:
        if path.name in skip or path.name.endswith('Test.cpp') or 'imgui' in path.parts:
            continue
        source = path.read_text(encoding='utf-8', errors='replace')
        lua = path.suffix == '.lua'
        if not lua:  # (a literal written over several lines is one text)
            source = re.sub(r'(?<!\\)"[ \t]*\r?\n\s*"', '', source)
        name = path.relative_to(ROOT).as_posix()
        for call in re.finditer((r'\b(trn|trk|tr)\(' if lua else r'\b(TrN|TrLine|TrId|Tr)\(') + r'\s*' + STRING + r'\s*,\s*' + STRING + r'(?:\s*,\s*' + STRING + ')?', source):
            before = source[source.rfind('\n', 0, call.start()) + 1:call.start()]
            if ('--' if lua else '//') in before:
                continue
            line = source.count('\n', 0, call.start()) + 1
            plural = call.group(1) in ('trn', 'TrN')
            if plural and call.group(4) is None:
                problems.append(f'{name}:{line}: "{call.group(2)}" has no plural text')
                continue
            add(unescape(call.group(2)), unescape(call.group(3)), unescape(call.group(4)) if plural else None, f'{name}:{line}')
    # the sentences HostText.cpp knows by their English: their words must still be in the sources
    # that write them, else such a sentence would show in English
    for prefix, sources in WRITERS.items():
        paths = [p for f in sources for p in ([ROOT / f] if (ROOT / f).is_file() else sorted((ROOT / f).rglob('*.cpp')))
                 if p.name != 'HostText.cpp' and 'imgui' not in p.parts]
        written = '\n'.join(re.sub(r'"\s*\n\s*"', '', p.read_text(encoding='utf-8', errors='replace')) for p in paths)

        def is_written(part):
            """Whole, or in two pieces put together there (a word chosen in between)."""
            return part in written or any(part[:i] in written and part[i:] in written for i in range(3, len(part) - 2))

        for key, text in texts.items():
            if key.startswith(prefix):
                for part in re.split(r'\{\w+\}', text.english):
                    part = escape(part.strip())
                    if not (is_written(part) if prefix != 'pass.' else f'"{part}"' in written or f'"PS_{part}"' in written):  # (or a shader's name)
                        problems.append(f'{text.where[0]}: "{key}": no source writes "{part}"')
    for row in INSTALLER.read_text(encoding='utf-8').splitlines():
        key, english = row.split('\t', 1)
        add(key, unescape(english), None, 'packaging/installer-texts.tsv:0')
    if INTERFACE.exists():
        for row in INTERFACE.read_text(encoding='utf-8').splitlines():
            key, english = row.split('\t', 1)
            add(key, unescape(english), None, 'the options and keys')
    else:
        problems.append(f'{INTERFACE.name} is missing: run with --exe')
    return texts


def shipped():
    """The codes in shipped.txt."""
    lines = [line.split('#')[0].strip() for line in SHIPPED.read_text(encoding='utf-8').splitlines()]
    return [line for line in lines if line]


def read_po(path):
    """[Entry], the header entry (no key) first if there is one."""
    entries, e, field = [], Entry(), None

    def finish():
        nonlocal e, field
        if e.key is not None or e.text:
            entries.append(e)
        e, field = Entry(), None

    for line in path.read_text(encoding='utf-8-sig').splitlines() + ['']:
        line = line.strip()
        if not line:
            finish()
            continue
        if line.startswith('#'):
            if line.startswith('#,'):
                e.flags |= {f.strip() for f in line[2:].split(',') if f.strip()}
            elif line.startswith('#|'):
                m = re.match(r'#\| msgid ' + STRING, line)
                if m:
                    e.previous = unescape(m.group(1))
            elif not line.startswith('#:') and not line.startswith('#~'):
                e.comments.append(line)
            continue
        m = re.match(r'(msgctxt|msgid_plural|msgid|msgstr(?:\[\d+\])?)?\s*' + STRING + '$', line)
        if not m:
            sys.exit(f'{path.name}: cannot read the line: {line}')
        word, value = m.group(1), unescape(m.group(2))
        if word:
            field = 'msgstr' if word.startswith('msgstr') else word
            if field == 'msgctxt':
                e.key = value
            elif field == 'msgid':
                e.id = value
            elif field == 'msgid_plural':
                e.plural = value
            else:
                e.text.append(value)
        elif field == 'msgctxt':
            e.key += value
        elif field == 'msgid':
            e.id += value
        elif field == 'msgid_plural':
            e.plural += value
        elif field == 'msgstr':
            e.text[-1] += value
    return entries


def write_po(path, header, entries, texts):
    out = list(header.comments) + ['msgid ""', 'msgstr ""']
    out += [f'"{escape(l)}\\n"' for l in header.text[0].split('\n') if l] + ['']
    for e in entries:
        out += e.comments
        where = texts[e.key].where if e.key in texts else []
        # (the file only: line numbers would change this file with every change of the code)
        out += [f'#: {w}' for w in sorted({w.rsplit(":", 1)[0] for w in where})]
        if e.flags:
            out.append('#, ' + ', '.join(sorted(e.flags)))
        if e.previous is not None:
            out.append(f'#| msgid "{escape(e.previous)}"')
        out.append(f'msgctxt "{escape(e.key)}"')
        out.append(f'msgid "{escape(e.id)}"')
        if e.plural is not None:
            out.append(f'msgid_plural "{escape(e.plural)}"')
            out += [f'msgstr[{i}] "{escape(t)}"' for i, t in enumerate(e.text)]
        else:
            out.append(f'msgstr "{escape(e.text[0])}"')
        out.append('')
    path.write_text('\n'.join(out), encoding='utf-8', newline='\n')


def places(text):
    return set(re.findall(r'\{\w+\}', text))


def compare(code, entries, texts):
    """The problems of one language: {'missing': [...], 'outdated': [...], 'wrong': [...]}."""
    found = {'missing': [], 'outdated': [], 'wrong': []}
    have = {e.key: e for e in entries if e.key is not None}
    for key, t in texts.items():
        e = have.get(key)
        if e is None or not e.text or not all(e.text):
            found['missing'].append(key)
        elif 'fuzzy' in e.flags or e.id != t.english or e.plural != t.plural:
            found['outdated'].append(key)
        elif t.plural is not None:
            if len(e.text) != FORMS.get(code, 2):
                found['wrong'].append(f'{key}: {len(e.text)} plural forms, {FORMS.get(code, 2)} needed')
            elif places(e.text[-1]) != places(t.plural):
                found['wrong'].append(f'{key}: other places than the English')
        elif places(e.text[0]) != places(t.english):
            found['wrong'].append(f'{key}: other places than the English')
        elif key.startswith('unit.') and printf_places(e.text[0]) != printf_places(t.english):
            found['wrong'].append(f'{key}: other printf places than the English')  # (a slider's format)
    return found


def game_hash(text):
    h = 14695981039346656037
    for b in text.encode('utf-8'):
        h = (h ^ b) * 1099511628211 & 0xffffffffffffffff
    return f'{h:016x}'


def decode_breaks(s):
    # (Language::decodeLineBreaks: \n is a line break, \\ stays as it is)
    return re.sub(r'\\(n|\\)', lambda m: '\n' if m.group(1) == 'n' else m.group(0), s)


def read_game(path):
    """{key: text} of a Language.txt, as the game reads it (the last one of a key counts)."""
    out, comment = {}, False
    for line in Path(path).read_bytes().decode('latin-1').splitlines():
        if comment or line.strip().startswith('/*'):
            comment = '*/' not in line
            continue
        m = re.match(r'\s*([^\s"/]\S*)\s+"([^"]*)"', line)
        if m:
            out[m.group(1)] = decode_breaks(m.group(2))
    return out


def printf_places(text):
    return ''.join(re.findall(r'%[-+ 0-9.]*l{0,2}([a-zA-Z])', text.replace('%%', '')))


def game_list(files):
    rows = set()
    for path in files:
        for key, text in read_game(path).items():
            if re.search(r'[A-Za-z]{2}', text):
                rows.add((key, game_hash(text), printf_places(text)))
    GAME.write_text(''.join('\t'.join(row) + '\n' for row in sorted(rows)), encoding='utf-8', newline='\n')
    print(f'{GAME.name}: {len(rows)} texts')


def game_fill(code, source):
    path = LANG / f'{code}.game.po'
    rows = {}
    for line in GAME.read_text(encoding='utf-8').splitlines():
        key, digest, wanted = line.split('\t')
        rows.setdefault(key, []).append((digest, wanted))
    have = {(e.id, e.key): e for e in read_po(path) if e.key} if path.exists() else {}
    for line in Path(source).read_text(encoding='utf-8').splitlines():
        if not line.strip():
            continue
        key, text = line.split('|', 1)
        text = unescape(text)
        key, _, only = key.partition('@')  # ("<key>@<hash>": that original alone, where one key has several)
        fitting = [digest for digest, wanted in rows.get(key, []) if printf_places(text) == wanted and only in ('', digest)]
        if not fitting:
            print(f'  no original with this key and these places: {key}')
        # (an original changed by a known mod or update has a line of its own; check that it means the same)
        for digest in fitting:
            e = Entry()
            e.key, e.id, e.text, e.flags = digest, key, [text], {'machine'}
            have[(key, digest)] = e
    header = next(e for e in read_po(LANG / f'{code}.po') if e.key is None)
    header.comments = ["# The original game's texts: msgctxt is a hash of the original text, msgid its key in",
                       '# Languages/Language.txt; the original itself is never in this file (redata/lang/TRANSLATING.md)']
    write_po(path, header, [have[k] for k in sorted(have)], {})


def compare_game(path):
    """(missing keys, wrong ones, not checked by a person) of the original's texts."""
    rows = [line.split('\t') for line in GAME.read_text(encoding='utf-8').splitlines()] if GAME.exists() else []
    have = {(e.id, e.key): e for e in read_po(path) if e.key} if path.exists() else {}
    missing, wrong = [], []
    for key, digest, wanted in rows:
        e = have.get((key, digest))
        if e is None or not e.text or not e.text[0] or 'fuzzy' in e.flags:
            missing.append(key)
        elif printf_places(e.text[0]) != wanted:
            wrong.append(key)
    return missing, wrong, sum('machine' in e.flags for e in have.values())


def read_book(path):
    """({word: [alternatives]}, {slot: [sentences]}) of a chronicle book, as ChronicleNarrator reads it."""
    words, slots, slot = {}, {}, None
    for line in path.read_text(encoding='utf-8-sig').splitlines():
        line = line.strip()
        if not line or line[0] == '#':
            continue
        if line[0] == '@':
            name, _, alternatives = line[1:].partition('=')
            words.setdefault(name.strip(), []).extend(a.strip() for a in alternatives.split('|') if a.strip())
            slot = None
        elif line[0] == '[' and line[-1] == ']':
            slot = line[1:-1].strip()
        elif slot:
            slots.setdefault(slot, []).append(line)
    return words, slots


def missing_epithets(words):
    """The heroes' English epithets and the English bynames and ships' names (redata/names; the French,
    Swedish and Danish ones stay) a book has no word for."""
    out = {'BYNAME.daughter-of'}
    for culture in ('english', 'norse', 'nordic'):
        section = ''
        for line in (CHRONICLE.parent / 'names' / f'{culture}.txt').read_text(encoding='utf-8-sig').splitlines():
            line = line.strip()
            if line.startswith('['):
                section = line
            elif section == '[epithet]' and line and line[0] != '#':
                out |= {f"EPITHET.{form.replace(' ', '-')}" for form in line.split('|')}
            elif section == '[byname]' and line and line[0] != '#' and (culture != 'nordic' or line.startswith('of ')):
                out.add(f"BYNAME.{line.replace(' ', '-')}")
            elif section == '[ship]' and line and line[0] != '#' and culture != 'nordic':
                out.add(f"SHIP.{line.replace(' ', '-')}")
    return sorted(out - set(words))


def compare_book(code):
    """(sentence slots missing, problems) of a language's chronicle. (What the game puts into the
    sentences, and how they read, the test "Chronicle story" and "Chronicle sweep" check.)"""
    english_words, english = read_book(CHRONICLE / 'english.txt')
    path = CHRONICLE / f'{code}.txt'
    if not path.exists():
        return sorted(english), []
    words, slots = read_book(path)
    wrong = [f'{slot}: no such slot in english.txt' for slot in slots if slot not in english]
    wrong += [f'{slot}: {len(slots[slot])} sentences, 10 needed' for slot in slots
              if slot in english and len(slots[slot]) < min(10, len(english[slot]))]
    forms = {w.split('.')[0].split(':')[1] for w in words if ':' in w.split('.')[0]}
    for text in [t for group in (words, slots) for texts in group.values() for t in texts]:
        if text.count('{') != text.count('}'):
            wrong.append(f'braces: {text}')
        wrong += [f'no word has the form in {{{name}}}: {text}' for name in re.findall(r'\{([^}]*)\}', text)
                  if ':' in name and name.split(':')[1] not in forms]
    # (the announcements are words, but each is needed)
    news = [w for w in english_words if w.startswith('NEWS.') and w not in words]
    return [slot for slot in sorted(english) if slot not in slots] + news + missing_epithets(words), wrong


def update(path, texts):
    code = path.stem
    entries = read_po(path)
    header = next(e for e in entries if e.key is None)
    have = {e.key: e for e in entries if e.key is not None}
    out = []
    for key in sorted(texts):
        t = texts[key]
        e = have.get(key)
        if e is None:
            e = Entry()
            e.key = key
        elif e.text and all(e.text) and (e.id != t.english or e.plural != t.plural):
            e.flags.add('fuzzy')
            if e.previous is None:
                e.previous = e.id
        e.id, e.plural = t.english, t.plural
        n = 1 if t.plural is None else FORMS.get(code, 2)
        e.text = (e.text + [''] * n)[:n]
        out.append(e)
    write_po(path, header, out, texts)


def fill(path, texts, source):
    update(path, texts)
    entries = read_po(path)
    have = {e.key: e for e in entries if e.key is not None}
    for line in Path(source).read_text(encoding='utf-8').splitlines():
        if not line.strip():
            continue
        key, text = line.split('|', 1)
        if key not in have:
            print(f'  no such text: {key}')
            continue
        e = have[key]
        e.text = [unescape(t) for t in text.split('||')] if e.plural is not None else [unescape(text)]
        e.flags = (e.flags - {'fuzzy'}) | {'machine'}
        e.previous = None
    write_po(path, entries[0], [e for e in entries if e.key is not None], texts)


def main():
    args = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    args.add_argument('command', nargs='?', choices=['status', 'update', 'fill', 'game-list', 'game-fill'], default='status')
    args.add_argument('codes', nargs='*')
    args.add_argument('--release', action='store_true')
    args.add_argument('--exe')
    args.add_argument('-v', action='store_true', help='names every text')
    o = args.parse_args()
    if o.exe:
        exe = Path(o.exe).resolve()
        if subprocess.run([str(exe), '--lang-texts', str(INTERFACE)], cwd=exe.parent, stdout=subprocess.DEVNULL).returncode:
            sys.exit('the build could not write its texts')
    if o.command == 'game-list':
        game_list(o.codes)
        return 0
    if o.command == 'game-fill':
        game_fill(o.codes[0], o.codes[1])
        o.codes = o.codes[:1]
    problems = []
    texts = source_texts(problems)
    print(f'{len(texts)} texts, {sum(len(t.english.split()) for t in texts.values())} words')
    if o.command == 'fill':
        fill(LANG / f'{o.codes[0]}.po', texts, o.codes[1])
        o.codes = o.codes[:1]
    files = [p for p in sorted(LANG.glob('*.po')) if not p.name.endswith('.game.po') and (not o.codes or p.stem in o.codes)]
    if o.release:
        codes = shipped()
        print('languages in releases: English' + ''.join(', ' + c for c in codes))
        problems += [f'{c} is in shipped.txt but has no redata/lang/{c}.po' for c in codes if not (LANG / f'{c}.po').exists()]
        files = [p for p in files if p.stem in codes]
        if not codes:
            return 0
        if not INTERFACE.read_text(encoding='utf-8').strip():
            problems.append('interface.tsv is empty: run with --exe')
    if o.command == 'update':
        for path in files:
            update(path, texts)
    open_texts = False
    wrong = bool(problems)
    for path in files:
        entries = read_po(path)
        found = compare(path.stem, entries, texts)
        machine = sum('machine' in e.flags for e in entries)
        print(f'{path.stem}: {len(found["missing"])} missing, {len(found["outdated"])} outdated, {len(found["wrong"])} wrong, {machine} not checked by a person')
        open_texts = open_texts or bool(found['missing'] or found['outdated'])
        wrong = wrong or bool(found['wrong'])
        missing, broken, machine = compare_game(LANG / f'{path.stem}.game.po')
        print(f'{path.stem}, the original game: {len(missing)} missing, {len(broken)} with other places, {machine} not checked by a person')
        open_texts = open_texts or bool(missing) or not GAME.exists()
        wrong = wrong or bool(broken)
        for key in broken:
            print(f'  wrong: {key}')
        missing, broken = compare_book(path.stem)
        print(f'{path.stem}, the chronicle: {len(missing)} kinds of sentences missing, {len(broken)} problems')
        open_texts = open_texts or bool(missing)
        wrong = wrong or bool(broken)
        for text in broken:
            print(f'  wrong: {text}')
        for kind in ('missing', 'outdated', 'wrong'):
            for key in found[kind] if o.v or kind == 'wrong' else []:
                print(f'  {kind}: {key}')
    for p in problems:
        print('PROBLEM', p)
    if o.release and files:
        for source, what in WITHOUT_KEYS.items():
            print(f'NO KEYS YET: {source} ({what})')
            open_texts = True
    if o.release and (open_texts or wrong):
        print('NOT READY for a release: every text of every language in shipped.txt must be translated.')
        return 1
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
