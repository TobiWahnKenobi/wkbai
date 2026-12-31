---
title: Muñeco de entrenamiento
order: 10
translation-of: d9a2412df57e
---

# Muñeco de entrenamiento

<!-- gen:icon -->
![Muñeco de entrenamiento](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 50 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 50 |
| Coste de reparación | 50 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El muñeco de entrenamiento permite a los soldados practicar sin combatir: las unidades que envías a [entrenarse](../commands/train.md) con él lo golpean y ganan poco a poco [experiencia](../mechanics/experience.md). Necesita un cuartel y solo cuesta 50 de madera.

## Efecto <!-- #what-it-does -->

- **De cuatro en cuatro.** Un muñeco tiene cuatro plazas, dos delante y dos detrás. Una quinta unidad enviada allí sigue hasta el muñeco más cercano con una plaza libre a menos de 350 m, tuyo o de un aliado; si no hay ninguna, espera cerca del que elegiste.
- **Cuánto.** Cada golpe suma 0,0025 de experiencia. El entrenamiento se detiene en la **mitad** del máximo de la unidad: 0,375 para las tropas sencillas del principio (150 golpes), 0,5 para la mayoría de las demás (200 golpes). Entonces la unidad para por sí sola y avisa de que ha terminado de entrenarse.
- **Quiénes.** La mayoría de los soldados, a pie y a caballo: arqueros, lanceros, hombres de armas, caballeros, jinetes, mosqueteros, exploradores, mercenarios y las tropas paganas. Los campesinos, la milicia, los religiosos y las máquinas de asedio no pueden entrenarse.
- **El botón Entrenarse** aparece en tus soldados en cuanto tienes un muñeco. Una formación enviada a entrenarse se deshace y sus miembros se entrenan uno a uno.
- **Nada más salir.** Pon el punto de reunión de un edificio en un muñeco: los nuevos reclutas empiezan a entrenarse en cuanto salen.
- **De qué sirve.** La experiencia refuerza en su proporción cada golpe cuerpo a cuerpo (con 0,5, la mitad más) y hace que los disparos caigan más cerca del blanco ([experiencia](../mechanics/experience.md#what-it-does)).

## Defensa <!-- #defence -->

- **Solidez:** 50.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md), [Zapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Cuartel](barracks-stone.md)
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

- Construye dos o tres junto al cuartel y pon en uno de ellos el punto de reunión del cuartel.
- Entrena también a la caballería: los caballeros y demás jinetes ganan tanto como los soldados de a pie.
- El muñeco solo lleva a una unidad hasta la mitad; el resto de la experiencia tiene que venir del combate.
- El muñeco de un aliado también sirve para tus tropas.
