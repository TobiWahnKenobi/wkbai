---
title: Almacén
order: 10
translation-of: b28e9ca4b5de
---

# Almacén

<!-- gen:icon -->
![Almacén](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 800 |
| Coste de reparación | 150 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The warehouse stores goods and trains merchants and supply wagons. It needs a Guildhall.

## Efecto <!-- #what-it-does -->

- **Store:** peasants and carts deliver here, straight into your stock, as at the Manor. A warehouse near distant work saves long walks.
- **Trains** merchants and supply wagons.
- **Losses:** if an enemy destroys it, they take a share of your stock, as with a Manor ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).

## Defensa <!-- #defence -->

- **Strength:** 800.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Casa de los gremios](guildhall-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Mercader](../units/merchant.md), [Carro de suministros](../units/supply-wagon.md)
- **Investigaciones aquí:** [Logística](../upgrades/logistics.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Supply wagons from here keep an army in the field fed and supplied.
- Research [Logistics](../upgrades/logistics.md) here.
- Merchants coming back from a Trading Post can deliver here.
