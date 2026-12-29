---
title: Statistik und Zeitleiste
order: 90
translation-of: 36dc19d6b508
---

# Statistik und Zeitleiste <!-- #statistics-and-timeline -->

Zwei eigene Fenster von wkbai begleiten das laufende Spiel. Öffne und schließe sie mit **F6** und **F7** oder mit den [Schaltflächen „Statistik“ und „Zeitleiste“](top-bar.md#statistics-and-timeline) in der oberen Leiste. Du kannst sie verschieben und ihre Größe ändern.

## Statistik <!-- #statistics -->

![Das Statistikfenster mit der Goldkurve](shot:hud-statistics)

**F6.** Eine Tabelle mit den neuesten Zahlen, eine Zeile je Spieler:

| Spalte | Was |
|---|---|
| Nahrung, Material, Gold | Vorrat |
| Bauern, Soldaten, Gebäude | Wie viele er hat |
| Einh. verloren, Geb. verloren | Seit dem Beginn (getötet, zerstört oder erobert) |

Die Zahlen werden alle 10 Spielsekunden erfasst.

### Die Kurve <!-- #the-graph -->

Wähle unter der Tabelle bei **Kurve** einen Wert (Nahrung, Material, Gold, Bauern, Soldaten oder Gebäude). Die Linie jedes Spielers zeigt in seiner Farbe den bisherigen Verlauf des Spiels. Oben links steht der höchste Wert, unten rechts die Spielzeit.

**Wer zu sehen ist:** du und deine Verbündeten. Hast du gewonnen oder verloren (und siehst weiter zu) oder läuft eine Aufzeichnung, alle Spieler.

## Zeitleiste <!-- #timeline -->

![Die Zeitleiste, als Chronik erzählt](shot:hud-timeline)

**F7.** Die Ereignisse des Spiels: Schlachten, Belagerungen, Überfälle, gegründete und zerstörte Dörfer. Jedes ist nach der Region benannt, in der es geschah („Schlacht bei Ergor“, „Belagerung von Karak Ungor“, „Überfall bei Fenmoor“). wkbai gibt den Regionen jeder Karte eigene Namen.

Im Spiel siehst du (bei eingeschaltetem Kriegsnebel) nur die Ereignisse, die du mitbekommen hast: in deiner Sichtweite oder mit eigenen Einheiten darin. In einer Aufzeichnung und nach dem Ende des Spiels siehst du alle.

**In deiner Sprache:** Beide Ansichten, der Export und die Meldungen erscheinen in der [Sprache](help:option/language), die du gewählt hast, und die offene Zeitleiste wechselt sofort mit. Die Namen der Regionen bleiben, wie sie sind. In einer Sprache, deren Chronik noch nicht vollständig ist, erscheint sie auf Englisch.

Es gibt zwei Ansichten, umschaltbar oben im Fenster (die Wahl bleibt gespeichert, Option [Zeitleiste (F7) als Chronik erzählt](help:option/timelineChronicle)):

### Ansicht „Chronik“ <!-- #chronicle-view -->

Der Bericht eines Geschichtsschreibers, das Älteste zuerst, wie ein Tagebuch. Jeder Eintrag hat sein Datum, seinen Titel und einen Absatz mit den Spielern in ihren Farben. Solange du am Ende liest, folgt das Fenster dem neuesten Eintrag.

### Ansicht „Statistik“ <!-- #statistics-view -->

Die nackten Zahlen, das Neueste zuerst: die Zeit, das Ereignis und für jede Seite, wie viele kämpften und was sie verlor, nach Typ („Die heilige Jane: 23 im Kampf, Verluste: 7 (4 Speerkämpfer, 3 Bogenschützen)“). Darunter, wo es passt: **Meiste besiegte Gegner**, **Zerstört durch**, **Dabei** (anwesende Helden) und **Gefallen** (Helden, die dort starben).

### Klicken <!-- #clicking -->

- **Der Titel eines Eintrags:** Die Kamera blickt auf den Ort.
- **Der Name einer Einheit** (ein Link): Lebt deine eigene Einheit noch, wird sie ausgewählt und die Kamera blickt auf sie; auf eine fremde blickt sie, wenn du sie sehen kannst; sonst geht die Kamera dorthin, wo es geschah.

### Export <!-- #export -->

**Exportieren...** rechts neben der Umschaltung speichert die Zeitleiste als Datei, zum Behalten oder Weitergeben:

- **Markdown (.md):** einfacher Text mit leichten Auszeichnungen (Namen fett, Einheiten kursiv), für Foren, Wikis und Notizen;
- **Webseite (.html):** öffnet sich in jedem Browser, mit den Spielern in ihren Farben auf einer dunklen Seite.

Die Datei enthält, was das Fenster zeigt (die Ereignisse, die du gesehen hast, oder alle in einer Aufzeichnung und nach dem Spiel), und beide Ansichten in einem: Datum, Titel und Absatz jedes Ereignisses, dann seine Zahlen. Sie landet im Ordner **chronicles** in [wkbais eigenem Ordner](../../files.md#your-own-folder) (`%APPDATA%\wkbai\chronicles`) und ist nach Datum und Uhrzeit benannt („Chronicle 2026-11-24 21-05-12.html“). Die Zeile unter der Umschaltung nennt sie dann: **Öffnen** zeigt die Datei, **Ordner** den Ordner, **x** blendet die Zeile aus.

## Meldungen <!-- #announcements -->

Wenn auf deiner Seite (oder der eines Verbündeten) ein Held aufsteigt oder fällt, gleitet oben auf dem Bildschirm eine Zeile mit seinem Namen herein und verblasst nach 6 Sekunden. In einer Aufzeichnung wird jedes Ereignis so gemeldet: siehe [Steuerung der Aufzeichnung](replay-controls.md#events).
