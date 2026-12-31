---
title: Kathedrale
order: 10
translation-of: f969fdbe079a
---

# Kathedrale

<!-- gen:icon -->
![Kathedrale](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 600 Holz, 150 Gold |
| Bauzeit | 200 s |
| Festigkeit (Zustand des Gebäudes) | 1000 |
| Reparaturkosten | 600 Holz, 150 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Kathedrale bildet Bischöfe und Inquisitoren aus. Hier erforschst du [Schild Gottes](../upgrades/masonry.md), [Chirurgie](../upgrades/surgery.md), den [Kreuzzug](../upgrades/crusade.md) und die [Armbrust](../upgrades/crossbow.md). Sie macht aus deinem Bergfried die Imperiale Burg.

## Was es bewirkt <!-- #what-it-does -->

- **Frömmigkeit.** Nach dem [Kreuzzug](../upgrades/crusade.md) sammelt jede Kathedrale Frömmigkeit: 1,4 alle 1,9 Sekunden (etwa 44 pro Minute). Vor dem Kreuzzug kommt von selbst keine hinzu, aber [betende](../commands/pray-for-righteousness.md) Geistliche können eine Kathedrale bis auf 100 füllen. Nach dem Kreuzzug fasst sie 400, nach der [Hexenjagd](../upgrades/malleus-maleficarum.md) 1000 und 1200, sobald du die [Statue des Erzengels](michael-statue.md) gebaut hast.
- **Taten Gottes.** [Bischöfe](../units/bishop.md) verbrauchen die Frömmigkeit aller deiner Kathedralen zusammen: [Visionen](../commands/inflict-vision.md) 100, [Pest verbreiten](../commands/inflict-plague.md) 300, [Mit Blindheit schlagen](../commands/inflict-blindness.md) 400, [Erdbeben auslösen](../commands/inflict-earthquake.md) 900 (nach der Hexenjagd), [Blitzschlag herabrufen](../commands/inflict-lightning.md) 700 (mit der Statue). Alle stehen auf der [Seite des Bischofs](../units/bishop.md).
- **Imperiale Burg:** Ist die Kathedrale fertig, wird dein Bergfried zur Imperialen Burg.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 1000.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** feuerfest. Brandpfeile setzen das Gebäude nicht in Brand; die Brandstiftung eines Spions, Griechisches Feuer und Blitzschlag können es trotzdem.
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kloster](monastery.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bischof](../units/bishop.md), [Inquisitor](../units/inquisitor.md)
- **Forschung hier:** [Schild Gottes](../upgrades/masonry.md), [Chirurgie](../upgrades/surgery.md), [Kreuzzug](../upgrades/crusade.md), [Armbrust](../upgrades/crossbow.md)
- **Der Bau schaltet frei:** [Bischof](../units/bishop.md), [Skriptorium](scriptorium.md), [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md), [Ausbau zum Heiligen Kapitel](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Bischöfe finden](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Der Kreuzzug macht den Weg frei für die Statue des Erzengels und die ersten Taten Gottes.
- Eine Kathedrale fasst 400 Frömmigkeit: Bau mehrere, um für die großen Taten zu sparen.
- Mit der [Armbrust](../upgrades/crossbow.md) schießt jeder in deinen Forts und Türmen.
