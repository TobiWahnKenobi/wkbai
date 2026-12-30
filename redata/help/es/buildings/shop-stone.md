---
title: Tienda
order: 10
translation-of: c15ae95f8e9a
---

# Tienda

<!-- gen:icon -->
![Tienda](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 100 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The shop is where trade turns goods into gold. Peasants and merchants go shopping there.

## Efecto <!-- #what-it-does -->

- **One shopkeeper.** One peasant at a time trades there ([Trade at Shop](../commands/shop.md)); others sent there look for a free shop.
- **Materials into gold.** Each round takes 1 materials from your stock and makes 0.28 gold ([gold](../mechanics/resources.md#gold)). A [Merchant](../units/merchant.md) as shopkeeper makes half as much again.
- **Bank.** With a [Bank](bank.md) within 60 m of the shopkeeper's way, the gold is worth 1.5 times as much. Selecting a shop shows your banks.
- It stops when your materials run out.

## Defensa <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construirlo desbloquea:** [Taberna](tavern-wood.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Suspender el comercio en la tienda](../commands/pause-shopping.md)
- [Reanudar el comercio en la tienda](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Pause trading at Shop](../commands/pause-shopping.md) and [Continue trading at Shop](../commands/continue-shopping.md) start and stop its trade, for when you need the materials.
- Build several shops around one Bank.
- A Shop unlocks the Tavern.
