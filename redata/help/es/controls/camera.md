---
title: Cámara
order: 20
translation-of: 4ba5dce521a4
---

# Cámara <!-- #camera -->

## Desplazamiento <!-- #scrolling -->

- **Flechas** o **W A S D:** mueven la cámara hacia delante, hacia atrás, a la izquierda y a la derecha, a ras del suelo y en la dirección en que mira.
- **Mayús** pulsada: el triple de rápido (opción [Más rápido al mantener Mayús](help:option/shiftScrollFactor)).
- **El borde de la ventana:** con [Mover la cámara en el borde de la ventana](help:option/edgeScroll) activado, el ratón en el borde también la desplaza.
- **Velocidad de movimiento** ([opción](help:option/scrollSpeed)) fija la velocidad de ambas cosas.

## Giro <!-- #turning -->

Mantén pulsado el **botón central del ratón** (o **Teclado num. 0**) y mueve el ratón:

- a izquierda y derecha, la cámara gira;
- arriba y abajo, se inclina, desde mirar en vertical hacia abajo hasta en vertical hacia arriba (no con la cámara fija).

Su velocidad es **Velocidad de giro de la cámara** ([opción](help:option/cameraRotationSpeed)).

## Altura y zoom <!-- #height-and-zoom -->

- **Rueda del ratón:** sube y baja, 2 metros por paso.
- **Mayús** pulsada al girar la rueda: cada paso, el triple de largo (el mismo [Más rápido al mantener Mayús](help:option/shiftScrollFactor) que para el desplazamiento).
- **Velocidad del zoom (rueda del ratón)** ([opción](help:option/wheelSpeed)) fija cuánto avanza cada paso, con o sin Mayús.
- **Botón lateral pulsado** y el ratón hacia arriba o hacia abajo: sube y baja de forma continua.

## La cámara fija <!-- #the-fixed-camera -->

Con **Cámara fija** activada ([opción](help:option/fixedCamera), de entrada desactivada), la cámara se comporta como la vista predeterminada del original:

- la rueda hace **zoom** (a pasos mayores con Mayús, y con su propia opción de velocidad) entre cerca (12 m sobre el suelo, mirando 35° hacia abajo) y lejos (110 m, 62° hacia abajo);
- mantiene su altura sobre colinas y valles al desplazarse, con transiciones suaves;
- el botón central solo la gira, nunca la inclina.

Sin ella, la cámara es libre: cualquier altura, cualquier ángulo.

## Saltos <!-- #jumping -->

| Tecla o clic | La cámara va a |
|---|---|
| **Espacio** | La selección. Púlsala otra vez para la siguiente unidad seleccionada (una formación es una sola parada, en su centro). |
| **Clic en el minimapa** | Ese punto (deslizándose, o al momento con [Ajuste automático de la cámara](help:option/cameraSnapping)) |
| Una **tecla de grupo dos veces** (1 ... 0 en menos de 0,4 s) | El centro de ese grupo |
| Una [tecla de selección](selection.md#selection-keys) (V, I, B, ...) | La unidad o el edificio que ha elegido |
| **Inicio** | El lugar del último aviso; otra vez, el anterior (hasta cuatro) |
| Una entrada de la **cronología** (F7), del **registro de la grabación** o de la barra de la grabación | El lugar de ese suceso |

En cada salto, la cámara conserva la altura y el ángulo y se mueve de modo que el lugar quede en el centro de la vista.

## Límites <!-- #limits -->

- La cámara no sale de la zona de juego del mapa.
- Nunca baja a menos de **3 m** sobre el suelo que tiene debajo ([Altura mínima sobre el suelo](help:option/minHeight)) ni sube a más de **1000 m** ([Altura máxima de la cámara](help:option/maxHeight)).
- Hasta dónde ves se ajusta en las opciones de gráficos (distancia de visión).
