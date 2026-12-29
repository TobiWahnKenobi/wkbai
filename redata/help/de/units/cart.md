---
title: Karren
order: 10
translation-of: 8244ef2a7335
---

# Karren

<!-- gen:icon -->
![Karren](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 50 Nahrung, 50 Holz |
| Trefferpunkte | 400 |
| Rüstung | 5 (vorn 5, Seiten 3,5, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Tempo | 5 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The cart moves goods: up to 500 food, wood and gold in all, from a Village or a Dock to your stocks, or to a building that takes deliveries. It has 400 hit points and armour 5 at the front, but its 15-point blow is no real defence.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Dorf](../buildings/village-wood.md), [Gutshof](../buildings/manor.md), [Heidnische Burg](../buildings/castle-pagan.md), [Heidnischer Bergfried](../buildings/keep-pagan.md), [Heidnischer Palast](../buildings/palace-pagan.md), [Imperiale Burg](../buildings/castle-celestial.md), [Imperialer Bergfried](../buildings/keep-celestial.md), [Imperialer Palast](../buildings/palace-celestial.md), [Renaissance-Bergfried](../buildings/keep-tech.md), [Renaissance-Burg](../buildings/castle-tech.md), [Renaissance-Palast](../buildings/palace-tech.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Rohstoffe vom Dorf in den Vorrat bringen](../commands/transport-resources-from-village-to-global-stocks.md)
- [Rohstoffe abliefern (Karren, zurück zum Dorf)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Transport Resources from Village to Global Stocks](../commands/transport-resources-from-village-to-global-stocks.md):** right-click a Village or a Dock. The cart waits until it holds at least 50 goods, loads up, drives them to the Village's supply route or the nearest Palace, Warehouse or Village, and comes back. It keeps doing this until you give it another order.
- **[Deliver Resources (to Deliverable Building)](../commands/deliver-resources-to-deliverable-building.md)** and **[Deliver Resources (Cart to Deliverable Building and Return to Village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** take the load to a building that accepts deliveries.
- **Losing the driver.** When the cart is down to a quarter of its hit points (100), its driver is killed. The cart stops, keeps its load and has only 40 hit points. Any soldier with [Take Cart](../commands/take-cart.md) (archers, gunners, javelineers, barbarians, knights and others) can climb on: the cart becomes his player's, back at full hit points, with the load.
- It can be carried in a [Cog](cog.md); it takes the room of 3 soldiers.

## Stark gegen <!-- #strong-against -->

- Nothing: it is a transport.

## Schwach gegen <!-- #weak-against -->

- **Raiders.** Cavalry, barbarians and javelin riders kill the driver quickly; an arrow does it 10.

## Tipps <!-- #tips -->

- Villages far from the Manor need carts to get their goods home: guard the road between them.
- If an enemy cart loses its driver, send an archer or a rider to take it, load and all.
- Do not leave carts alone near the front.
