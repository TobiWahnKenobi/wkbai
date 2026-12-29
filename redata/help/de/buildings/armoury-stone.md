---
title: Waffenkammer
order: 10
translation-of: 48c1c23307fa
---

# Waffenkammer

<!-- gen:icon -->
![Waffenkammer](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 50 Gold |
| Bauzeit | 70 s |
| Festigkeit (Zustand des Gebäudes) | 800 |
| Reparaturkosten | 300 Holz, 50 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The armoury trains sappers and siege engines (mangonels, bombards, explosive carts and, on the Imperial path, war elephants). It needs a Barracks.

## Was es bewirkt <!-- #what-it-does -->

- **Trains** sappers and siege engines (see the list below).
- **Research:** [Explosive Mine](../upgrades/explosive-mine.md), which lets sappers bury [explosive mines](explosive-mine.md).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).

## Verteidigung <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kaserne](barracks-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Sappeur](../units/sapper.md), [Mangonel](../units/mangonel.md), [Bombarde](../units/bombard.md), [Imperialer Kriegselefant](../units/war-elephant.md), [Sprengkarren](../units/explosive-cart.md)
- **Forschung hier:** [Sprengmine](../upgrades/explosive-mine.md)
- **Der Bau schaltet frei:** [Karacke](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Sappeure finden](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Train sappers here to build battering rams, siege towers and trebuchets in the field.
- Siege engines parked next to it refill their ammunition.
- Research [Explosive Mine](../upgrades/explosive-mine.md) here.
