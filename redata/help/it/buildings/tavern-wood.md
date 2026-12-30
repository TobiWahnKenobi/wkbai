---
title: Taverna
order: 10
translation-of: e369d7f7075f
---

# Taverna

<!-- gen:icon -->
![Taverna](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 200 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The tavern hires mercenaries (gold only, no food upkeep) and spies. It needs a Shop.

## Effetto <!-- #what-it-does -->

- **Hires** mercenaries and spies (see the list below). Mercenaries eat no food.
- **Diplomacy:** while you own a Tavern, the Global Diplomacy window is open to you: everyone's relations with everyone ([diplomacy](../mechanics/diplomacy.md#the-windows)).

## Difesa <!-- #defence -->

- **Strength:** 200.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Bottega](shop-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Mercenario](../units/mercenary.md), [Spia](../units/spy.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: spie](../commands/spy-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
