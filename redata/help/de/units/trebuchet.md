---
title: Tribok
order: 10
translation-of: a4452e819bf2
---

# Tribok

<!-- gen:icon -->
![Tribok](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 500 Holz |
| Bauzeit | 40 s |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 300 |
| Rüstung | 5 (vorn 5, Seiten 5, hinten 5) |
| Nahkampfangriff | 5 alle 2 s |
| Fernkampfangriff | 75 alle 12 s, Reichweite 160 m |
| Schaden an Gebäuden | 65 pro Geschoss |
| Tempo | 2 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Tribok ist ein riesiges Belagerungskatapult: etwa alle 12 Sekunden ein Stein mit 75 Schaden (65 an Gebäuden), von 20 m bis 160 m Entfernung. Ein [Sappeur](sapper.md) baut ihn für 200 Nahrung und 500 Holz nach der Forschung [Tribok](../upgrades/trebuchet.md) im [Observatorium](../buildings/observatory.md); der Bau dauert 40 Sekunden. Ein so gebauter Tribok hat 400 Trefferpunkte (die 300 in der Tabelle gehören zu einer anderen Ausführung in den Spieldaten), Rüstung 5 rundum und **kann sich nicht bewegen**.

![Ein Tribok beschießt einen feindlichen Turm](shot:gamedata-trebuchet)

## Fähigkeiten <!-- #abilities -->

- **[Feuer (Tribok)](../commands/fire-trebuchet.md):** Er fährt nicht zu einem Ziel außer Reichweite und schießt auf nichts, was näher als 20 m ist. Jeder Stein verletzt auch alle Einheiten im Umkreis von 8 m um den Einschlag, auch deine und die deiner Verbündeten, mit einem Zehntel seines Schadens abzüglich ihrer jeweiligen Rüstung.
- **Munition:** Ein voller Aufladebalken fasst vier Steine; er füllt sich um etwa 1 pro Sekunde, in der Nähe eines [Vorratswagens](supply-wagon.md) viel schneller. Nach den ersten vier wirft er also etwa alle 33 Sekunden einen Stein.
- **[Griechisches Feuer](../upgrades/greek-fire.md) und [Sprenggeschosse](../upgrades/grapeshot.md):** Nach diesen Forschungen wirft er stattdessen Feuertöpfe oder Sprenggeschosse, ein Schuss pro vollem Balken. Griechisches Feuer setzt Gebäude im Umkreis von 10 m in Brand.
- Pfeile richten bei ihm nur ein Viertel ihres Schadens an.
- Löschst du einen Tribok, bekommst du die Hälfte von Holz und Nahrung zurück, weniger, wenn er beschädigt ist.

## Stark gegen <!-- #strong-against -->

- **Türme, Forts und Mauern**: Mit 160 m reicht er weiter als sie.
- **Andere Belagerungsgeräte**, laut Spiel das bevorzugte Ziel von Belagerungsgeräten.
- **Truppenmassen**: 67 pro Stein gegen die Vorderseite eines [Speerkämpfers](spearman.md), 60 gegen die eines [Imperialen Pikeniers](man-at-arms.md).

## Schwach gegen <!-- #weak-against -->

- **Kavallerie**: Ein [Ritter](knight.md) richtet 24 pro Schlag an, und der Tribok kann auf kurze Entfernung weder fliehen noch zurückschießen.
- **Musketiere**: Kugeln richten 15 pro Schuss an.
- **Raketenwerfer** (200 m) schießen weiter als er, feindliche Triboks genauso weit.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Sappeur](sapper.md) (das Gerät wird an Ort und Stelle wie ein Gebäude errichtet und rollt dann los)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Tribok](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Feuer (Tribok)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Dank seiner Reichweite zerstört er Türme und Forts, ohne in ihre Reichweite zu kommen.
- Einmal gebaut, kann er sich nicht bewegen: Lass ihn den Sappeur dort bauen, wo du ihn brauchst, höchstens 160 m vom Ziel entfernt.
- Lass Speerkämpfer bei ihm; gegen Reiter ist er hilflos.
