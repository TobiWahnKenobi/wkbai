---
title: Hafen
order: 10
translation-of: 854aa0e022ec
---

# Hafen

<!-- gen:icon -->
![Hafen](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 200 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The dock builds ships: cogs to carry troops and goods, and warships (arrow boats, fire boats, mangonel boats, bombard boats). It can also run supply routes over sea or land.

## Was es bewirkt <!-- #what-it-does -->

- **Builds ships** (see the list below; [ships](../mechanics/naval.md)).
- **Repairs ships:** a damaged boat is mended at a dock ([Repair (Docking)](../commands/docking.md)).
- **Supply lines:** cogs carry goods between docks, carts overland ([supply routes](../mechanics/naval.md#supply-routes)).
- **Only without AI Generals:** it is offered only when no AI plays ([docks](../mechanics/naval.md#docks-only-without-ai-generals)).

## Verteidigung <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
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
- **Bildet aus:** [Kogge](../units/cog.md), [Brander](../units/fire-boat.md), [Korsar](../units/arrow-boat.md), [Galeasse](../units/bombard-boat.md), [Karacke](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Nachschublinie übers Meer einrichten](../commands/set-up-oversea-supply-route.md)
- [Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md)
- [Nachschublinie aufheben](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Only maps with water need one.
- [Up Overseas Supply Line](../commands/set-up-oversea-supply-route.md) lets cogs carry goods home from far away.
