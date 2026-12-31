---
title: Controles de la grabación
order: 100
translation-of: 457ac40b6cd2
---

# Controles de la grabación <!-- #replay-controls -->

![Los controles de la grabación bajo la barra superior](shot:hud-replay-controls)

Una partida grabada se reproduce en la pantalla de juego normal, con una barra de controles bajo la barra superior, en el centro. Puedes mover la cámara, seleccionar unidades para examinarlas y abrir las [estadísticas y la cronología](chronicle.md), que muestran a todos los jugadores. No puedes dar órdenes: no hay botones de órdenes. Carga una grabación desde **Cargar partida > Grabaciones** (consulta [Cargar partida](help:ui/frontend/load)).

## Los controles <!-- #the-controls -->

De izquierda a derecha:

- **Reproducir / pausa** (**P**). También inicia una grabación que [empezó en pausa](../frontend/load.md#start-paused).
- **Las velocidades** 0,5x, 1x, 2x, 4x, 8x y 16x; la que se usa está iluminada. Las teclas **+** y **−** del teclado numérico las recorren.
- **«>> 1:00»** salta un minuto hacia delante.
- **Registro** abre el [registro de sucesos](#the-event-log) (**L**).
- **El tiempo reproducido / la duración total**, por ejemplo «12:40 / 25:03».

Debajo, una línea dice qué está pasando: «En pausa», «Avanzando hasta 15:00…», «Fin de la grabación» o «Velocidad 16x (alcanzada: 6,2x)» cuando el equipo no puede reproducir tan deprisa.

## La barra <!-- #the-bar -->

Bajo los botones, una barra se va llenando a medida que se reproduce la grabación. Unas marcas señalan en ella los sucesos: **rojas** para los combates, **blancas** para los asentamientos y los jugadores. Pasa el ratón por una marca para leer el suceso; haz clic en ella para ver el lugar.

## Saltar hacia delante <!-- #jumping-ahead -->

Haz clic en la barra **por delante** de la parte reproducida para saltar hasta ahí, o pulsa «>> 1:00». La partida corre hasta ese punto tan deprisa como puede mientras miras, con el destino marcado más claro en la barra. Una grabación no puede retroceder.

## El registro de sucesos <!-- #the-event-log -->

![El registro de sucesos de la grabación con todos los filtros activados](shot:hud-replay-log)

**L** o **Registro** abre una ventana con todos los sucesos anunciados hasta ahora, del más reciente al más antiguo, con su hora y su icono. Los interruptores de arriba la filtran: **Combates**, **Asentamientos**, **Edificios**, **Unidades**. Haz clic en una fila para ver el lugar.

Las líneas están en el [idioma](help:option/language) que elegiste. Si cambias de idioma, las líneas que ya están en el registro se quedan como estaban; las nuevas usan el idioma nuevo.

## Sucesos <!-- #events -->

A medida que avanza la grabación, cada suceso se anuncia en una línea en la parte superior de la pantalla (que se desvanece a los 6 segundos) y queda marcado un rato en el minimapa:

- batallas (espadas cruzadas; un barco si es una batalla naval), asedios, incursiones y, cuando termina una batalla, quién perdió a cuántos;
- asentamientos fundados, edificios terminados, destruidos o capturados;
- unidades entrenadas (sumadas por jugador cada 15 segundos de juego);
- jugadores derrotados (una cruz roja);
- héroes que surgen y héroes que caen.

> wkbai: las grabaciones y su reproducción son propias de wkbai. «Grabar la partida», en los ajustes de la sala, activa la grabación.
