---
title: Palizzata
order: 10
translation-of: e7ef95f71f2a
---

# Palizzata

<!-- gen:icon -->
![Palizzata](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 30 legna |
| Tempo di costruzione | 5 s |
| Solidità (stato dell'edificio) | 100 |
| Costo di riparazione | 30 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The stockade is the first wall: a wooden fence, cheap (30 wood) and quick to put up, but weak (strength 100). After [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md) you build stone walls instead.

## Effetto <!-- #what-it-does -->

- **Grows with the city.** Each new city building pushes the palisade out around it ([placing a building](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Blocks the way:** enemies must break through or come in by a gate.
- **Turns to stone** after [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md).

## Difesa <!-- #defence -->

- **Strength:** 100.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 30% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Lay a line of it by right-dragging; drag off the line to turn a corner ([laying a wall](../controls/building-placement.md#laying-a-wall)).
- Put a [gatehouse](stockade-gatehouse-closed.md) in the line so your own units can get through.
- It burns easily: research the stone wall before the enemy has flaming arrows.
