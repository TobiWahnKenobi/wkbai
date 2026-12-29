---
title: Entrepôt
order: 10
translation-of: b28e9ca4b5de
---

# Entrepôt

<!-- gen:icon -->
![Entrepôt](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 800 |
| Coût de réparation | 150 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The warehouse stores goods and trains merchants and supply wagons. It needs a Guildhall.

## Effet <!-- #what-it-does -->

- **Store:** peasants and carts deliver here, straight into your stock, as at the Manor. A warehouse near distant work saves long walks.
- **Trains** merchants and supply wagons.
- **Losses:** if an enemy destroys it, they take a share of your stock, as with a Manor ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).

## Défense <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Maison des guildes](guildhall-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Marchand](../units/merchant.md), [Chariot de ravitaillement](../units/supply-wagon.md)
- **Recherches ici :** [Logistique](../upgrades/logistics.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Supply wagons from here keep an army in the field fed and supplied.
- Research [Logistics](../upgrades/logistics.md) here.
- Merchants coming back from a Trading Post can deliver here.
