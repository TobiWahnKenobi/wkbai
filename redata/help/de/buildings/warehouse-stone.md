---
title: Lagerhaus
order: 10
translation-of: b28e9ca4b5de
---

# Lagerhaus

<!-- gen:icon -->
![Lagerhaus](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 800 |
| Reparaturkosten | 150 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The warehouse stores goods and trains merchants and supply wagons. It needs a Guildhall.

## Was es bewirkt <!-- #what-it-does -->

- **Store:** peasants and carts deliver here, straight into your stock, as at the Manor. A warehouse near distant work saves long walks.
- **Trains** merchants and supply wagons.
- **Losses:** if an enemy destroys it, they take a share of your stock, as with a Manor ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).

## Verteidigung <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Gildenhaus](guildhall-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Händler](../units/merchant.md), [Vorratswagen](../units/supply-wagon.md)
- **Forschung hier:** [Nachschubwesen](../upgrades/logistics.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Supply wagons from here keep an army in the field fed and supplied.
- Research [Logistics](../upgrades/logistics.md) here.
- Merchants coming back from a Trading Post can deliver here.
