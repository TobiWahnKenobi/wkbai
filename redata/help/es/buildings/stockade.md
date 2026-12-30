---
title: Empalizada
order: 10
translation-of: e7ef95f71f2a
---

# Empalizada

<!-- gen:icon -->
![Empalizada](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 30 madera |
| Tiempo de construcción | 5 s |
| Solidez (estado del edificio) | 100 |
| Coste de reparación | 30 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La empalizada es el primer muro: una valla de madera, barata (30 de madera) y rápida de levantar, pero débil (solidez 100). Tras la [mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md) construyes en su lugar muros de piedra.

## Efecto <!-- #what-it-does -->

- **Crece con la ciudad.** Cada nuevo edificio urbano empuja la empalizada hacia fuera y queda rodeado por ella ([colocar un edificio](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Corta el paso:** los enemigos tienen que abrir brecha o entrar por una puerta.
- **Se convierte en piedra** tras la [mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md).

## Defensa <!-- #defence -->

- **Solidez:** 100.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 30 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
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
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Traza una línea arrastrando con el botón derecho; desvíate de la línea para doblar una esquina ([trazar un muro](../controls/building-placement.md#laying-a-wall)).
- Pon una [puerta](stockade-gatehouse-closed.md) en la línea para que tus propias unidades puedan pasar.
- Arde con facilidad: investiga el muro de piedra antes de que el enemigo tenga flechas incendiarias.
