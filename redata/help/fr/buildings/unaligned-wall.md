---
title: Mur fortifié
order: 10
translation-of: 0daa2534f086
---

# Mur fortifié

<!-- gen:facts -->
```facts
blueprint: Unaligned Wall
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 30 bois |
| Durée de construction | 10 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 25 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The stone wall (unaligned wall) replaces the stockade after [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md): strength 500 per section, and existing stockades turn to stone. Sections can be raised into towers.

## Effet <!-- #what-it-does -->

- **Blocks the way:** enemies must break through or come in by a gate.
- **Towers:** select a section and use [Upgrade to Fortified Tower](../upgrades/upgrade-to-unaligned-tower.md) to raise it into a tower for five archers.
- **Next:** [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md) rebuilds it stronger.

## Défense <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md) ou [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Transformer le mur en tour fortifiée](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Use [Upgrade to Fortified Tower](../upgrades/upgrade-to-unaligned-tower.md) on wall sections at corners and gates.
