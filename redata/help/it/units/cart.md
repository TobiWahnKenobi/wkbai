---
title: Carretto
order: 10
translation-of: 8244ef2a7335
---

# Carretto

<!-- gen:icon -->
![Carretto](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 cibo, 50 legna |
| Punti vita | 400 |
| Armatura | 5 (fronte 5, fianchi 3,5, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 5 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The cart moves goods: up to 500 food, wood and gold in all, from a Village or a Dock to your stocks, or to a building that takes deliveries. It has 400 hit points and armour 5 at the front, but its 15-point blow is no real defence.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Castello imperiale](../buildings/castle-celestial.md), [Castello pagano](../buildings/castle-pagan.md), [Castello rinascimentale](../buildings/castle-tech.md), [Maniero](../buildings/manor.md), [Mastio imperiale](../buildings/keep-celestial.md), [Mastio pagano](../buildings/keep-pagan.md), [Mastio rinascimentale](../buildings/keep-tech.md), [Palazzo imperiale](../buildings/palace-celestial.md), [Palazzo pagano](../buildings/palace-pagan.md), [Palazzo rinascimentale](../buildings/palace-tech.md), [Villaggio](../buildings/village-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Portare le risorse del villaggio nelle scorte](../commands/transport-resources-from-village-to-global-stocks.md)
- [Consegnare risorse (carretto, ritorno al villaggio)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Transport Resources from Village to Global Stocks](../commands/transport-resources-from-village-to-global-stocks.md):** right-click a Village or a Dock. The cart waits until it holds at least 50 goods, loads up, drives them to the Village's supply route or the nearest Palace, Warehouse or Village, and comes back. It keeps doing this until you give it another order.
- **[Deliver Resources (to Deliverable Building)](../commands/deliver-resources-to-deliverable-building.md)** and **[Deliver Resources (Cart to Deliverable Building and Return to Village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** take the load to a building that accepts deliveries.
- **Losing the driver.** When the cart is down to a quarter of its hit points (100), its driver is killed. The cart stops, keeps its load and has only 40 hit points. Any soldier with [Take Cart](../commands/take-cart.md) (archers, gunners, javelineers, barbarians, knights and others) can climb on: the cart becomes his player's, back at full hit points, with the load.
- It can be carried in a [Cog](cog.md); it takes the room of 3 soldiers.

## Forte contro <!-- #strong-against -->

- Nothing: it is a transport.

## Debole contro <!-- #weak-against -->

- **Raiders.** Cavalry, barbarians and javelin riders kill the driver quickly; an arrow does it 10.

## Consigli <!-- #tips -->

- Villages far from the Manor need carts to get their goods home: guard the road between them.
- If an enemy cart loses its driver, send an archer or a rider to take it, load and all.
- Do not leave carts alone near the front.
