---
title: Puerto
order: 10
translation-of: 5dec0b20ba9e
---

# Puerto

<!-- gen:icon -->
![Puerto](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 200 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El puerto construye barcos: cocas para llevar tropas y mercancías, y barcos de guerra (corsarios, brulotes, carracas y galeazas). También puede mantener líneas de suministro por mar o por tierra.

## Efecto <!-- #what-it-does -->

- **Construye barcos** (consulta la lista de abajo; [barcos](../mechanics/naval.md)).
- **Repara barcos:** un barco dañado se arregla en un puerto ([Reparar (en el puerto)](../commands/docking.md)).
- **Líneas de suministro:** las cocas llevan mercancías entre puertos; las carretas, por tierra ([líneas de suministro](../mechanics/naval.md#supply-routes)).
- **Solo sin generales IA:** solo se ofrece cuando no juega ninguna IA ([puertos](../mechanics/naval.md#docks-only-without-ai-generals)).

## Defensa <!-- #defence -->

- **Solidez:** 600.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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
- **Entrena:** [Coca](../units/cog.md), [Brulote](../units/fire-boat.md), [Corsario](../units/arrow-boat.md), [Galeaza](../units/bombard-boat.md), [Carraca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Establecer una línea de suministro por mar](../commands/set-up-oversea-supply-route.md)
- [Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md)
- [Borrar línea de suministro](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Solo hace falta en los mapas con agua.
- Con [Establecer una línea de suministro por mar](../commands/set-up-oversea-supply-route.md), las cocas traen mercancías a casa desde muy lejos.
