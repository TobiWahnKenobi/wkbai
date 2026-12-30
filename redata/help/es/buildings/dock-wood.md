---
title: Puerto
order: 10
translation-of: 5dec0b20ba9e
---

# Puerto

<!-- gen:icon -->
![Puerto](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 200 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The dock builds ships: cogs to carry troops and goods, and warships (Corsairs, Fire Boats, Carracks, Galleasses). It can also run supply routes over sea or land.

## Efecto <!-- #what-it-does -->

- **Builds ships** (see the list below; [ships](../mechanics/naval.md)).
- **Repairs ships:** a damaged boat is mended at a dock ([Repair (Docking)](../commands/docking.md)).
- **Supply lines:** cogs carry goods between docks, carts overland ([supply routes](../mechanics/naval.md#supply-routes)).
- **Only without AI Generals:** it is offered only when no AI plays ([docks](../mechanics/naval.md#docks-only-without-ai-generals)).

## Defensa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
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
- **Entrena:** [Coca](../units/cog.md), [Brulote](../units/fire-boat.md), [Corsario](../units/arrow-boat.md), [Galeaza](../units/bombard-boat.md), [Carraca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Establecer una línea de suministro por mar](../commands/set-up-oversea-supply-route.md)
- [Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md)
- [Borrar línea de suministro](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Only maps with water need one.
- [Up Overseas Supply Line](../commands/set-up-oversea-supply-route.md) lets cogs carry goods home from far away.
