---
title: Mareas
order: 87
translation-of: 78214bfd01bc
---

# Mareas <!-- #tides -->

La sección **Mareas** fija cuánto baja el mar abierto en la bajamar en tu mapa, en las partidas con la opción [Mareas](../frontend/skirmish/wind.md#ebb-and-tide) de la sala. Aparece en todos los modos del [editor de mapas](index.md), debajo de [Clima](climate.md); haz clic en su título para abrirla.

La línea de agua del mapa es la pleamar de marea viva: la marea solo baja el mar desde ahí, toda la amplitud en marea viva y un 37 % de ella en marea muerta ([Mareas](../../mechanics/tides.md)). Los lagos y los ríos no tienen mareas.

## La amplitud <!-- #the-range -->

- **Amplitud automática** (activada al principio): el juego calcula la amplitud a partir del mapa: 1,5 m en una costa abierta, menos en un mar casi cerrado por tierra y más sobre fondos poco profundos y en las bahías (3 m como máximo).
- **Amplitud de marea viva en costa abierta:** con la amplitud automática desactivada, la que tiene una costa abierta en marea viva, de 0 a 3 m. Los fondos poco profundos y las bahías siguen recibiendo más.

## Hora de la pleamar <!-- #time-of-high-water -->

En qué momento del día llegan las pleamares, como fracción de medio día (de 0 a 0,99). Las dos pleamares del día se desplazan lo mismo.

## La amplitud propia de cada región <!-- #each-regions-own-range -->

Cuando el mapa tiene más de una región marina ([regiones marinas](water.md#sea-regions-wind)), cada una tiene una línea con su letra (de la A a la H) y su nombre: marca **amplitud propia** para dar a esa región la suya con el control deslizante de al lado. Sin marcar, toma la del mapa.

## Previsualizar la pleamar y la bajamar <!-- #preview-high-and-low-water -->

- **Previsualizar la pleamar** y **Previsualizar la bajamar** activan las mareas en el editor, en marea viva, y ponen la hora en esa pleamar o bajamar, para que veas dónde quedan al descubierto los bajíos y qué aguas dejan de ser navegables.
- **Sin mareas** devuelve el mar a la línea del mapa.

## El informe <!-- #the-report -->

Debajo de los botones, para cada región marina: su amplitud en marea viva y en marea muerta (y «(cerrado)» si es un mar rodeado de tierra), y lo que hace en el mapa la bajamar de marea viva: cuántas casillas de bajío deja al descubierto (demasiado profundas para vadearlas en la pleamar, vadeables en la bajamar), cuánto fondo marino deja en seco y dónde se quedan sin agua los barcos. En un mapa sin mar abierto dice que no hay mareas.

## Guardar <!-- #saving -->

[Guardar](saving.md#save-map) escribe las mareas en el archivo `map.json` del mapa, como `environment.tides` ([el formato de mapas de wkbai](map-format.md)), en cuanto las hayas cambiado.

> wkbai: el juego original no tiene mareas.
