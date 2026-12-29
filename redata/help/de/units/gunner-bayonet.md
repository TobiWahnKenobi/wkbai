---
title: Musketier mit Bajonett
order: 10
translation-of: a1362943de18
---

# Musketier mit Bajonett

<!-- gen:icon -->
![Musketier mit Bajonett](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 15 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 80 |
| Rüstung | 6 (vorn 10, Seiten 5, hinten 2) |
| Nahkampfangriff | 35 alle 3 s |
| Schaden an Gebäuden | 1 pro Geschoss |
| Tempo | 4,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Nach der Forschung [Bajonett](../upgrades/upgrade-to-bayonet.md) (im [Skriptorium](../buildings/scriptorium.md) oder in der [Universität](../buildings/university.md), 180 s) wird jeder [Musketier](gunner.md) zum Musketier mit Bajonett. Er schießt wie ein Musketier, hat aber 80 statt 50 Trefferpunkte und Rüstung 5 vorn. Mit aufgepflanztem Bajonett wird er zu schwerer Infanterie: Er kann nicht schießen, kämpft aber im Nahkampf mit einem Schlag von 35 Schaden alle 3 Sekunden und Rüstung 10 vorn.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
- **Entsteht aus:** [Musketier](gunner.md), [Bajonett](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bajonett](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Besetzen](../commands/garrison.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Bajonett abnehmen](../commands/convert-to-gunner.md)
- [Üben](../commands/train.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Feuer (Kugel)](../commands/fire-bullet.md)
- [Bajonett aufpflanzen](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **Muskete (Bajonett abgenommen):** [Feuer (Kugel)](../commands/fire-bullet.md), 20 Schaden etwa alle 4 s, Reichweite 70 m, 16 Schuss, braucht freie Sicht. Kugeln durchschlagen Pfeilschutz.
- **[Bajonett aufpflanzen](../commands/convert-to-bayonet.md):** Er pflanzt das Bajonett auf. Nun kämpft er als schwere Infanterie und kann nicht mehr schießen.
- **[Bajonett abnehmen](../commands/convert-to-gunner.md):** Er nimmt das Bajonett wieder ab, um zu schießen.
- Jeder Wechsel dauert so lange wie die Ladebewegung des Soldaten.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Schwere Kavallerie, mit aufgepflanztem Bajonett.** 23 pro Schlag gegen die Vorderseite eines Ritters, und ein Ritter richtet bei ihm nur 19 an. Das Spiel stuft ihn als gut gegen schwere Kavallerie ein, und schwere Kavallerie, die ihn in Formation von vorn trifft, dreht ab.
- **Belagerungsgeräte und Geistliche, mit der Muskete**, wie beim einfachen Musketier: 15 pro Kugel, wo Pfeile nichts ausrichten.

## Schwach gegen <!-- #weak-against -->

- **Geschosse, bei aufgepflanztem Bajonett.** Er kann nicht mehr zurückschießen; das Spiel stuft Bogenschützen und berittene Bogenschützen als gut gegen ihn ein.
- **Leichte Kavallerie**: Speerwerfer und berittene Bogenschützen halten Abstand.
- **Echte schwere Infanterie in einem langen Handgemenge**: Ein [Waffenknecht](pikeman.md) richtet bei ihm 25 pro Schlag an.

## Tipps <!-- #tips -->

- Schieß, solange der Feind anrückt, und pflanze die Bajonette auf, wenn die Kavallerie herankommt, statt die Musketiere niederreiten zu lassen.
- Nimm die Bajonette wieder ab, sobald die Kavallerie weg ist: Die Kugeln eines Musketiers sind mehr wert als seine Klinge.
