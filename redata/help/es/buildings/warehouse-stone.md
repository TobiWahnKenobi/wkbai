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

El almacén guarda mercancías y entrena mercaderes y carros de suministros. Necesita una casa de los gremios.

## Efecto <!-- #what-it-does -->

- **Almacén:** los campesinos y las carretas entregan aquí, directamente en tus reservas, como en la casa señorial. Un almacén cerca de un trabajo lejano ahorra largas caminatas.
- **Entrena** mercaderes y carros de suministros.
- **Pérdidas:** si un enemigo lo destruye, se lleva una parte de tus reservas, como con una casa señorial ([sacos y pérdidas](../mechanics/resources.md#sacks-and-losses)).

## Defensa <!-- #defence -->

- **Solidez:** 800.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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

- Los carros de suministros que salen de aquí mantienen alimentado y abastecido a un ejército en campaña.
- Investiga aquí la [logística](../upgrades/logistics.md).
- Los mercaderes que vuelven de un puesto comercial pueden entregar aquí.
