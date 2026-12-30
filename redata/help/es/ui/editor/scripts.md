---
title: Scripts
order: 70
translation-of: 1b8c1e8feba3
---

# Scripts <!-- #scripts -->

El modo **Scripts** conecta el mapa con los scripts de una misión. Un mapa de escaramuza no lo necesita.

Un nivel no tiene activadores propios. Nombra un **archivo de datos del juego**, y ese archivo contiene los activadores de la misión. Los activadores encuentran los objetos del nivel mediante **alias**: listas de objetos con nombre que los datos del juego declaran y el nivel rellena.

El editor no escribe activadores. Se escriben en el archivo de datos del juego, fuera de la partida.

## Archivo de datos del juego <!-- #game-set-file -->

El archivo con el que se guarda el nivel. Para cambiarlo, escribe el nuevo y haz clic en **Usar para el nivel guardado**. Los datos del juego en uso no cambian ahora: los nuevos se cargan la próxima vez que se cargue el nivel guardado.

## Alias <!-- #aliases -->

«Alias (31 declarados en los datos del juego)»: todos los alias que declaran los datos del juego, cada uno con el número de objetos que contiene. **Filtro de alias** acorta la lista. Haz clic en un alias para elegirlo; la línea de debajo dice cuántos objetos contiene y cuántos están seleccionados.

Selecciona primero los objetos, con la herramienta **Seleccionar, mover, girar** del modo [Objetos](objects.md#select-move-turn) o haciendo clic en ellos en el mapa.

## Añadir la selección y Sacar la selección <!-- #add-the-selection-and-take-the-selection-out -->

Meten los objetos seleccionados en el alias elegido o los sacan de él.

## Seleccionar sus objetos <!-- #select-its-objects -->

Selecciona los objetos del alias para que puedas verlos.

## Vaciar <!-- #empty-it -->

Saca todos los objetos del alias elegido.

Los cambios en los alias se pueden deshacer y se guardan con el mapa.
