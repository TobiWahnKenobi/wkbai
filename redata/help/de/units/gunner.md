---
title: Musketier
order: 10
translation-of: c1049df46942
---

# Musketier

<!-- gen:icon -->
![Musketier](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 15 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 50 |
| Rüstung | 6 (vorn 2, Seiten 1, hinten 0) |
| Nahkampfangriff | 15 alle 2 s |
| Fernkampfangriff | 20 alle 4,2 s, Reichweite 70 m |
| Schaden an Gebäuden | 1 pro Geschoss |
| Tempo | 5,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Musketier schießt etwa alle 4 Sekunden mit einer Muskete, 20 Schaden, bis zu 70 m weit. Er kostet 100 Nahrung und 15 Gold in der [Kaserne](../buildings/barracks-stone.md) und benötigt die Forschung [Bombarde](../upgrades/gunpowder.md), [Schießpulver](../upgrades/celestial-gunpowder.md) oder eine [Universität](../buildings/university.md). Er verschwindet aus der Auswahl, sobald du einen reinen Weg einschlägst (Statue des Erzengels oder Weidenmann). Er hat 50 Trefferpunkte und Rüstung 2 vorn.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (Forschung)](../upgrades/gunpowder.md) oder [Schießpulver](../upgrades/celestial-gunpowder.md) oder Bau: [Universität](../buildings/university.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](../buildings/michael-statue.md) oder [Der Weidenmann](../buildings/wickerman.md).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Karren nehmen](../commands/take-cart.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Feuer (Kugel)](../commands/fire-bullet.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Feuer (Kugel)](../commands/fire-bullet.md):** 20 Schaden, ein Schuss alle 3,4–5 s, Reichweite 70 m. Er braucht freie Sicht: Über Mauern oder Hügel schießt er nicht.
- **Kugeln durchschlagen Pfeilschutz.** Belagerungsgeräte, Geistliche und Ungeheuer, an denen Pfeile abprallen, erleiden durch Kugeln vollen Schaden.
- **Munition:** 16 Schuss. Munition füllt sich von selbst um etwa 1 Punkt pro Sekunde auf, schneller im Umkreis von 25 m um einen [Vorratswagen](supply-wagon.md) (50 m mit [Nachschubwesen](../upgrades/logistics.md)).
- **[Plänkeln](../commands/skirmish-mode.md):** weicht vor näher kommenden Feinden auf 40 m zurück.
- **[Karren nehmen](../commands/take-cart.md).**
- Die Forschung [Bajonett](../upgrades/upgrade-to-bayonet.md) macht aus jedem Musketier einen [Musketier mit Bajonett](gunner-bayonet.md).

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Belagerungsgeräte und Geistliche.** 15 pro Kugel bei einem Mangonel, einer Bombarde oder einem Bischof, wo ein Pfeil nichts ausrichtet.
- **Leichte Truppen**: 18 bei einem Bogenschützen, 19 bei einem Bauern oder Speerwerfer.
- **Rüstung, besser als Pfeile**: 8 gegen die Vorderseite eines Ritters oder [Waffenknechts](pikeman.md), gegenüber 3 bei einem Pfeil.

## Schwach gegen <!-- #weak-against -->

- **Bogenschützen**: Das Spiel stuft Bogenschützen gegen Musketiere besser ein als umgekehrt, und Bogenschützen können über Deckung hinwegschießen, während der Musketier freie Sicht braucht.
- **Schwere Kavallerie.** Ein Ritter richtet 27 pro Schlag an: zwei Schläge. Schwere Kavallerie gilt als gut gegen alle Schützen.
- **Die schwersten Rüstungen**: 2 bei einem [Krieger der Sonne](pagan-pikeman.md), 1 bei einem [Behemoth](behemoth.md) oder [Abaddon](abaddon.md).

## Tipps <!-- #tips -->

- Musketiere sind empfindlich (50 Trefferpunkte): Halte sie hinter einer Linie.
- Setze sie gegen alles ein, was Pfeile nicht verletzen: Belagerungsgeräte, Geistliche und Ungeheuer mit Pfeilschutz.
- Stell sie in offenes Gelände; hinter einer Hecke oder Kuppe schießen sie nicht.
