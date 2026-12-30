---
title: Muro fortificado
order: 10
translation-of: 0daa2534f086
---

# Muro fortificado

<!-- gen:facts -->
```facts
blueprint: Unaligned Wall
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 30 madera |
| Tiempo de construcción | 10 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 25 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The stone wall (unaligned wall) replaces the stockade after [Stockade to Fortified Wall](../upgrades/stockade-to-unaligned-wall.md): strength 500 per section, and existing stockades turn to stone. Sections can be raised into towers.

## Efecto <!-- #what-it-does -->

- **Blocks the way:** enemies must break through or come in by a gate.
- **Towers:** select a section and use [Upgrade to Fortified Tower](../upgrades/upgrade-to-unaligned-tower.md) to raise it into a tower for five archers.
- **Next:** [Fortified Wall to Battlements](../upgrades/unaligned-wall-to-technological-wall.md) rebuilds it stronger.

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md) o [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Convertir el muro en torre fortificada](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Use [Upgrade to Fortified Tower](../upgrades/upgrade-to-unaligned-tower.md) on wall sections at corners and gates.
