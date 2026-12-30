---
title: Brander
order: 10
translation-of: 7a6e6c8c6365
---

# Brander

<!-- gen:icon -->
![Brander](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 200 Holz |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 70 |
| Rüstung | 10 (vorn 1, Seiten 1, hinten 1) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 30 alle 2 s, Reichweite 35 m |
| Schaden an Gebäuden | 5 pro Geschoss |
| Tempo | 10 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Brander ist ein schnelles (Tempo 10), aber zerbrechliches Schiff mit 70 Trefferpunkten und Rüstung 1, das Schiffe und Ufer mit brennenden Pfeilen überschüttet: drei alle 2 Sekunden mit je 30 Schaden. Er kostet 100 Nahrung und 200 Holz im [Hafen](../buildings/dock-wood.md).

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

- **[Salve aus Brandpfeilen](../commands/arrow-boat-attack.md):** Alle 2 s schießt er 3 brennende Pfeile auf Feinde im Umkreis von 35 m: je 30 Schaden und 5 Schaden an Gebäuden. Es sind keine gewöhnlichen Pfeile, Pfeilschutz hilft also nicht gegen sie. Gebäude setzen sie nicht in Brand, einen [Sprengkarren](explosive-cart.md) können sie aber zünden.
- **[Reparieren (im Hafen)](../commands/docking.md):** Im Umkreis von 25 m um deinen Hafen wird das Schiff um 10 Trefferpunkte pro Sekunde repariert, für 1 Holz pro Sekunde.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Schiffe auf kurze Entfernung.** 22 pro Pfeil bei einem [Korsaren](arrow-boat.md), 20 an der Seite einer [Kogge](cog.md), 8 sogar bei einer [Galeasse](bombard-boat.md), drei Pfeile alle 2 s.
- **Truppen am Ufer**, auch Belagerungsgeräte und Geistliche mit Pfeilschutz: 18 gegen die Vorderseite eines Ritters, 25 gegen die eines Mangonels.

## Schwach gegen <!-- #weak-against -->

- **Korsaren.** Eine Salve aus drei Bolzen (je 25) versenkt ihn.
- **Alles, was zurückschießt**: 70 Trefferpunkte halten zwei Kugeln einer Galeasse oder fünf Pfeile aus.
- **Reichweite**: Mit 35 m muss er nah heran.

## Tipps <!-- #tips -->

- Schick mehrere auf einmal: Sie brennen schnell und sterben schnell.
- Nutze ihr Tempo, um an Galeassen und Koggen heranzukommen, und halte dich von Korsaren fern.
