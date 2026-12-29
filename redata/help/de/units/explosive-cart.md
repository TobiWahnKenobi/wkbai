---
title: Sprengkarren
order: 10
translation-of: fc811a45e4cc
---

# Sprengkarren

<!-- gen:icon -->
![Sprengkarren](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 50 Gold |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 200 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 10 alle 2 s |
| Tempo | 5 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Sprengkarren ist eine fahrende Bombe: Fahr ihn neben ein Ziel und lass ihn [sprengen](../commands/trigger-explosives.md). Er kostet 200 Nahrung und 50 Gold in der [Waffenkammer](../buildings/armoury-stone.md) und benötigt ein [Observatorium](../buildings/observatory.md). Er hat 200 Trefferpunkte und Pfeilschutz, aber keinen Angriff.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Observatorium](../buildings/observatory.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Sprengen](../commands/trigger-explosives.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Sprengen](../commands/trigger-explosives.md):** Entzündet eine Lunte, die 30 Sekunden brennt; der Aufladebalken zählt die Zeit herunter. Solange die Lunte brennt, steigt das Tempo des Karrens von 5 auf 8. Dann explodiert er und ist weg.
- **Die Explosion** trifft jede Einheit und jedes Gebäude im Umkreis von 30 m, auch deine eigenen, und durchschlägt jede Rüstung: bis zu 480 Trefferpunkte und 300 Festigkeit direkt daneben, bis auf null abfallend bei 30 m. Der Ring, den du beim Auswählen siehst, misst nur 20 m.
- **Brandpfeile** von Bogenschützen oder Brandern zünden ihn in zwei von drei Fällen sofort, ob die Lunte brennt oder nicht.
- **Auf einem Schiff:** Explodiert er an Bord einer [Kogge](cog.md), ist auch sie zerstört.
- **Pfeilschutz:** Pfeile und Wurfspeere richten nur ein Viertel ihres Schadens an.

## Stark gegen <!-- #strong-against -->

- **Torhäuser, Mauern und Gebäude**: 300 Schaden an Gebäuden in der Mitte der Explosion.
- **Dichte Formationen**: 480 in der Mitte töten alles außer den größten Ungeheuern.

## Schwach gegen <!-- #weak-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Unterwegs erwischt werden.** Ein Ritter richtet 24 pro Schlag an, und der Karren kann sich nicht wehren.
- **Brandpfeile**, die ihn mitten unter deinen eigenen Truppen hochgehen lassen können.

## Tipps <!-- #tips -->

- Entzünde die Lunte etwa 30 s, bevor er das Ziel erreicht, und halte deine eigenen Truppen mehr als 30 m entfernt.
- Setze ihn gegen Torhäuser und dichte Formationen ein.
- Halte ihn von feindlichen Bogenschützen mit Brandpfeilen fern.
