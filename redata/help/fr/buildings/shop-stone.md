---
title: Boutique
order: 10
translation-of: c15ae95f8e9a
---

# Boutique

<!-- gen:icon -->
![Boutique](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 300 |
| Coût de réparation | 100 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The shop is where trade turns goods into gold. Peasants and merchants go shopping there.

## Effet <!-- #what-it-does -->

- **One shopkeeper.** One peasant at a time trades there ([Trade at Shop](../commands/shop.md)); others sent there look for a free shop.
- **Materials into gold.** Each round takes 1 materials from your stock and makes 0.28 gold ([gold](../mechanics/resources.md#gold)). A [Merchant](../units/merchant.md) as shopkeeper makes half as much again.
- **Bank.** With a [Bank](bank.md) within 60 m of the shopkeeper's way, the gold is worth 1.5 times as much. Selecting a shop shows your banks.
- It stops when your materials run out.

## Défense <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Sa construction débloque :** [Taverne](tavern-wood.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Suspendre le commerce à la boutique](../commands/pause-shopping.md)
- [Reprendre le commerce à la boutique](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Pause trading at Shop](../commands/pause-shopping.md) and [Continue trading at Shop](../commands/continue-shopping.md) start and stop its trade, for when you need the materials.
- Build several shops around one Bank.
- A Shop unlocks the Tavern.
