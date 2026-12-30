---
title: Árbol de mayo
order: 10
translation-of: 1adf2ed8a6d9
---

# Árbol de mayo

<!-- gen:icon -->
![Árbol de mayo](game:interface/icons/buildings/Pagan_Maypole.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Maypole
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 150 madera |
| Tiempo de construcción | 30 s |
| Solidez (estado del edificio) | 200 |
| Coste de reparación | 150 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El árbol de mayo es el primer edificio pagano. Da acceso a los bárbaros y a la arboleda sagrada. Al construirlo entras en la senda pagana: los edificios y las unidades imperiales dejan de ofrecerse.

## Efecto <!-- #what-it-does -->

- **Baile.** Cada siete entregas, el campesino descansa; en el camino de vuelta visita un árbol de mayo tuyo o de un aliado que esté a menos de 50 m, baila y desde entonces cultiva a 1,5 veces el ritmo normal ([iglesia y árbol de mayo](../mechanics/peasants-and-work.md#church-and-maypole)). Al seleccionar el árbol de mayo se ven los 50 m.
- **Da acceso** a los bárbaros y a la arboleda sagrada.

## Defensa <!-- #defence -->

- **Solidez:** 200.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construirlo desbloquea:** [Bárbaro](../units/barbarian.md), [Arboleda sagrada](temple.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Piénsalo antes de construirlo: cierra la senda imperial para el resto de la partida.
- Ponlo entre tus granjas: el baile ayuda sobre todo a quienes trabajan en ellas.
