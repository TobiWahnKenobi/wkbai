---
title: Formaciones
order: 50
translation-of: def62aa13419
---

# Formaciones <!-- #formations -->

![Doce lanceros en línea que giran hacia la orientación marcada al arrastrar](shot:controls-formation-line)

Una formación es un bloque de soldados que se mueve y gira como uno solo. Consulta [Formaciones](help:mechanic/formations) para saber para qué sirven.

## Crear una formación <!-- #making-a-formation -->

1. Selecciona **8 o más** soldados.
2. Haz clic en su botón **Formar**.

Ocupan sus puestos, mirando hacia donde miraba la mayoría. Con menos de 8 no pasa nada.

## Las cuatro formas <!-- #the-four-shapes -->

Con una formación seleccionada, los [botones de formación](../ui/hud/command-panel.md#formation-buttons) de la ventana del panel de selección cambian su forma: Columna arriba a la izquierda, Línea arriba a la derecha, Cuña abajo a la izquierda, Círculo abajo a la derecha.

| Forma | Disposición |
|---|---|
| **Línea** | Ancha y poco profunda: al menos dos filas, con una docena de hombres más o menos en cada una. |
| **Columna** | Estrecha y profunda, para marchar. |
| **Cuña** | Uno delante, luego dos, tres, ...: una punta en cabeza. |
| **Círculo** | Anillos alrededor de un centro hueco, todos mirando hacia fuera. |

## Seleccionar una formación <!-- #selecting-a-formation -->

- Al apuntar a un miembro se ilumina toda la formación; al hacer clic se selecciona la formación. Un clic en un soldado suelto cerca de una formación selecciona a los de su tipo que lo rodean, pero nunca a los miembros de una formación.
- **Un clic derecho dentro de tu propia formación seleccionada** es una orden de mover a ese punto, no una orden sobre su miembro. Un enemigo bajo el cursor se ataca igualmente.
- Un recuadro sobre sus miembros selecciona la formación, no a ellos.
- **Espacio** va a su centro.
- Sobre el panel, una línea indica sus bajas causadas y sus héroes.

## Movimiento <!-- #moving -->

- **Clic derecho** en el suelo: el centro de la primera fila acaba en ese punto.
- **Arrastre con el botón derecho**: además acaba mirando hacia donde has arrastrado, y va girando mientras llega ([Orientar arrastrando con el botón derecho](orders.md#facing-with-a-right-drag)).
- Un **círculo** no puede moverse: para marchar con él, cambia antes su forma.
- Una formación marcha a tres cuartos del paso de su miembro más lento. Las filas de atrás siguen el camino de la primera, así que dobla las esquinas como un bloque.
- Si parte en una dirección muy distinta, primero forma mirando hacia allí y luego marcha.

## Combate <!-- #fighting -->

El miembro que entra en combate deja su puesto; los demás cierran el hueco. Una simple orden de mover se interrumpe cuando empieza la lucha. Cuando ya no queda ningún miembro luchando fuera, todos vuelven a sus puestos.

## Disolverla <!-- #breaking-up -->

- **Alto (H)** en una formación: vuelve a formar donde está.
- Una formación que se queda con **menos de 8** miembros se disuelve.
- Su botón **Licenciar** la disuelve al momento.
- **Formar** con una formación y unidades sueltas seleccionadas: los miembros de la formación pasan a la nueva.
- **Entrenamiento:** una formación o sus miembros no pueden ir a entrenarse con un [muñeco de entrenamiento](../buildings/training-dummy.md). Un soldado que se está entrenando lo deja al unirse a una formación.

> wkbai: los puestos de las formaciones son los del original; la marcha por un solo camino común y los giros son una imitación fiel, hecha por wkbai, del comportamiento del original.
