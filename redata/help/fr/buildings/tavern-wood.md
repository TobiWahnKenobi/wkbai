---
title: Taverne
order: 10
translation-of: e369d7f7075f
---

# Taverne

<!-- gen:icon -->
![Taverne](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 200 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The tavern hires mercenaries (gold only, no food upkeep) and spies. It needs a Shop.

## Effet <!-- #what-it-does -->

- **Hires** mercenaries and spies (see the list below). Mercenaries eat no food.
- **Diplomacy:** while you own a Tavern, the Global Diplomacy window is open to you: everyone's relations with everyone ([diplomacy](../mechanics/diplomacy.md#the-windows)).

## Défense <!-- #defence -->

- **Strength:** 200.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Boutique](shop-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Mercenaire](../units/mercenary.md), [Espion](../units/spy.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les espions](../commands/spy-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
