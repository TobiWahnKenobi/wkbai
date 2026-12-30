---
title: Aldea
order: 10
translation-of: 1cc0c5d39027
---

# Aldea

<!-- gen:icon -->
![Aldea](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera |
| Tiempo de construcción | 30 s |
| Solidez (estado del edificio) | 400 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The Village is a small settlement of peasants away from the Manor. It trains peasants and carts, takes in goods gathered nearby and sends them home by cart. Most other buildings need a Village first.

## Efecto <!-- #what-it-does -->

- **Store:** peasants working nearby deliver here instead of walking home. The goods stay in the Village's own store.
- **Cart:** when it is finished, the nearest Manor sends it a [Cart](../units/cart.md) for free. The cart carries up to 500 at a time to your stock ([carrying and delivering](../mechanics/resources.md#carrying-and-delivering)).
- **Trains** peasants and carts.
- **Losses:** destroyed while holding goods, it leaves them on the ground as sacks that anyone's peasants can pick up.
- **Supply line:** [Up Overland Supply Line](../commands/set-up-overland-supply-route.md) sets a cart route.

## Defensa <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** construir: [Castillo imperial](castle-celestial.md), construir: [Castillo pagano](castle-pagan.md), construir: [Castillo renacentista](castle-tech.md), construir: [Torreón imperial](keep-celestial.md), construir: [Torreón pagano](keep-pagan.md), construir: [Torreón renacentista](keep-tech.md), construir: [Casa señorial](manor.md), construir: [Palacio imperial](palace-celestial.md), construir: [Palacio pagano](palace-pagan.md), construir: [Palacio renacentista](palace-tech.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Campesino](../units/peasant.md), [Carreta](../units/cart.md)
- **Construirlo desbloquea:** [Cuartel](barracks-stone.md), [Iglesia](church-stone.md), [Puerto](dock-wood.md), [Casa de los gremios](guildhall-stone.md), [Árbol de mayo](maypole.md), [Tienda](shop-stone.md), [Establo](stables.md), [Granja normal](standard-farm.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md)
- [Borrar línea de suministro](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Build Villages next to good farmland, woods or mines to save walking.
- Carts carry the Village's goods to your stocks: protect the road.
- Don't let a Village fill up far from home: what it holds is lost to the enemy if it falls.
- Unlocks the Farm, Barracks, Stables, Church, Maypole, Guildhall, Shop and Dock.
