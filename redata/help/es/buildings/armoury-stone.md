---
title: Armería
order: 10
translation-of: 48c1c23307fa
---

# Armería

<!-- gen:icon -->
![Armería](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 70 s |
| Solidez (estado del edificio) | 800 |
| Coste de reparación | 300 madera, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The armoury trains sappers and siege engines (mangonels, bombards, explosive carts and, on the Imperial path, war elephants). It needs a Barracks.

## Efecto <!-- #what-it-does -->

- **Trains** sappers and siege engines (see the list below).
- **Research:** [Explosive Mine](../upgrades/explosive-mine.md), which lets sappers bury [explosive mines](explosive-mine.md).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).

## Defensa <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Cuartel](barracks-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Zapador](../units/sapper.md), [Mangonel](../units/mangonel.md), [Bombarda](../units/bombard.md), [Elefante de guerra imperial](../units/war-elephant.md), [Carreta explosiva](../units/explosive-cart.md)
- **Investigaciones aquí:** [Mina explosiva](../upgrades/explosive-mine.md)
- **Construirlo desbloquea:** [Carraca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar zapadores](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Train sappers here to build battering rams, siege towers and trebuchets in the field.
- Siege engines parked next to it refill their ammunition.
- Research [Explosive Mine](../upgrades/explosive-mine.md) here.
