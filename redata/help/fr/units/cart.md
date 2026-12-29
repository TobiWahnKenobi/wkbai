---
title: Charrette
order: 10
translation-of: 8244ef2a7335
---

# Charrette

<!-- gen:icon -->
![Charrette](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 nourriture, 50 bois |
| Points de vie | 400 |
| Armure | 5 (avant 5, côtés 3,5, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Vitesse | 5 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The cart moves goods: up to 500 food, wood and gold in all, from a Village or a Dock to your stocks, or to a building that takes deliveries. It has 400 hit points and armour 5 at the front, but its 15-point blow is no real defence.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Château de la Renaissance](../buildings/castle-tech.md), [Château impérial](../buildings/castle-celestial.md), [Château païen](../buildings/castle-pagan.md), [Donjon de la Renaissance](../buildings/keep-tech.md), [Donjon impérial](../buildings/keep-celestial.md), [Donjon païen](../buildings/keep-pagan.md), [Manoir](../buildings/manor.md), [Palais de la Renaissance](../buildings/palace-tech.md), [Palais impérial](../buildings/palace-celestial.md), [Palais païen](../buildings/palace-pagan.md), [Village](../buildings/village-wood.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Interroger](../commands/interrogate.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Transporter les ressources du village vers les réserves](../commands/transport-resources-from-village-to-global-stocks.md)
- [Livrer les ressources (charrette, retour au village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Transport Resources from Village to Global Stocks](../commands/transport-resources-from-village-to-global-stocks.md):** right-click a Village or a Dock. The cart waits until it holds at least 50 goods, loads up, drives them to the Village's supply route or the nearest Palace, Warehouse or Village, and comes back. It keeps doing this until you give it another order.
- **[Deliver Resources (to Deliverable Building)](../commands/deliver-resources-to-deliverable-building.md)** and **[Deliver Resources (Cart to Deliverable Building and Return to Village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** take the load to a building that accepts deliveries.
- **Losing the driver.** When the cart is down to a quarter of its hit points (100), its driver is killed. The cart stops, keeps its load and has only 40 hit points. Any soldier with [Take Cart](../commands/take-cart.md) (archers, gunners, javelineers, barbarians, knights and others) can climb on: the cart becomes his player's, back at full hit points, with the load.
- It can be carried in a [Cog](cog.md); it takes the room of 3 soldiers.

## Fort contre <!-- #strong-against -->

- Nothing: it is a transport.

## Faible contre <!-- #weak-against -->

- **Raiders.** Cavalry, barbarians and javelin riders kill the driver quickly; an arrow does it 10.

## Conseils <!-- #tips -->

- Villages far from the Manor need carts to get their goods home: guard the road between them.
- If an enemy cart loses its driver, send an archer or a rider to take it, load and all.
- Do not leave carts alone near the front.
