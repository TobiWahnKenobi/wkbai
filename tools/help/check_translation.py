"""Compares translated help pages with their English ones.

    python -I tools/help/check_translation.py de [units ui/hud/minimap ...]

For each page (all, or the folders and pages named) it reports what a translation must keep and has
lost: link targets, pictures, heading names (<!-- #... -->), code, fenced blocks, generated parts,
table shapes and numbers; and lines still in English. Decimal signs may differ (2.5 / 2,5).
Exit code 1 when anything is reported. Standard library only.
"""
import argparse, collections, os, re, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
HELP = os.path.join(ROOT, "redata", "help")
ENGLISH = set("the a and or of to on is are it its you your that this with for from by when which who not "
              "than then there they their can has have be at as if only each every all but does no more them "
              "until while after before into out up".split())
# ... and of these the ones that are words of the language itself
OWN_WORDS = {"fr": set("a or on as".split()), "es": set("a has no".split()), "it": set("a me no".split()), "pt-BR": set("a as do no for".split())}


# Original maps whose names begin with a number, which a translation may spell out ("Vier Gipfel")
MAP_NAMES = re.compile(r"\b(?:4 Peaks|3 Isles)\b")


def read(path):
    text = open(path, encoding="utf-8").read().replace("\r\n", "\n")
    m = re.match(r"---\n(.*?)\n---\n?", text, re.S)
    return text[m.end():] if m else text


def own(text):
    """The translator's part: the generated parts taken out."""
    return re.sub(r"<!-- gen:(.*?) -->.*?<!-- /gen:.*? -->", r"<!-- gen:\1 -->", text, flags=re.S)


def prose(line):
    line = re.sub(r"`[^`]*`|<!--.*?-->|\]\([^)]*\)|https?://\S+", " ", line)
    return MAP_NAMES.sub(" ", line)


def facts(text):
    fences = re.findall(r"^[ \t]*```.*?^[ \t]*```", text, re.S | re.M)
    rest = re.sub(r"^[ \t]*```.*?^[ \t]*```", "", text, flags=re.S | re.M)
    plain = "\n".join(prose(l) for l in rest.split("\n"))
    plain = re.sub(r"(?<=\d)[ \u00a0\u202f](?=\d{3}(?!\d))", ".", plain)  # (50 000 is 50,000)
    return {
        "links": collections.Counter(re.findall(r"\]\(([^)]*)\)", rest)),
        "code": collections.Counter(re.findall(r"`([^`]+)`", rest)),
        "fenced blocks": collections.Counter(fences),
        "generated parts": collections.Counter(re.findall(r"<!-- gen:.*? -->", rest)),
        "bullets": collections.Counter({"-": len(re.findall(r"^\s*(?:-|\d+\.) ", rest, re.M))}),
        "table rows": collections.Counter({"|": len(re.findall(r"^\|", rest, re.M))}),
        "numbers": collections.Counter(n.replace(",", ".") for n in re.findall(r"(?<![A-Za-z])\d+(?:[.,]\d+)*", plain)),
    }


def anchors(text):
    out = []
    for line in re.sub(r"^[ \t]*```.*?^[ \t]*```", "", text, flags=re.S | re.M).split("\n"):
        m = re.match(r"^(#{1,6})\s+(.*?)\s*$", line)
        if m:
            a = re.search(r"<!--\s*#([\w-]+)\s*-->", m.group(2))
            s = re.sub(r"[`*_\[\]()]", "", re.sub(r"<!--.*?-->", "", m.group(2))).strip().lower().replace(" ", "-")
            out.append((len(m.group(1)), a.group(1) if a else re.sub(r"[^a-z0-9\-]", "", s)))
    return out


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("lang")
    ap.add_argument("pages", nargs="*")
    a = ap.parse_args()
    base, n_pages, n_bad = os.path.join(HELP, a.lang), 0, 0
    for dp, dirs, fs in os.walk(base):
        dirs.sort()
        for f in sorted(fs):
            page = os.path.relpath(os.path.join(dp, f), base).replace("\\", "/")
            if not page.endswith(".md") or not os.path.exists(os.path.join(HELP, "en", page)):
                continue
            if a.pages and not any(page[:-3] == p.strip("/") or page.startswith(p.strip("/") + "/") for p in a.pages):
                continue
            n_pages += 1
            en, tr = own(read(os.path.join(HELP, "en", page))), own(read(os.path.join(dp, f)))
            bad = []
            fe, ft = facts(en), facts(tr)
            if a.lang == "es":  # (Spanish writes 2,000 as 2000, and 10,000 with a separator)
                for f in (fe, ft):
                    f["numbers"] = collections.Counter(re.sub(r"^(\d)\.(\d{3})$", r"\1\2", n) for n in f["numbers"].elements())
            for k in fe:
                lost, extra = fe[k] - ft[k], ft[k] - fe[k]
                if lost or extra:
                    bad.append(f"{k}: missing {dict(lost)} extra {dict(extra)}")
            # (the top heading is the page's title: it has no name to keep)
            ae, at = anchors(en)[1:], anchors(tr)[1:]
            if ae != at:
                bad.append(f"headings: missing {[x for x in ae if x not in at]} extra {[x for x in at if x not in ae]}")
            for i, line in enumerate(re.sub(r"^[ \t]*```.*?^[ \t]*```", "", tr, flags=re.S | re.M).split("\n")):
                words = re.findall(r"[^\W\d_]+", prose(line).lower())
                hits = sum(w in ENGLISH and w not in OWN_WORDS.get(a.lang, ()) for w in words)
                if hits >= 3 and hits > 0.2 * len(words):
                    bad.append("English: " + line[:110])
            if bad:
                n_bad += 1
                print(page)
                for b in bad:
                    print("   ", b[:400])
    print(f"{n_pages} pages checked, {n_bad} with something to look at")
    sys.exit(1 if n_bad else 0)


if __name__ == "__main__":
    main()
