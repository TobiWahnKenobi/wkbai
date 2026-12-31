---
title: Tienda
order: 10
translation-of: a5531b0b04ec
---

# Tienda

<!-- gen:icon -->
![Tienda](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 100 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La tienda es donde el comercio convierte las mercancías en oro. Allí van a comerciar los campesinos y los mercaderes.

## Efecto <!-- #what-it-does -->

- **Un solo tendero.** Los campesinos comercian en ella de uno en uno ([Comerciar en la tienda](../commands/shop.md)); los demás que envíes buscan una tienda libre.
- **Materiales por oro.** Cada ronda gasta 1 unidad de materiales de tus reservas y da 0,28 de oro ([oro](../mechanics/resources.md#gold)). Si el tendero es un [mercader](../units/merchant.md), gana la mitad más.
- **Banco.** Con un [banco](bank.md) a menos de 60 m del camino del tendero, el oro vale 1,5 veces lo normal. Al seleccionar una tienda se ven tus bancos.
- Se detiene cuando se te acaban los materiales.

## Defensa <!-- #defence -->

- **Solidez:** 300.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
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
- **Construirlo desbloquea:** [Taberna](tavern-wood.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Dejar de comerciar en la tienda](../commands/pause-shopping.md)
- [Seguir comerciando en la tienda](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Dejar de comerciar en la tienda](../commands/pause-shopping.md) y [Seguir comerciando en la tienda](../commands/continue-shopping.md) detienen y reanudan el comercio, para cuando necesites los materiales.
- Construye varias tiendas alrededor de un solo banco.
- Una tienda da acceso a la taberna.
