---
title: Kathedrale
order: 10
translation-of: 58eb5ab73fc2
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

The cathedral trains bishops and inquisitors and researches [Shield of God](../upgrades/masonry.md), [Surgery](../upgrades/surgery.md), the [Crusade](../upgrades/crusade.md) and the [Crossbow](../upgrades/crossbow.md). It turns your Keep into the Imperial Castle.

## Was es bewirkt <!-- #what-it-does -->

- **Piety.** After the Crusade every Cathedral gathers piety: 1.4 every 1.9 seconds (about 44 a minute), up to 400 each; 1200 each once you build the [Statue of the Archangel](michael-statue.md).
- **Acts of God.** [Bishops](../units/bishop.md) spend the piety of all your cathedrals together: [Inflict Vision](../commands/inflict-vision.md) 100, [Inflict Plague](../commands/inflict-plague.md) 300, [Inflict Blindness](../commands/inflict-blindness.md) 400, [Inflict Lightning](../commands/inflict-lightning.md) 700, [Inflict Earthquake](../commands/inflict-earthquake.md) 900.
- **Imperial Castle:** finishing it turns your Keep into the Imperial Castle.

## Verteidigung <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** fireproof. Flaming arrows don't set it alight; a spy's arson, Greek fire and lightning still can.
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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
- **Der Bau schaltet frei:** [Bischof](../units/bishop.md), [Galeasse](../units/bombard-boat.md), [Skriptorium](scriptorium.md), [Universität](university.md), [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md), [Ausbau zum Heiligen Kapitel](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Bischöfe finden](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- The Crusade opens the Statue of the Archangel and the first acts of God.
- One Cathedral holds 400 piety: build more to save up for the great acts.
- The [Crossbow](../upgrades/crossbow.md) makes everyone in your forts and towers shoot.
