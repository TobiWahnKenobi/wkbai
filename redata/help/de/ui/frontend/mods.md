---
title: Mods
order: 80
translation-of: 20256ab7471d
---

# Mods <!-- #mods -->

Die Mod-Verwaltung führt alle Mods auf, die wkbai gefunden hat. Du kannst jede ein- und ausschalten und ihre Reihenfolge festlegen.

![Die Seite „Mods“ mit einigen Mods](shot:frontend-mods)

## Woher Mods kommen <!-- #where-mods-come-from -->

- **Archive:** `.bcp`-Dateien neben der `data.bcp` des Spiels im Spielordner.
- **Ordner:** der Ordner `data\` im Spielordner und jeder Mod-Ordner im Ordner `mods` (die Einstellung `modsPath` in `wkconfig.json` kann auf einen anderen Ordner zeigen, siehe [Einstellungen ohne Menü](../../options/config-file.md#modspath)).
- Die `data.bcp` des Spiels selbst wird immer zuerst geladen, unter allen Mods. Das steht auch in der zweiten Zeile der Seite.

## Die Liste der Mods <!-- #the-list-of-mods -->

Eine Zeile je Mod mit Name und Version, darunter ihre Beschreibung (oder um welche Art von Mod es sich handelt) und die Kampagnen, die sie mitbringt. Hat eine eingeschaltete Mod ein Problem, steht es stattdessen in Rot unter ihrem Namen. Passen nicht alle Mods hinein, scrollt das Mausrad die Liste.

## An und aus <!-- #on-and-off -->

Die erste Schaltfläche jeder Zeile schaltet die Mod **An** oder **Aus**. Eine ausgeschaltete Mod ist grau und wird nicht geladen.

## Hoch und runter <!-- #up-and-down -->

**Hoch** und **Runter** verschieben eine Mod in der Liste. Sobald du eine verschiebst, wird die Liste zu deiner eigenen Ladereihenfolge: Eine Mod weiter unten überschreibt die darüber, wo beide dieselbe Datei ändern. Die Zeile oben auf der Seite sagt dir, welche Reihenfolge gilt.

## Anwenden <!-- #apply -->

Lädt die Mods so, wie die Liste sie jetzt zeigt. Die Schaltfläche leuchtet, sobald du etwas geändert hast. Änderungen gelten erst, wenn du darauf klickst.

## Originalreihenfolge <!-- #original-order -->

Kehrt zur Regel des Originalspiels zurück: Jede Datei kommt aus dem Archiv oder Ordner mit der neuesten Fassung, egal, wie die Liste geordnet ist. Die Schaltfläche leuchtet nur, solange deine eigene Reihenfolge gilt; klicke danach auf „Anwenden“.

## Zurück <!-- #back -->

Führt zurück ins [Hauptmenü](main.md), ohne Änderungen zu übernehmen, die du nicht angewendet hast. Esc tut dasselbe.

## Tipps <!-- #tips -->

- Streiten sich zwei Mods um dieselbe Datei, schieb die weiter nach unten, die gewinnen soll.
- Im Mehrspielermodus muss eine Mod, die die Spielregeln ändert, mit der des Hosts übereinstimmen; Mods, die nur Aussehen oder Klänge ändern, sind frei. Wie streng das gehandhabt wird, entscheidet der Host, siehe [die Einstellungen des Hosts](multiplayer/host.md#mods).

> wkbai: Das Originalspiel hat keine Mod-Verwaltung; es liest einfach alle Archive und den Ordner `data`, und die neueste Datei gewinnt. In wkbai gibt es das weiter als „Originalreihenfolge“.
