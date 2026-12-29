---
title: Korsar
order: 10
translation-of: 84496ca1d322
---

# Korsar

<!-- gen:icon -->
![Korsar](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 400 Holz |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 300 |
| Rüstung | 10 (vorn 8, Seiten 8, hinten 8) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 26 alle 4 s, Reichweite 70 m |
| Tempo | 8 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Korsar ist ein Kriegsschiff voller Bogenschützen: 300 Trefferpunkte, Rüstung 8 auf allen Seiten und Salven aus drei Bolzen mit je 26 Schaden. Er kostet 100 Nahrung und 400 Holz im [Hafen](../buildings/dock-wood.md). Die Bolzen gehen ihm nie aus.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Hafen](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Salve aus Brandpfeilen](../commands/arrow-boat-attack.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Reparieren (im Hafen)](../commands/docking.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Salve aus Brandpfeilen](../commands/arrow-boat-attack.md):** Auf sich gestellt schießt er alle 4 s 3 Bolzen auf die bis zu 3 nächsten feindlichen Einheiten im Umkreis von 70 m. Gibst du ihm ein Ziel, jagt er ihm alle 5 s alle 3 Bolzen hinein.
- Seine Bolzen zählen als Pfeile: Bei allem mit Pfeilschutz wirkt nur ein Viertel.
- **[Reparieren (im Hafen)](../commands/docking.md):** Im Umkreis von 25 m um deinen Hafen wird das Schiff um 10 Trefferpunkte pro Sekunde repariert, für 1 Holz pro Sekunde.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Brander.** Drei Bolzen richten je 25 Schaden an, ein Brander hat 70 Trefferpunkte: Eine Salve versenkt ihn.
- **Truppen am Ufer.** 24 pro Bolzen bei einem Bogenschützen, 14 bei einem Ritter, und immer drei Bolzen auf einmal.
- **Koggen von der Seite** (16 pro Bolzen) und alles ohne Rüstung.

## Schwach gegen <!-- #weak-against -->

- **[Galeassen](bombard-boat.md)**: Rüstung 22 lässt von jedem Bolzen nur 4 durch, während jede Kugel der Galeasse 42 anrichtet.
- **Belagerungsgeräte und Geistliche am Ufer** mit ihrem Pfeilschutz.
- **Brander in Massen**, wenn er sie nicht vorher versenkt: Jeder richtet 22 pro Pfeil an, drei Pfeile alle 2 s.

## Tipps <!-- #tips -->

- Räum feindliche Schiffe und Truppen am Ufer aus dem Weg, bevor deine Koggen anlanden.
- Mach mit ihm Jagd auf Brander; überlass Galeassen deinen eigenen Galeassen.
- Schick ihn zwischen den Kämpfen zum Reparieren in den Hafen zurück.
