# Translating wkbai

One file per language: `<code>.po` holds wkbai's own texts, `<code>.game.po` the original game's.
They are ordinary PO files: any text editor or PO editor (such as Poedit) opens them.

## Helping with a language

1. Open `redata/lang/<code>.po` in your wkbai folder and change the `msgstr` lines. Restart wkbai to see them.
2. Entries marked `#, machine` were translated by a machine. Once you have checked one, remove the word `machine`.
3. Send the file as a pull request or attach it to an issue at https://github.com/TobiWahnKenobi/wkbai.

What you send is published under wkbai's licence, the GPL-3.

## Rules

- Keep the places in braces, such as `{name}`, exactly as they are. Their order may change.
- `\n` is a line break. Keep blank lines (`\n\n`).
- Buttons are narrow: keep them short. German-length words are fine where the English has room.
- An entry with `msgid_plural` needs all the plural forms of the language.
- `fuzzy` means that the English changed since. The game shows the English until you have looked at the entry and removed the word.
- Never change `msgctxt` or `msgid`.
- Use the same word for the same thing everywhere.

## The original game's texts

`<code>.game.po` does not contain the originals: they belong to the rights holders of the game.
`msgid` is the text's key in `Languages/Language.txt` of your own copy, where you can look it up.
`msgctxt` is a hash of the original. If a mod changes a text, its own words are shown.
Keep `%s` and `%d` in the original's order.

## The timeline's chronicle

The chronicle has a book per language, `redata/chronicle/<code>.txt` (English: `english.txt`, whose head explains the format). It is not translated line by line: write sentences that sound right in your language, at least ten for each `[slot]`, in the order and with the clauses your language wants.

- Every small word is the book's: articles, "and", numbers, plurals, units and settlements.
- A fact can be asked for in a form that you name yourself: `{SIDE:dat}` looks for the word `@PLAYER:dat`, then `@PLAYER`, then takes the plain name. `de.txt` shows cases and genders.
- A unit's gender (`@GENDER.Trebuchet = m`) selects `@UNIT.unnamed-m`; a named unit's is not known.
- The announcements on the screen are the words `@NEWS.…`: one line each, all of them needed.
- The AI generals have the names of `<code>.game.po`. Where a name changes with its case, the book has it as `@GENERAL:dat.KANG_THE_MERCILESS`.
- A hero's epithet ("Sigurd the Valiant", the lists in `redata/names`) is the word `@EPITHET.the-Valiant`; `@EPITHET.f-the-Valiant` where it differs for a woman. The French epithets stay French.
- While a slot is missing, the whole chronicle is told in English, never a mixture.
- The tests "Chronicle story" and "Chronicle sweep" (`tests/test_builtin.py`) tell 2,000 events in every language and look for gaps and for English.

## For developers

- Lua: `tr("key", "English", { name = value })`, `trn("key", "{n} tree", "{n} trees", n)`. In a table made as the script loads: `FE_Texts{ trk("key", "English") }`.
- C++: `Tr("key", "English", { { "name", value } })`, `TrN(...)` (`wkbai/Localization.h`).
- Write the key and the English as literals: the tools find them there. Never build a sentence from pieces.
- A translated text never goes into the simulation, a save or a network packet.
- After changing texts: `python tools/lang/status.py update --exe <wkbai.exe>`, then translate what it lists.
- A release has the languages in `redata/lang/shipped.txt`, and every text of theirs must be translated: `tools/package.py` runs `tools/lang/status.py --release` and stops otherwise. Languages that aren't complete are left out.
- The installer's texts (`installer.*`) are in `packaging/installer-texts.tsv`; NSIS takes at most 1,000 characters each.
