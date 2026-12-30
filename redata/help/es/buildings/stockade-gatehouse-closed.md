---
title: Puerta de la empalizada
order: 10
translation-of: ae471a0b742f
---

# Puerta de la empalizada

<!-- gen:icon -->
![Puerta de la empalizada](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The stockade gatehouse is the gate in a wooden stockade. Your units pass when it is open; close it to keep the enemy out.

## Efecto <!-- #what-it-does -->

- **A door in the wall.** Open ([Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md)) your troops walk through; closed ([Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md)) it blocks the way like the wall.
- **It doesn't shoot** and holds no garrison. Raise the wall sections next to it into towers to cover it.

## Defensa <!-- #defence -->

- **Strength:** 50. Weaker than the fence around it: it is the first thing attackers go for.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Abrir (puerta de la empalizada)](../commands/open-stockade-gatehouse.md)
- [Cerrar (puerta de la empalizada)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md) and [Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md) switch it.
