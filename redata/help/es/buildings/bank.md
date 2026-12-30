---
title: Banco
order: 10
translation-of: 485136cd4ac9
---

# Banco

<!-- gen:icon -->
![Banco](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera |
| Tiempo de construcción | 60 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 600 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El banco es un edificio económico tardío del bando renacentista. Cuesta 600 de madera, necesita un observatorio y deja de ofrecerse en cuanto tomas una senda pura (estatua del Arcángel u Hombre de mimbre).

## Efecto <!-- #what-it-does -->

- **Más oro de las tiendas.** Un tendero que pasa a menos de 60 m del banco recibe 1,5 veces el oro de su venta ([oro](../mechanics/resources.md#gold)). Al seleccionar el banco se ven los 60 m.
- Por sí solo no hace nada: necesita tiendas alrededor.

## Defensa <!-- #defence -->

- **Solidez:** 300.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 7,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](observatory.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](michael-statue.md) o [El Hombre de mimbre](wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Es débil (solidez 300): constrúyelo dentro de tus murallas.
- Ponlo en el centro de un círculo de tiendas.
