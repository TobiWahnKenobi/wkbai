---
title: Órdenes
order: 40
translation-of: d125d23f6566
---

# Órdenes <!-- #orders -->

## El clic derecho <!-- #the-right-click -->

Con unidades seleccionadas, haz **clic derecho** donde quieras que actúen. El [cursor](../ui/hud/cursors.md) muestra de antemano qué orden vas a dar: mover sobre el terreno libre, atacar sobre un enemigo, talar sobre un árbol, entregar sobre tu almacén, etcétera. La reciben todas las unidades seleccionadas que pueden cumplirla; las demás siguen con lo suyo.

Cuando hay varias órdenes posibles, **E** elige la siguiente antes de que hagas clic ([Más de una orden](../ui/hud/cursors.md#more-than-one-order)).

Las órdenes que no necesitan objetivo se dan con los [botones de órdenes](../ui/hud/command-panel.md).

## Ahora, después o primero <!-- #now-after-or-first -->

| Mantén | La orden |
|---|---|
| Nada | Sustituye a todo lo que estaban haciendo las unidades |
| **Mayús** | Se añade al final de su cola: una ruta de varios movimientos, o «construye esto y luego aquello» |
| **Ctrl** | Se cumple primero; después vuelven a lo que estaban haciendo |

Las mismas teclas sirven con los botones de órdenes y al colocar edificios.

## Un grupo enviado a un mismo sitio <!-- #a-group-sent-to-one-place -->

Varias unidades enviadas a un punto no se ponen todas encima de él: se reparten a su alrededor en anillos separados por 3 m. Las formaciones, en cambio, conservan su forma (consulta [Formaciones](formations.md)).

## Orientar arrastrando con el botón derecho <!-- #facing-with-a-right-drag -->

![Un arrastre con el botón derecho: la bandera en el destino, la línea blanca que muestra la orientación](shot:controls-right-drag)

Pulsa el botón derecho en el suelo, mantenlo y arrastra hacia donde deban mirar las unidades:

- la bandera de la orden está en el punto desde el momento en que pulsas;
- tras arrastrar 2,5 m, una línea blanca corta que sale de la bandera muestra la orientación;
- suelta: las unidades van allí y se giran en esa dirección. Una formación va girando hacia ella mientras llega.

Si no arrastras, quedan mirando en la dirección en que caminaban.

## Banderas <!-- #flags -->

Una orden de mover al suelo planta una bandera donde van las unidades (una boya en el agua). Se queda hasta que llegan o se detienen. Con Mayús, cada punto de la ruta tiene su bandera; una unidad enviada con una orden nueva y simple olvida sus banderas anteriores.

## Las unidades nuevas de un edificio <!-- #a-buildings-new-units -->

Selecciona un edificio que entrena unidades y haz clic derecho en:

- **el suelo:** sus unidades nuevas van allí. Su bandera de reunión muestra el sitio mientras está seleccionado;
- **un objetivo** (un árbol, una mina, un enemigo): sus unidades nuevas van y se ocupan de él.

La imagen de la orden aparece en la esquina inferior izquierda de la pantalla mientras el edificio está seleccionado.

## Patrullar <!-- #patrol -->

Mantén **R** y haz clic derecho: cada unidad seleccionada va y viene entre el lugar donde está y ese punto, hasta que reciba otra orden. **Mayús + R** + clic derecho añade un punto más a la patrulla. El cursor muestra un símbolo de patrulla (o de punto de ruta) mientras mantienes R.

Las patrullas son para unidades y formaciones, no para edificios. Una partida guardada olvida los puntos de patrulla: al cargarla, las unidades solo terminan el recorrido en curso.

## Seguir y proteger <!-- #follow-and-guard -->

- **Mantén F** y haz clic derecho en una unidad: la selección la sigue.
- **Mantén G** y haz clic derecho en una unidad o un edificio: la selección lo protege.

Son las órdenes de seguir y proteger de los datos del juego, y se dan donde el objetivo las admite.

## Alto <!-- #halt -->

**H** detiene la selección al momento. Una formación detenida vuelve a formar donde está.

## Destruir lo tuyo <!-- #destroying-your-own -->

**Supr** destruye todo lo seleccionado, al momento y sin preguntar. Úsala para quitar unos cimientos mal puestos, o con cuidado.

> wkbai: cada unidad reproduce su propia respuesta a un ataque u otra orden, así que un grupo grande puede sonar como un coro.
