---
title: Casa de los gremios
order: 10
translation-of: f769ea00f5da
---

# Casa de los gremios

<!-- gen:icon -->
![Casa de los gremios](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The guildhall is the town's place of learning for crafts. It researches farming improvements, wooden forts, flaming arrows and the wall upgrades, and it unlocks the Blacksmith, Warehouse, Windmill and Sawmill.

## Efecto <!-- #what-it-does -->

- **Research:** farming (more food support per farmer), the Fort, flaming arrows and the three wall upgrades (see the list below).
- **Unlocks** the Blacksmith, Warehouse, Windmill and Sawmill.

## Defensa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Arnés de caballo](../upgrades/horse-harness.md), [Arado pesado](../upgrades/heavy-plough.md), [Rotación de cultivos](../upgrades/crop-rotation.md), [Fuerte (investigación)](../upgrades/fort-wood.md), [Flechas incendiarias](../upgrades/flaming-arrow.md), [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md), [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md)
- **Construirlo desbloquea:** [Herrería](blacksmith.md), [Aserradero](sawmill.md), [Almacén](warehouse-stone.md), [Molino de viento](windmill.md), [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Build it early: almost every later economy building needs it.
- The wall research goes in order: [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md), then [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md), then [Battlements to Ramparts](../upgrades/technological-wall-to-celestial-wall.md).
