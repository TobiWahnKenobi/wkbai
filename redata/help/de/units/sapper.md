---
title: Sappeur
order: 10
translation-of: 873e65f8e7b7
---

# Sappeur

<!-- gen:icon -->
![Sappeur](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 150 Nahrung, 25 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Schaden an Gebäuden | 20 pro Schlag |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Sappeur ist der Pionier der Armee. Er errichtet Belagerungsgeräte ([Rammböcke](battering-ram.md), [Belagerungstürme](siege-tower.md), [Triboks](trebuchet.md), [Raketenwerfer](rocket-launcher.md)), hölzerne [Pfahlzäune](../buildings/palings.md), [Übungspuppen](../buildings/training-dummy.md) und Sprengminen und repariert Belagerungsgeräte im Feld. Er kostet 150 Nahrung und 25 Gold in der [Waffenkammer](../buildings/armoury-stone.md) und hat 100 Trefferpunkte; seine eigenen Schläge richten 20 Schaden an Gebäuden an.

## Fähigkeiten <!-- #abilities -->

- **Sprengmine:** Nach der Forschung [Sprengmine](../upgrades/explosive-mine.md) (100 Gold in der Waffenkammer) kann jeder Sappeur eine [Mine](../buildings/explosive-mine.md) legen, umsonst und in einer halben Sekunde. Legt er eine neue, verschwindet seine alte, und stirbt der Sappeur, verschwindet auch die Mine.
- **[Sprengmine legen](../commands/detonate-mine.md) (zünden):** Der Sappeur entzündet eine Lunte, die zur Mine läuft. Die Explosion trifft jede Einheit und jedes Gebäude im Umkreis von 30 m, gleich welcher Seite, mit bis zu 480 Trefferpunkten und 300 Festigkeit in der Mitte, weiter außen weniger. Danach kann der Sappeur eine neue legen.
- **[Entschärfen](../commands/defuse-mine.md):** 5 Sekunden neben einer beliebigen Mine entfernen sie.
- **[Reparieren (Einheit)](../commands/repair-character.md):** Er bessert Belagerungsgeräte, Karren und Schiffe aus, jeweils 3 Trefferpunkte für 1 Holz.
- **[Reparieren (Sappeur)](../commands/sapper-repair.md):** beschleunigt den Bau deiner Pfahlzäune.
- **Pfahlzäune** (20 Holz, 5 Sekunden Bauzeit) kann keine Einheit überqueren. Deine Bogenschützen weichen nicht plänkelnd vor Feinden zurück, wenn ein Pfahlzaun vor ihnen steht.

## Stark gegen <!-- #strong-against -->

- **Mauern und Gebäude**, durch die Belagerungsgeräte, die er baut, und seine Minen.
- **Dicht stehende Truppen**, die über eine Mine laufen.

## Schwach gegen <!-- #weak-against -->

- **Jeder Soldat**: Er hat 100 Trefferpunkte und Rüstung 5.
- **Eigene Truppen** in der Nähe seiner Mine: Die Explosion verschont niemanden.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Sprengmine](../buildings/explosive-mine.md), [Übungspuppe](../buildings/training-dummy.md), [Pfahlzaun](../buildings/palings.md), [Rammbock](battering-ram.md), [Belagerungsturm](siege-tower.md), [Tribok](trebuchet.md), [Raketenwerfer](rocket-launcher.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Sprengmine](../commands/detonate-mine.md)
- [Entschärfen](../commands/defuse-mine.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Reparieren (Einheit)](../commands/repair-character.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Bauen](../commands/build.md)
- [Karren nehmen](../commands/take-cart.md)
- [Reparieren (Sappeur)](../commands/sapper-repair.md)
- [Gebäude fertigstellen](../commands/finish-building.md)
- [Mauer fertigstellen](../commands/finish-wall.md)
- [Mauer reparieren](../commands/repair-wall.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Nimm Sappeure mit der Armee mit: Die Belagerungsgeräte werden an Ort und Stelle gebaut, nahe an den Mauern, die du brechen willst.
- Leg eine Mine in eine Tordurchfahrt oder einen Engpass, zieh deine Männer weiter als 30 m zurück und zünde sie, wenn der Feind darauf steht.
- Umgib deine Bogenschützen mit Pfahlzäunen, damit Kavallerie sie nicht erreicht.
