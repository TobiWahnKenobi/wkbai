---
title: Armurerie
order: 10
translation-of: 48c1c23307fa
---

# Armurerie

<!-- gen:icon -->
![Armurerie](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 50 or |
| Durée de construction | 70 s |
| Solidité (état du bâtiment) | 800 |
| Coût de réparation | 300 bois, 50 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The armoury trains sappers and siege engines (mangonels, bombards, explosive carts and, on the Imperial path, war elephants). It needs a Barracks.

## Effet <!-- #what-it-does -->

- **Trains** sappers and siege engines (see the list below).
- **Research:** [Explosive Mine](../upgrades/explosive-mine.md), which lets sappers bury [explosive mines](explosive-mine.md).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).

## Défense <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Caserne](barracks-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Sapeur](../units/sapper.md), [Mangonneau](../units/mangonel.md), [Bombarde](../units/bombard.md), [Éléphant de guerre impérial](../units/war-elephant.md), [Charrette explosive](../units/explosive-cart.md)
- **Recherches ici :** [Mine explosive](../upgrades/explosive-mine.md)
- **Sa construction débloque :** [Caraque](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les sapeurs](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Train sappers here to build battering rams, siege towers and trebuchets in the field.
- Siege engines parked next to it refill their ammunition.
- Research [Explosive Mine](../upgrades/explosive-mine.md) here.
