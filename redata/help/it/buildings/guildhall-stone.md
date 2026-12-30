---
title: Sede delle gilde
order: 10
translation-of: f769ea00f5da
---

# Sede delle gilde

<!-- gen:icon -->
![Sede delle gilde](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The guildhall is the town's place of learning for crafts. It researches farming improvements, wooden forts, flaming arrows and the wall upgrades, and it unlocks the Blacksmith, Warehouse, Windmill and Sawmill.

## Effetto <!-- #what-it-does -->

- **Research:** farming (more food support per farmer), the Fort, flaming arrows and the three wall upgrades (see the list below).
- **Unlocks** the Blacksmith, Warehouse, Windmill and Sawmill.

## Difesa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Ricerche qui:** [Finimenti](../upgrades/horse-harness.md), [Aratro pesante](../upgrades/heavy-plough.md), [Rotazione delle colture](../upgrades/crop-rotation.md), [Forte (ricerca)](../upgrades/fort-wood.md), [Frecce infuocate](../upgrades/flaming-arrow.md), [Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md), [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)
- **Costruirlo sblocca:** [Fucina](blacksmith.md), [Segheria](sawmill.md), [Magazzino](warehouse-stone.md), [Mulino a vento](windmill.md), [Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Build it early: almost every later economy building needs it.
- The wall research goes in order: [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md), then [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md), then [Battlements to Ramparts](../upgrades/technological-wall-to-celestial-wall.md).
