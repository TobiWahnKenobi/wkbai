---
title: Villaggio
order: 10
translation-of: 1cc0c5d39027
---

# Villaggio

<!-- gen:icon -->
![Villaggio](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna |
| Tempo di costruzione | 30 s |
| Solidità (stato dell'edificio) | 400 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The Village is a small settlement of peasants away from the Manor. It trains peasants and carts, takes in goods gathered nearby and sends them home by cart. Most other buildings need a Village first.

## Effetto <!-- #what-it-does -->

- **Store:** peasants working nearby deliver here instead of walking home. The goods stay in the Village's own store.
- **Cart:** when it is finished, the nearest Manor sends it a [Cart](../units/cart.md) for free. The cart carries up to 500 at a time to your stock ([carrying and delivering](../mechanics/resources.md#carrying-and-delivering)).
- **Trains** peasants and carts.
- **Losses:** destroyed while holding goods, it leaves them on the ground as sacks that anyone's peasants can pick up.
- **Supply line:** [Up Overland Supply Line](../commands/set-up-overland-supply-route.md) sets a cart route.

## Difesa <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** costruire: [Castello imperiale](castle-celestial.md), costruire: [Castello pagano](castle-pagan.md), costruire: [Castello rinascimentale](castle-tech.md), costruire: [Mastio imperiale](keep-celestial.md), costruire: [Mastio pagano](keep-pagan.md), costruire: [Mastio rinascimentale](keep-tech.md), costruire: [Maniero](manor.md), costruire: [Palazzo imperiale](palace-celestial.md), costruire: [Palazzo pagano](palace-pagan.md), costruire: [Palazzo rinascimentale](palace-tech.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Contadino](../units/peasant.md), [Carretto](../units/cart.md)
- **Costruirlo sblocca:** [Caserma](barracks-stone.md), [Chiesa](church-stone.md), [Porto](dock-wood.md), [Sede delle gilde](guildhall-stone.md), [Albero di maggio](maypole.md), [Bottega](shop-stone.md), [Scuderia](stables.md), [Fattoria normale](standard-farm.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md)
- [Annullare linea di rifornimento](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Build Villages next to good farmland, woods or mines to save walking.
- Carts carry the Village's goods to your stocks: protect the road.
- Don't let a Village fill up far from home: what it holds is lost to the enemy if it falls.
- Unlocks the Farm, Barracks, Stables, Church, Maypole, Guildhall, Shop and Dock.
