---
title: Botones de órdenes
order: 40
translation-of: 08a21e682363
---

# Botones de órdenes <!-- #command-buttons -->

Lo que puedes ordenar a la selección aparece en forma de botones cuadrados. Dónde aparecen depende de lo que esté seleccionado:

| Selección | Botones |
|---|---|
| Unidades o una formación | Sus órdenes, alrededor del [borde del panel de selección](#knuckle-buttons). |
| Una unidad que puede construir (un campesino) | Además, el [menú de construcción](#build-menu), arriba a la izquierda. |
| Un edificio | Sus [columnas de entrenamiento e investigación](#train-and-research), arriba a la izquierda, y sus demás órdenes alrededor del borde. |
| Una formación | Además, el [selector de formación](#formation-buttons) redondo, en la ventana del panel. |

Los botones corresponden siempre al **primer** objeto seleccionado. Si hay varias unidades seleccionadas, la orden de un botón llega a todas las que la tengan.

En una grabación no hay botones de órdenes: una grabación no admite órdenes.

## El aspecto de un botón <!-- #how-a-button-looks -->

- **Normal:** se puede dar la orden.
- **Iluminado:** el ratón está encima; **hundido** mientras mantienes pulsado el botón.
- **En gris:** ahora no se puede dar (falta oro, no es el momento, falta un edificio). La descripción emergente dice por qué.
- **En espera:** la orden es posible, pero todavía no (por ejemplo, un hechizo que se recarga); lo indica la imagen de espera propia del botón.

La descripción emergente es la indicación de los datos del juego para esa orden: el primer motivo por el que no se puede dar; si no hay ninguno, una advertencia; y si tampoco la hay, lo que hace.

## Hacer clic en un botón <!-- #clicking-a-button -->

| Clic | Órdenes normales | Entrenar (en un edificio) | Investigar |
|---|---|---|---|
| **Izquierdo** | Darla ahora; las unidades dejan lo que estaban haciendo | Entrenar una más | Empezarla (o ponerla en cola) |
| **Mayús + izquierdo** | Añadirla después de sus órdenes actuales | Entrenar **diez** más | – |
| **Ctrl + izquierdo** | Cumplirla primero y volver después a las órdenes actuales | – | – |
| **Derecho** | Quitarla: cancelar esa orden | Quitar una de la cola | Cancelarla |
| **Mayús + derecho** | – | Quitar **diez** | – |

Algunos botones no dan una orden de inmediato:

- **Los botones de construcción** empiezan la [colocación del edificio](../../controls/building-placement.md).
- **Formar** reúne a los soldados seleccionados en una nueva [formación](../../controls/formations.md). Hacen falta al menos 8.

Los hechizos y los actos de Dios se ordenan solo con sus botones: el clic derecho nunca los elige, así que el clic derecho de un sacerdote sobre un enemigo no malgasta un hechizo.

## Botones del borde <!-- #knuckle-buttons -->

Las órdenes de la selección están en los seis «nudillos» que rodean el panel de abajo a la izquierda: el primero, a la izquierda; los siguientes, por arriba y bajando por el lado derecho. El séptimo y los demás continúan en una fila a la derecha del sexto.

![Botones de órdenes alrededor del panel de selección, con un lancero seleccionado](shot:hud-knuckle-buttons)

## Menú de construcción <!-- #build-menu -->

![El menú de construcción, pestaña Edificios económicos](shot:hud-build-menu)

Una unidad que puede construir tiene un menú con marco arriba a la izquierda, bajo la barra superior, con tres pestañas en lo alto:

- **Edificios militares:** cuarteles, establos, torres y similares;
- **Edificios de alineamiento:** los edificios de tu fe (edificios urbanos);
- **Edificios económicos:** casas, granjas, almacenamiento y comercio (la pestaña abierta al principio).

Los edificios de la pestaña abierta están en dos columnas. Haz clic en uno para empezar a [colocarlo](../../controls/building-placement.md). La pestaña se queda como la dejaste para el próximo constructor.

## Entrenar e investigar <!-- #train-and-research -->

![Un cuartel entrenando lanceros, con su cola y su barra de progreso](shot:hud-train-queue)

Un edificio seleccionado muestra dos columnas arriba a la izquierda:

- **a la izquierda, las unidades que entrena** (las órdenes «Spawn»);
- **a la derecha, lo que investiga.**

En un botón con algo en cola:

- **el número** de abajo a la izquierda indica cuántas esperan, incluida la que se está haciendo;
- **una barra roja** en la parte superior muestra lo avanzada que va la que está en marcha.

El entrenamiento siempre se añade al final de la cola. Los costes y los tiempos están en [Entrenamiento e investigación](help:mechanic/training).

### La orden de las unidades nuevas <!-- #new-units-order -->

Cuando un edificio tiene una orden para las unidades que produce (un punto de reunión o «ve a talar allí»), la imagen de la orden aparece en la esquina inferior izquierda de la pantalla. Se da haciendo clic derecho en el suelo o en un objetivo con el edificio seleccionado: consulta [Órdenes](../../controls/orders.md#a-buildings-new-units).

## Botones de formación <!-- #formation-buttons -->

![El selector de formación en el panel de selección, con Línea seleccionada](shot:hud-formation-buttons)

Con una formación seleccionada, la ventana del [panel de selección](selection-panel.md) contiene el selector de formación, como en el juego original: un disco dividido en cuatro cuartos, cada uno con su forma dibujada con puntos.

| Cuarto | Forma |
|---|---|
| Arriba a la izquierda | **Columna**: puntos en una línea vertical |
| Arriba a la derecha | **Línea**: puntos en una fila horizontal |
| Abajo a la izquierda | **Cuña**: un triángulo de puntos |
| Abajo a la derecha | **Círculo**: un rombo de puntos |

- El cuarto de la forma actual aparece hundido (más claro).
- Al pasar el ratón por un cuarto, este se ilumina y se indica el nombre de su forma.
- Un cuarto cuya forma no se puede adoptar ahora está en gris; al pasar el ratón por él se explica el motivo (un ejército fantasma no puede cambiar de forma).
- Haz clic en un cuarto para cambiar la forma de la formación; consulta [Formaciones](../../controls/formations.md#the-four-shapes).

Las órdenes de la formación (Licenciar, Carga y las demás) siguen en los [nudillos](#knuckle-buttons) del borde.
