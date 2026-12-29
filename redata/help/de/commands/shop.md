---
title: Im Laden handeln
order: 10
translation-of: 7fc8b2089f16
---

# Im Laden handeln

<!-- gen:icon -->
![Im Laden handeln](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Kosten | 2 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Sets a [peasant](../units/peasant.md) or [Merchant](../units/merchant.md) to keep a [Shop](../buildings/shop-stone.md), turning your materials into gold. Right-click one of your shops that has no keeper; the cursor shows the shop cursor.

## So funktioniert es <!-- #how-it-works -->

- **Target:** a Shop of yours without a keeper. One keeper per shop: if it is taken, he goes to your nearest shop that has none, and gives up if there isn't one.
- **Trade:** every 2.75 seconds the keeper takes 1 materials from your stock and makes 0.28 gold (a Merchant 0.42 gold).
- **Load:** a peasant is full at 10 gold, about 36 rounds (100 seconds); a Merchant carries 20. He then takes the gold to your nearest Manor-type building or [Warehouse](../buildings/warehouse-stone.md), or a [Village](../buildings/village-wood.md) of yours on the way, and comes back.
- **Bank:** if a [Bank](../buildings/bank.md) of yours or an ally's stands within 60 m (or nearer than the nearest Village), he stops there first and his gold counts 1.5 times.
- **No materials:** when your materials run out, the keeper waits at the shop and checks every 5 seconds.
- **Paused:** while the shop is [paused](pause-shopping.md), the keeper waits and uses nothing.
- **Limits:** a unit under [Possess](possess.md) can't take the order.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md), [Händler](../units/merchant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- When a Shop is finished, one of its builders becomes its keeper by himself.
- A Merchant earns half as much again as a peasant for the same materials; a Bank next to the shop multiplies that again.
