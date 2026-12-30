---
title: Taberna
order: 10
translation-of: e369d7f7075f
---

# Taberna

<!-- gen:icon -->
![Taberna](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 200 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The tavern hires mercenaries (gold only, no food upkeep) and spies. It needs a Shop.

## Efecto <!-- #what-it-does -->

- **Hires** mercenaries and spies (see the list below). Mercenaries eat no food.
- **Diplomacy:** while you own a Tavern, the Global Diplomacy window is open to you: everyone's relations with everyone ([diplomacy](../mechanics/diplomacy.md#the-windows)).

## Defensa <!-- #defence -->

- **Strength:** 200.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Tienda](shop-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Mercenario](../units/mercenary.md), [Espía](../units/spy.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar espías](../commands/spy-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
