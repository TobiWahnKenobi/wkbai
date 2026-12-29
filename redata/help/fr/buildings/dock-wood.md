---
title: Port
order: 10
translation-of: 854aa0e022ec
---

# Port

<!-- gen:icon -->
![Port](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 200 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The dock builds ships: cogs to carry troops and goods, and warships (arrow boats, fire boats, mangonel boats, bombard boats). It can also run supply routes over sea or land.

## Effet <!-- #what-it-does -->

- **Builds ships** (see the list below; [ships](../mechanics/naval.md)).
- **Repairs ships:** a damaged boat is mended at a dock ([Repair (Docking)](../commands/docking.md)).
- **Supply lines:** cogs carry goods between docks, carts overland ([supply routes](../mechanics/naval.md#supply-routes)).
- **Only without AI Generals:** it is offered only when no AI plays ([docks](../mechanics/naval.md#docks-only-without-ai-generals)).

## Défense <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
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
- **Forme :** [Cogue](../units/cog.md), [Brûlot](../units/fire-boat.md), [Corsaire](../units/arrow-boat.md), [Galéasse](../units/bombard-boat.md), [Caraque](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Établir une ligne de ravitaillement par mer](../commands/set-up-oversea-supply-route.md)
- [Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md)
- [Annuler le ravitaillement](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Only maps with water need one.
- [Up Overseas Supply Line](../commands/set-up-oversea-supply-route.md) lets cogs carry goods home from far away.
