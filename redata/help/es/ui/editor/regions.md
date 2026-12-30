---
title: Regiones
order: 80
translation-of: 5b900bdf7544
---

# Regiones <!-- #regions -->

La [cronología (F7)](../hud/chronicle.md#timeline) nombra sus sucesos según el lugar en el que ocurren: «Batalla de Ergor». Esos lugares son las **regiones** del mapa. wkbai las calcula por sí solo la primera vez que se juega un mapa, a partir del terreno: bosque, colinas, agua, etcétera. En el modo **Regiones** puedes cambiarlas y ponerles nombre.

Una región se compone de **celdas** de 8 por 8 casillas (40 m de lado). Sobre el mapa se dibujan los límites de las celdas: líneas blancas marcadas entre regiones y líneas tenues dentro de cada una. La región elegida se rellena con su color, y el nombre de cada región aparece en su centro.

## Pintar celdas y Elegir una región <!-- #paint-cells-and-pick-a-region -->

- **Pintar celdas:** mantén pulsado el botón izquierdo del ratón sobre el suelo: las celdas que quedan bajo el pincel se unen a la región elegida.
- **Elegir una región:** haz clic en el mapa para elegir la región de ese punto.

## Radio (m) <!-- #radius-m -->

El tamaño del pincel: de 2,5 a 150 metros.

## La lista de regiones <!-- #the-region-list -->

Las regiones del mapa, cada una con su nombre, su tipo y su número de celdas. Haz clic en una para elegirla.

## Nombre <!-- #name -->

El nombre de la región elegida, tal como lo muestra la cronología.

## Tipo <!-- #kind -->

Qué es la región: llanura, prados, bosque, colinas, montañas, pantano, desierto, costa, agua o mar.

## Borrar la región <!-- #delete-region -->

Elimina la región elegida. Sus celdas pasan a la región de al lado. La última región no se puede borrar.

## Nueva región <!-- #new-region -->

Elige un tipo en el cuadro que hay delante del botón y haz clic en **Nueva región**. Recibe un nombre de ese tipo y queda elegida, lista para pintar.

## Guardar las regiones <!-- #save-regions -->

Conserva tus regiones de este mapa en tu carpeta de usuario (`saved\Regions\<map>.json`).

- Las regiones guardadas se conservan aunque se edite el mapa, siempre que este no cambie de tamaño.
- **Guardar el mapa** guarda también las regiones editadas con el nuevo nombre de tu mapa.
- Los cambios en las regiones se pueden deshacer.

> wkbai: el juego original no tiene cronología ni regiones.
