---
title: Maison des guildes
order: 10
translation-of: f769ea00f5da
---

# Maison des guildes

<!-- gen:icon -->
![Maison des guildes](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The guildhall is the town's place of learning for crafts. It researches farming improvements, wooden forts, flaming arrows and the wall upgrades, and it unlocks the Blacksmith, Warehouse, Windmill and Sawmill.

## Effet <!-- #what-it-does -->

- **Research:** farming (more food support per farmer), the Fort, flaming arrows and the three wall upgrades (see the list below).
- **Unlocks** the Blacksmith, Warehouse, Windmill and Sawmill.

## Défense <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Harnais de cheval](../upgrades/horse-harness.md), [Charrue lourde](../upgrades/heavy-plough.md), [Rotation des cultures](../upgrades/crop-rotation.md), [Fort (recherche)](../upgrades/fort-wood.md), [Flèches enflammées](../upgrades/flaming-arrow.md), [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md), [Passage au rempart](../upgrades/technological-wall-to-celestial-wall.md)
- **Sa construction débloque :** [Forge](blacksmith.md), [Scierie](sawmill.md), [Entrepôt](warehouse-stone.md), [Moulin à vent](windmill.md), [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Build it early: almost every later economy building needs it.
- The wall research goes in order: [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md), then [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md), then [Battlements to Ramparts](../upgrades/technological-wall-to-celestial-wall.md).
