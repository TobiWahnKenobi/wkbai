---
title: Gildenhaus
order: 10
translation-of: f769ea00f5da
---

# Gildenhaus

<!-- gen:icon -->
![Gildenhaus](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The guildhall is the town's place of learning for crafts. It researches farming improvements, wooden forts, flaming arrows and the wall upgrades, and it unlocks the Blacksmith, Warehouse, Windmill and Sawmill.

## Was es bewirkt <!-- #what-it-does -->

- **Research:** farming (more food support per farmer), the Fort, flaming arrows and the three wall upgrades (see the list below).
- **Unlocks** the Blacksmith, Warehouse, Windmill and Sawmill.

## Verteidigung <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Dorf](village-wood.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Forschung hier:** [Pferdegeschirr](../upgrades/horse-harness.md), [Schwerer Pflug](../upgrades/heavy-plough.md), [Fruchtfolge](../upgrades/crop-rotation.md), [Fort](../upgrades/fort-wood.md), [Brandpfeile](../upgrades/flaming-arrow.md), [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md), [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md), [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md)
- **Der Bau schaltet frei:** [Schmiede](blacksmith.md), [Sägewerk](sawmill.md), [Lagerhaus](warehouse-stone.md), [Windmühle](windmill.md), [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Build it early: almost every later economy building needs it.
- The wall research goes in order: [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md), then [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md), then [Battlements to Ramparts](../upgrades/technological-wall-to-celestial-wall.md).
