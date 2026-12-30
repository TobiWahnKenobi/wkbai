---
title: Porto
order: 10
translation-of: 5dec0b20ba9e
---

# Porto

<!-- gen:icon -->
![Porto](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 200 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The dock builds ships: cogs to carry troops and goods, and warships (Corsairs, Fire Boats, Carracks, Galleasses). It can also run supply routes over sea or land.

## Effetto <!-- #what-it-does -->

- **Builds ships** (see the list below; [ships](../mechanics/naval.md)).
- **Repairs ships:** a damaged boat is mended at a dock ([Repair (Docking)](../commands/docking.md)).
- **Supply lines:** cogs carry goods between docks, carts overland ([supply routes](../mechanics/naval.md#supply-routes)).
- **Only without AI Generals:** it is offered only when no AI plays ([docks](../mechanics/naval.md#docks-only-without-ai-generals)).

## Difesa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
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
- **Addestra:** [Cocca](../units/cog.md), [Brulotto](../units/fire-boat.md), [Corsaro](../units/arrow-boat.md), [Galeazza](../units/bombard-boat.md), [Caracca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Stabilire una linea di rifornimento via mare](../commands/set-up-oversea-supply-route.md)
- [Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md)
- [Annullare linea di rifornimento](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Only maps with water need one.
- [Up Overseas Supply Line](../commands/set-up-oversea-supply-route.md) lets cogs carry goods home from far away.
