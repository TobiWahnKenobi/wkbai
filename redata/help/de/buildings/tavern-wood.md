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
| Kosten | 300 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 200 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The tavern hires mercenaries (gold only, no food upkeep) and spies. It needs a Shop.

## Was es bewirkt <!-- #what-it-does -->

- **Hires** mercenaries and spies (see the list below). Mercenaries eat no food.
- **Diplomacy:** while you own a Tavern, the Global Diplomacy window is open to you: everyone's relations with everyone ([diplomacy](../mechanics/diplomacy.md#the-windows)).

## Verteidigung <!-- #defence -->

- **Strength:** 200.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Laden](shop-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Söldner](../units/mercenary.md), [Spion](../units/spy.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Spione finden](../commands/spy-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
