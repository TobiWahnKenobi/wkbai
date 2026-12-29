---
title: Dorf
order: 10
translation-of: 9fa1cdefa5c0
---

# Dorf

<!-- gen:icon -->
![Dorf](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz |
| Bauzeit | 30 s |
| Festigkeit (Zustand des Gebäudes) | 400 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Village is a small settlement of peasants away from the Manor. It trains peasants and carts, takes in goods gathered nearby and sends them home by cart. Most other buildings need a Village first.

## Was es bewirkt <!-- #what-it-does -->

- **Store:** peasants working nearby deliver here instead of walking home. The goods stay in the Village's own store.
- **Cart:** when it is finished, the nearest Manor sends it a [Cart](../units/cart.md) for free. The cart carries up to 500 at a time to your stock ([carrying and delivering](../mechanics/resources.md#carrying-and-delivering)).
- **Trains** peasants and carts.
- **Losses:** destroyed while holding goods, it leaves them on the ground as sacks that anyone's peasants can pick up.
- **Supply line:** [Up Overland Supply Line](../commands/set-up-overland-supply-route.md) sets a cart route.

## Verteidigung <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
- **Entsteht aus:** Bau: [Imperiale Burg](castle-celestial.md), Bau: [Heidnische Burg](castle-pagan.md), Bau: [Renaissance-Burg](castle-tech.md), Bau: [Imperialer Bergfried](keep-celestial.md), Bau: [Heidnischer Bergfried](keep-pagan.md), Bau: [Renaissance-Bergfried](keep-tech.md), Bau: [Gutshof](manor.md), Bau: [Imperialer Palast](palace-celestial.md), Bau: [Heidnischer Palast](palace-pagan.md), Bau: [Renaissance-Palast](palace-tech.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
- **Der Bau schaltet frei:** [Kaserne](barracks-stone.md), [Kirche](church-stone.md), [Hafen](dock-wood.md), [Gildenhaus](guildhall-stone.md), [Maibaum](maypole.md), [Laden](shop-stone.md), [Ställe](stables.md), [Normaler Bauernhof](standard-farm.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md)
- [Nachschublinie aufheben](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Build Villages next to good farmland, woods or mines to save walking.
- Carts carry the Village's goods to your stocks: protect the road.
- Don't let a Village fill up far from home: what it holds is lost to the enemy if it falls.
- Unlocks the Farm, Barracks, Stables, Church, Maypole, Guildhall, Shop and Dock.
