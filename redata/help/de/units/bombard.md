---
title: Bombarde
order: 10
translation-of: 0060df1fe37a
---

# Bombarde

<!-- gen:icon -->
![Bombarde](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 100 Holz, 50 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,5, hinten 0,5) |
| Fernkampfangriff | 45 alle 10 s, Reichweite 150 m |
| Schaden an Gebäuden | 50 pro Geschoss |
| Tempo | 3,7 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Bombarde ist eine frühe Kanone: 45 Schaden (50 an Gebäuden) etwa alle 10 Sekunden, von 20 m bis rund 150 m Entfernung. Sie benötigt die Forschung [Bombarde](../upgrades/gunpowder.md) und verschwindet aus der Auswahl, sobald du einen reinen Weg einschlägst. Sie hat nur 100 Trefferpunkte, Rüstung 5 vorn und hinten fast keine, und steht anfangs auf „Nicht schießen“.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (Forschung)](../upgrades/gunpowder.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](../buildings/michael-statue.md) oder [Der Weidenmann](../buildings/wickerman.md).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Verhören](../commands/interrogate.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Feuer (Bombarde)](../commands/fire-bombard.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Feuer (Bombarde)](../commands/fire-bombard.md):** 45 Schaden und 50 Schaden an Gebäuden, ein Schuss alle 8–12 s. Sie sucht sich Ziele bis etwa 140 m selbst und schießt aus bis zu 150 m Entfernung. Was näher als 20 m ist, kann sie nicht treffen. Jede Einheit im Umkreis von 8 m um den Einschlag, auch deine eigenen, erleidet ein Zehntel des Schadens.
- **Munition:** 3 Schuss. Munition füllt sich von selbst um etwa 1 Punkt pro Sekunde auf, schneller im Umkreis von 25 m um einen [Vorratswagen](supply-wagon.md) (50 m mit [Nachschubwesen](../upgrades/logistics.md)). Von allein ist ein Schuss nach etwa 43 s wieder da.
- **[Nicht schießen](../commands/hold-fire.md):** Anfangs hält sie das Feuer zurück; gib ihr [Feuer frei](../commands/fire-at-will.md) oder ein Ziel.
- **Pfeilschutz:** Pfeile und Wurfspeere richten nur ein Viertel ihres Schadens an. Sie kommt keine Hänge hinauf, die steiler als 30° sind.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Türme, Forts und Gebäude**: 50 Schaden an Gebäuden pro Schuss, von außerhalb ihrer Reichweite.
- **Schwere Ziele.** Eine Kugel richtet bei einem Ritter 33 an, bei einem [Imperialen Pikenier](man-at-arms.md) 30 und selbst bei einem [Behemoth](behemoth.md) oder [Abaddon](abaddon.md) noch 20, wo Pfeile nichts ausrichten.
- **Bogenschützen**: Ihre Pfeile richten von vorn nichts bei ihr aus.

## Schwach gegen <!-- #weak-against -->

- **Kavallerie und alles, was nahe herankommt.** Unter 20 m kann sie nicht schießen; ein Ritter richtet 24 pro Schlag an, und sie hat 100 Trefferpunkte. Jede Art von Kavallerie und Infanterie gilt als gut gegen sie.
- **Musketiere**: 15 pro Kugel.

## Tipps <!-- #tips -->

- Beschieße Türme und Forts aus sicherer Entfernung.
- Nimm einen [Vorratswagen](supply-wagon.md) mit: Drei Schuss sind schnell weg, und allein lädt sie nur langsam nach.
- Schütze sie mit Piken oder Speeren vor Kavallerie.
