---
title: Magazzino
order: 10
translation-of: b28e9ca4b5de
---

# Magazzino

<!-- gen:icon -->
![Magazzino](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 800 |
| Costo di riparazione | 150 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The warehouse stores goods and trains merchants and supply wagons. It needs a Guildhall.

## Effetto <!-- #what-it-does -->

- **Store:** peasants and carts deliver here, straight into your stock, as at the Manor. A warehouse near distant work saves long walks.
- **Trains** merchants and supply wagons.
- **Losses:** if an enemy destroys it, they take a share of your stock, as with a Manor ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).

## Difesa <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Sede delle gilde](guildhall-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Mercante](../units/merchant.md), [Carro di rifornimenti](../units/supply-wagon.md)
- **Ricerche qui:** [Logistica](../upgrades/logistics.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Supply wagons from here keep an army in the field fed and supplied.
- Research [Logistics](../upgrades/logistics.md) here.
- Merchants coming back from a Trading Post can deliver here.
