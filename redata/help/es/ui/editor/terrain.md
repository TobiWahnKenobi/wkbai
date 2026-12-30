---
title: Terreno
order: 10
translation-of: 0eb738fafb71
---

# Terreno <!-- #terrain -->

El modo **Terreno** da forma al suelo: colinas, valles, rampas, mesetas y las hondonadas que llenan los lagos.

Elige una herramienta, mantén pulsado el botón izquierdo del ratón sobre el suelo y mueve el ratón. El pincel es redondo. Actúa con más fuerza en el centro y se atenúa hacia el borde, así que las colinas salen redondeadas.

## Subir <!-- #raise -->

Eleva el suelo bajo el pincel, un poco más cuanto más tiempo mantengas pulsado el botón.

## Bajar <!-- #lower -->

Hunde el suelo bajo el pincel. Baja el suelo para hacer la hondonada de un lago ([Agua](water.md)).

## Suavizar <!-- #smooth -->

Acerca cada punto del suelo a la altura de los que lo rodean. Úsalo para redondear bordes afilados, suavizar una pendiente que deban subir las unidades o integrar una zona elevada en el terreno de alrededor.

## Allanar <!-- #flatten -->

Lleva el suelo bajo el pincel a la altura del punto donde empezaste el trazo. Empieza en la cima de una colina y pinta hacia fuera para hacer una meseta, o empieza en un valle para abrir un camino llano. Los edificios y las granjas necesitan suelo llano.

## Radio (m) <!-- #radius-m -->

El tamaño del pincel: de 5 a 100 metros (20 al principio). Una casilla mide 5 m de ancho, así que un radio de 20 m abarca unas 8 casillas de lado a lado.

## Intensidad <!-- #strength -->

La rapidez con la que actúa el pincel: de 1 a 100 (20 al principio). En **Subir** y **Bajar** es el número de escalones de altura por segundo en el centro del pincel. En **Suavizar** y **Allanar** es lo deprisa que el suelo se acerca a su objetivo.

## Alturas finas <!-- #fine-heights -->

Activado al principio. El suelo puede tomar entonces cualquier altura entre los escalones del mapa, y las pendientes quedan suaves.

- **Desactivado:** el pincel trabaja con escalones enteros, como los mapas del juego original.
- **Dónde se guardan:** la parte fina de cada altura va a un archivo propio de wkbai junto al mapa (`.wkbmap`). El juego original solo lee los escalones enteros del mapa, así que ve tus colinas un poco redondeadas hacia abajo.

## Qué pasa después de un trazo <!-- #what-happens-after-a-stroke -->

- **El agua vuelve a repartirse:** los lagos inundan el suelo nuevo. Una hondonada que excaves junto a un lago se llena si está más baja que el agua.
- **Los objetos se apoyan en el suelo nuevo:** los edificios, las unidades y los árboles de la zona que has cambiado suben o bajan con él.
- **Deshacer** anula el trazo entero ([Deshacer y rehacer](index.md#undo-and-redo)).

## Consejos <!-- #tips -->

- **Las alturas son escalones:** el mapa tiene 256 escalones enteros. La escala del mapa fija cuánto mide cada uno, así que la misma intensidad levanta colinas más altas en unos mapas que en otros.
- **Las pendientes fuertes detienen a las unidades:** se quedan atascadas en terreno muy empinado. Deja rampas para subir a cada meseta a la que quieras que lleguen los ejércitos y usa [Comprobar](saving.md#check) para asegurarte de que desde cada posición inicial se puede llegar a las demás por tierra.
- **La altura cuenta en la batalla:** las unidades ven más lejos desde un terreno más alto, y eso da más alcance a los arqueros. Vale la pena luchar por una colina cerca del centro.
- **La franja del borde:** los pinceles también llegan a la franja de tierra que rodea la zona de juego. Allí no juega nadie; es el telón de fondo. Con [Ampliar el mapa](help:option/extendMap) activado, wkbai continúa el terreno más allá a partir de esa franja.
