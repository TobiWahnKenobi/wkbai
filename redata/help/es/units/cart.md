---
title: Carreta
order: 10
translation-of: 8244ef2a7335
---

# Carreta

<!-- gen:icon -->
![Carreta](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 50 comida, 50 madera |
| Puntos de vida | 400 |
| Armadura | 5 (frente 5, costados 3,5, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 5 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The cart moves goods: up to 500 food, wood and gold in all, from a Village or a Dock to your stocks, or to a building that takes deliveries. It has 400 hit points and armour 5 at the front, but its 15-point blow is no real defence.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Aldea](../buildings/village-wood.md), [Casa señorial](../buildings/manor.md), [Castillo imperial](../buildings/castle-celestial.md), [Castillo pagano](../buildings/castle-pagan.md), [Castillo renacentista](../buildings/castle-tech.md), [Palacio imperial](../buildings/palace-celestial.md), [Palacio pagano](../buildings/palace-pagan.md), [Palacio renacentista](../buildings/palace-tech.md), [Torreón imperial](../buildings/keep-celestial.md), [Torreón pagano](../buildings/keep-pagan.md), [Torreón renacentista](../buildings/keep-tech.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Llevar los recursos de la aldea a las reservas](../commands/transport-resources-from-village-to-global-stocks.md)
- [Entregar recursos (carreta, vuelta a la aldea)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Transport Resources from Village to Global Stocks](../commands/transport-resources-from-village-to-global-stocks.md):** right-click a Village or a Dock. The cart waits until it holds at least 50 goods, loads up, drives them to the Village's supply route or the nearest Palace, Warehouse or Village, and comes back. It keeps doing this until you give it another order.
- **[Deliver Resources (to Deliverable Building)](../commands/deliver-resources-to-deliverable-building.md)** and **[Deliver Resources (Cart to Deliverable Building and Return to Village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** take the load to a building that accepts deliveries.
- **Losing the driver.** When the cart is down to a quarter of its hit points (100), its driver is killed. The cart stops, keeps its load and has only 40 hit points. Any soldier with [Take Cart](../commands/take-cart.md) (archers, gunners, javelineers, barbarians, knights and others) can climb on: the cart becomes his player's, back at full hit points, with the load.
- It can be carried in a [Cog](cog.md); it takes the room of 3 soldiers.

## Fuerte contra <!-- #strong-against -->

- Nothing: it is a transport.

## Débil contra <!-- #weak-against -->

- **Raiders.** Cavalry, barbarians and javelin riders kill the driver quickly; an arrow does it 10.

## Consejos <!-- #tips -->

- Villages far from the Manor need carts to get their goods home: guard the road between them.
- If an enemy cart loses its driver, send an archer or a rider to take it, load and all.
- Do not leave carts alone near the front.
