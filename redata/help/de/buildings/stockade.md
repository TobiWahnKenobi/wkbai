---
title: Palisade
order: 10
translation-of: e7ef95f71f2a
---

# Palisade

<!-- gen:icon -->
![Palisade](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 30 Holz |
| Bauzeit | 5 s |
| Festigkeit (Zustand des Gebäudes) | 100 |
| Reparaturkosten | 30 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The stockade is the first wall: a wooden fence, cheap (30 wood) and quick to put up, but weak (strength 100). After [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md) you build stone walls instead.

## Was es bewirkt <!-- #what-it-does -->

- **Grows with the city.** Each new city building pushes the palisade out around it ([placing a building](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Blocks the way:** enemies must break through or come in by a gate.
- **Turns to stone** after [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md).

## Verteidigung <!-- #defence -->

- **Strength:** 100.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 30% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Lay a line of it by right-dragging; drag off the line to turn a corner ([laying a wall](../controls/building-placement.md#laying-a-wall)).
- Put a [gatehouse](stockade-gatehouse-closed.md) in the line so your own units can get through.
- It burns easily: research the stone wall before the enemy has flaming arrows.
