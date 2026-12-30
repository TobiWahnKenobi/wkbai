---
title: Bottega
order: 10
translation-of: c15ae95f8e9a
---

# Bottega

<!-- gen:icon -->
![Bottega](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 300 |
| Costo di riparazione | 100 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The shop is where trade turns goods into gold. Peasants and merchants go shopping there.

## Effetto <!-- #what-it-does -->

- **One shopkeeper.** One peasant at a time trades there ([Trade at Shop](../commands/shop.md)); others sent there look for a free shop.
- **Materials into gold.** Each round takes 1 materials from your stock and makes 0.28 gold ([gold](../mechanics/resources.md#gold)). A [Merchant](../units/merchant.md) as shopkeeper makes half as much again.
- **Bank.** With a [Bank](bank.md) within 60 m of the shopkeeper's way, the gold is worth 1.5 times as much. Selecting a shop shows your banks.
- It stops when your materials run out.

## Difesa <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruirlo sblocca:** [Taverna](tavern-wood.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Smettere di commerciare alla bottega](../commands/pause-shopping.md)
- [Riprendere di commerciare alla bottega](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Pause trading at Shop](../commands/pause-shopping.md) and [Continue trading at Shop](../commands/continue-shopping.md) start and stop its trade, for when you need the materials.
- Build several shops around one Bank.
- A Shop unlocks the Tavern.
