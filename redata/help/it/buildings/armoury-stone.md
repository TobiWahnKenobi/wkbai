---
title: Armeria
order: 10
translation-of: 48c1c23307fa
---

# Armeria

<!-- gen:icon -->
![Armeria](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 50 oro |
| Tempo di costruzione | 70 s |
| Solidità (stato dell'edificio) | 800 |
| Costo di riparazione | 300 legna, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The armoury trains sappers and siege engines (mangonels, bombards, explosive carts and, on the Imperial path, war elephants). It needs a Barracks.

## Effetto <!-- #what-it-does -->

- **Trains** sappers and siege engines (see the list below).
- **Research:** [Explosive Mine](../upgrades/explosive-mine.md), which lets sappers bury [explosive mines](explosive-mine.md).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).

## Difesa <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Caserma](barracks-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Zappatore](../units/sapper.md), [Mangano](../units/mangonel.md), [Bombarda](../units/bombard.md), [Elefante da guerra imperiale](../units/war-elephant.md), [Carretto esplosivo](../units/explosive-cart.md)
- **Ricerche qui:** [Mina esplosiva](../upgrades/explosive-mine.md)
- **Costruirlo sblocca:** [Caracca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: zappatori](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Train sappers here to build battering rams, siege towers and trebuchets in the field.
- Siege engines parked next to it refill their ammunition.
- Research [Explosive Mine](../upgrades/explosive-mine.md) here.
