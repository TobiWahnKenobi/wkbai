---
title: Village
order: 10
translation-of: 9fa1cdefa5c0
---

# Village

<!-- gen:icon -->
![Village](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois |
| Durée de construction | 30 s |
| Solidité (état du bâtiment) | 400 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Village is a small settlement of peasants away from the Manor. It trains peasants and carts, takes in goods gathered nearby and sends them home by cart. Most other buildings need a Village first.

## Effet <!-- #what-it-does -->

- **Store:** peasants working nearby deliver here instead of walking home. The goods stay in the Village's own store.
- **Cart:** when it is finished, the nearest Manor sends it a [Cart](../units/cart.md) for free. The cart carries up to 500 at a time to your stock ([carrying and delivering](../mechanics/resources.md#carrying-and-delivering)).
- **Trains** peasants and carts.
- **Losses:** destroyed while holding goods, it leaves them on the ground as sacks that anyone's peasants can pick up.
- **Supply line:** [Up Overland Supply Line](../commands/set-up-overland-supply-route.md) sets a cart route.

## Défense <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** construire : [Château impérial](castle-celestial.md), construire : [Château païen](castle-pagan.md), construire : [Château de la Renaissance](castle-tech.md), construire : [Donjon impérial](keep-celestial.md), construire : [Donjon païen](keep-pagan.md), construire : [Donjon de la Renaissance](keep-tech.md), construire : [Manoir](manor.md), construire : [Palais impérial](palace-celestial.md), construire : [Palais païen](palace-pagan.md), construire : [Palais de la Renaissance](palace-tech.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Paysan](../units/peasant.md), [Charrette](../units/cart.md)
- **Sa construction débloque :** [Caserne](barracks-stone.md), [Église](church-stone.md), [Port](dock-wood.md), [Maison des guildes](guildhall-stone.md), [Arbre de mai](maypole.md), [Boutique](shop-stone.md), [Écurie](stables.md), [Ferme ordinaire](standard-farm.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md)
- [Annuler le ravitaillement](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Build Villages next to good farmland, woods or mines to save walking.
- Carts carry the Village's goods to your stocks: protect the road.
- Don't let a Village fill up far from home: what it holds is lost to the enemy if it falls.
- Unlocks the Farm, Barracks, Stables, Church, Maypole, Guildhall, Shop and Dock.
