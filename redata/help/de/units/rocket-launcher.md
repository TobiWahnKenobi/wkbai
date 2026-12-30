---
title: Raketenwerfer
order: 10
translation-of: a64f5d62baec
---

# Raketenwerfer

<!-- gen:icon -->
![Raketenwerfer](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 500 Holz, 500 Gold |
| Bauzeit | 80 s |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 400 |
| Rüstung | 5 (vorn 5, Seiten 5, hinten 5) |
| Nahkampfangriff | 20 alle 6 s |
| Sichtweite | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Raketenwerfer verschießt Raketen, die Rüstung ignorieren. Ein [Sappeur](sapper.md) baut ihn für 500 Holz und 500 Gold in 80 Sekunden, sobald [Raketentechnik](../upgrades/rocketry.md) erforscht ist. Er hat 400 Trefferpunkte und Rüstung 5 und ist anfangs aufgeprotzt: Zum Schießen muss er abgeprotzt werden, und abgeprotzt kann er sich nicht bewegen.

## Fähigkeiten <!-- #abilities -->

- **[Rakete abfeuern](../commands/fire-rocket.md):** von 25 m bis 200 m Entfernung. Eine Rakete kostet alles im Umkreis von 10 m um den Einschlag 150 Trefferpunkte und 250 Festigkeit und alles im Umkreis von 30 m 60 Trefferpunkte und 80 Festigkeit. Die getroffene Einheit oder das getroffene Gebäude verliert weitere 150 und 250. Rüstung, Forschung und Pfeilschutz zählen nicht, und sie trifft auch deine eigenen und verbündete Einheiten.
- **Munition:** eine Rakete pro vollem Aufladebalken; der Balken füllt sich in etwa 38 Sekunden, in der Nähe eines [Vorratswagens](supply-wagon.md) schneller.
- **[Aufprotzen](../commands/limber.md)** (5 Sekunden) macht ihn fahrbereit, mit Tempo 3; **[Abprotzen](../commands/unlimber.md)** stellt ihn wieder auf. Aufgeprotzt kann er nicht schießen.
- Ist er aufgestellt, richten Pfeile bei ihm nur ein Viertel ihres Schadens an.

## Stark gegen <!-- #strong-against -->

- **Dichte Formationen**: Eine Rakete kann einen ganzen Block Männer zerschlagen.
- **Schwer gepanzerte Ziele**: Der [Erzengel](michael.md), Riesen, Elefanten und die [Untote Legion](undead-legion.md) erleiden den vollen Schaden.
- **Gebäude**: 580 Festigkeit bei dem Gebäude, das sie trifft.

## Schwach gegen <!-- #weak-against -->

- **Kavallerie**: Ein [Ritter](knight.md) richtet 24 pro Schlag an, und unter 25 m kann er nicht schießen und aufgestellt nicht davonfahren.
- **Langsames Feuer**: alle 38 Sekunden eine Rakete.
- **Eigene Truppen** nahe am Ziel.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Sappeur](sapper.md) (das Gerät wird an Ort und Stelle wie ein Gebäude errichtet und rollt dann los)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Raketentechnik](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Verhören](../commands/interrogate.md)
- [Aufprotzen](../commands/limber.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Rakete abfeuern](../commands/fire-rocket.md)
- [Halt](../commands/halt.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Abprotzen](../commands/unlimber.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Zum Fahren [aufprotzen](../commands/limber.md), zum Schießen [abprotzen](../commands/unlimber.md); überleg dir vorher, wo er stehen soll.
- Schieß in feindliche Formationen, bevor deine Truppen dran sind, nie in ein Handgemenge.
- Bewache ihn gut: Einmal aufgestellt, kann er nicht entkommen.
