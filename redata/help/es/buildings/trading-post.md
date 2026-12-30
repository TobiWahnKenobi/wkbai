---
title: Puesto comercial
order: 10
translation-of: a1f4debab25c
---

# Puesto comercial

<!-- gen:icon -->
![Puesto comercial](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 175 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 175 madera |
| Campo de visión | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El puesto comercial contrata exploradores, bárbaros y saqueadores bárbaros vandavar, y ofrece la investigación [Visión compartida](../upgrades/reconnaissance.md). Ve lejos (campo de visión 30).

## Efecto <!-- #what-it-does -->

- **Comercio:** los [mercaderes](../units/merchant.md) cargan mercancías en un puesto comercial (1 cada 2 segundos, hasta 10) y las llevan a una aldea, un almacén o una residencia. Cada viaje da oro: las mercancías × la distancia ÷ 400, más la distancia ÷ 50, más 50 si el puesto es de un enemigo.
- **Tributos:** mientras tengas uno, puedes enviar comida, materiales u oro a otros jugadores ([tributos](../mechanics/diplomacy.md#tributes)).
- **Vigía:** ve lejos (campo de visión 30, unos 150 m).
- **Contrata** exploradores, bárbaros y saqueadores bárbaros vandavar, y ofrece [Visión compartida](../upgrades/reconnaissance.md).

## Defensa <!-- #defence -->

- **Solidez:** 500.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Explorador](../units/scout.md), [Bárbaro](../units/barbarian.md), [Bárbaro vandavar](../units/vandavar.md)
- **Investigaciones aquí:** [Visión compartida](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar exploradores](../commands/scout-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Una forma barata de tener pronto un explorador.
- Cuanto más lejos esté el puesto de donde entregan los mercaderes, más vale cada viaje: a 400 m, una carga completa vale unos 18 de oro.
- Los bárbaros y los saqueadores bárbaros vandavar necesitan los edificios paganos (árbol de mayo, arboleda sagrada).
