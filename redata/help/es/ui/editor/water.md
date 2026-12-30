---
title: Agua
order: 30
translation-of: dc06514a59af
---

# Agua <!-- #water -->

El modo **Agua** pone agua en el mapa y dice de qué tipo es. Sus dos primeras herramientas crean el agua en sí: lagos y mares. Las otras tres solo cambian su aspecto y su movimiento: ríos con corriente, las olas de los mares y cascadas.

![El modo Agua con un curso de agua y dos regiones marinas dibujados sobre el mapa](shot:editor-water)

## Cómo funciona el agua <!-- #how-water-works -->

El agua de un mapa sale de **puntos de lago**. Desde cada punto, el agua se extiende por todas las casillas de alrededor que están más bajas que su nivel, mientras el suelo siga siendo más bajo. Por eso:

- **Haz primero la hondonada.** Baja el suelo en el modo [Terreno](terrain.md) y luego añade un lago en ella. En suelo llano, incluso 1 m de agua inunda una gran extensión.
- **Un mar** es un punto de lago al nivel del mar, en un terreno bajo abierto al borde del mapa.
- **El agua sigue al suelo.** Después de cada trazo de altura, los lagos vuelven a llenarse. Excava un canal desde un lago y el agua entrará en él, mientras el canal quede por debajo del agua.
- **El agua cierra el paso a las unidades terrestres.** Las unidades la rodean; solo los barcos navegan por ella ([barcos](../../mechanics/naval.md)).

## Añadir un lago <!-- #add-a-lake -->

Haz clic en el suelo: ahí se pone un punto de lago cuyo nivel de agua es la altura del suelo en ese punto más la **Profundidad**. El agua llena todo lo que hay alrededor y está más bajo.

## Profundidad (m) <!-- #depth-m -->

A qué altura queda el agua sobre el suelo en el que haces clic: de 0,5 a 30 metros (3 al principio). Debajo de la herramienta, el editor cuenta los lagos del mapa.

## Quitar un lago <!-- #remove-a-lake -->

Haz clic en el agua: desaparece el lago que la creó y su agua se vacía. Donde se juntan dos lagos del mismo nivel, un segundo clic quita el otro. Un clic en suelo seco dice «Aquí no hay agua».

## Superficie <!-- #surface -->

Un pincel que dice qué es el agua que tiene debajo. Mantén pulsado el botón izquierdo y pinta; solo cambia casillas de agua, nunca de tierra.

- **Automático:** wkbai decide según la forma del agua, como hace en los mapas sin diseño.
- **Río:** agua con corriente y aspecto de río.
- **Lago:** agua en calma con olas pequeñas.
- **Mar:** las olas de una región marina. Elige la región en **Región marina** (consulta [Regiones marinas](#sea-regions-wind)).
- **Radio (m):** el tamaño del pincel, de 2,5 a 100 metros.

Las casillas pintadas se ven en color sobre el mapa: los ríos en azul claro, los lagos en verde y los mares en el color de su región.

## Cursos de agua <!-- #waterways -->

Un curso de agua es el recorrido de un río, desde el nacimiento hasta la desembocadura. El agua que queda dentro de su anchura fluye a lo largo de él.

1. Haz clic en **Nuevo curso de agua**.
2. Haz clic en el suelo donde nace el río, luego en varios puntos de su recorrido y, por último, en la desembocadura. Cada clic añade un punto.
3. Un clic derecho quita el último punto.
4. Ajusta su **Anchura (m)** (de 2,5 a 100).

La lista muestra los cursos de agua del mapa y sus puntos. Haz clic en uno para añadirle puntos, cambiar su anchura o eliminarlo con **Borrar el curso de agua**. Sobre el mapa se dibujan como líneas con flechas que muestran la corriente; el elegido es blanco.

Un curso de agua solo dirige el agua que ya existe. Para crear el río en sí, excava su lecho por debajo del nivel de un lago o pinta texturas de río.

## La velocidad de los cursos de agua <!-- #waterway-speeds -->

Con la [corriente de los ríos](../../mechanics/water-and-currents.md) activada, el río empuja y daña a las unidades que están en él. Si un curso de agua no tiene velocidad propia, su agua fluye con la rapidez que wkbai calcula a partir del terreno. Un creador de mapas puede darle una velocidad en metros por segundo: por debajo de 0,5 m/s cuenta como lenta; por debajo de 1,2 m/s, como normal; y por encima, como rápida. También puede tener una velocidad en cada uno de sus puntos (`speeds`), para un río perezoso en la llanura que baja rápido por una garganta; un 0 en un punto toma la velocidad propia del curso de agua. La lluvia y las crecidas lo aceleran, como a cualquier río.

La velocidad también se ve: las ondas y la espuma se mueven tan deprisa como fluye el río, y a partir de 2 m/s el agua se dibuja apretada y rota, como en los rápidos. Un curso de agua sin velocidad se ve como antes.

El editor todavía no tiene un campo para ella. Escríbela en el archivo `water.json` de la carpeta del mapa ([el formato de mapas de wkbai](map-format.md#whats-in-a-map-folder)): `"speed": 1.5` junto a los `"points"` y la `"width"` del curso de agua, o `"speeds": [0.5, 0.5, 3.5, 1.8]`, una por punto. El botón **Guardar el mapa** del editor la conserva.

## Cascadas <!-- #waterfalls -->

1. Haz clic en un extremo del borde por el que se precipita el agua y luego en el otro. El borde sigue los límites de las casillas a lo largo de esa línea.
2. El agua cae hacia el lado más bajo: desde el agua de arriba, o desde un manantial si no la hay, hasta el agua de abajo o el suelo al pie de la pendiente.
3. Un clic derecho cerca de una cascada la quita.

Las cascadas colocadas se dibujan sobre el mapa como líneas naranjas.

**También las cascadas que tiene el mapa:** activado al principio. wkbai encuentra cascadas por sí solo donde hay un estanque detrás de una cresta baja, al borde de un acantilado, y el suelo cae con fuerza hasta el agua de abajo. Desactívalo para conservar solo las que has colocado tú.

Las cascadas solo se ven si el ajuste gráfico [Cascadas](help:option/waterfalls) no está en Desactivado.

## Regiones marinas (viento) <!-- #sea-regions-wind -->

Cada región marina tiene su propio viento y, por tanto, sus propias olas. Un mapa puede tener hasta 8. Cada fila muestra:

- **su color,** con el que se ve su mar pintado sobre el mapa;
- **su nombre;**
- **su viento:** hacia dónde avanzan sus olas, en grados (0 es hacia el este; 90, hacia el sur). Lo muestra una flecha sobre su mar;
- **sus olas:** su altura, de x0 (calma) a x3;
- **x:** elimina la región. Su mar vuelve a la primera. La primera región no se puede eliminar.

**Añadir una región** crea una y la selecciona para el pincel **Superficie**. Pinta el mar de una región con **Superficie** y **Mar**. Donde se juntan dos regiones, sus olas se mezclan. La primera región es también el viento de los mares que quedan en Automático y el de los lagos.

En una partida con el [viento](../frontend/skirmish/wind.md) de la sala activado, las olas avanzan con el viento de la partida, y su altura y longitud dependen de la fuerza de este y de cuánta agua abierta hay a barlovento; la distancia que recorre el viento sobre el agua abierta se sigue midiendo por separado en cada región, y cada una tiene su propia [marea](tides.md).

## Guardar el diseño del agua <!-- #save-water-design -->

Escribe el diseño (la superficie, los cursos de agua, las cascadas y las regiones marinas) del mapa que está abierto, como `Maps\<map>\<map>.water` en tu carpeta de usuario (la ruta aparece debajo del botón). También sirve para los mapas del propio juego, sin cambiarlos. **Guardar el mapa** también escribe el diseño, con el nuevo nombre de tu mapa ([guardar](saving.md#save-map)).

## Borrar el diseño <!-- #clear-design -->

Elimina todo el diseño: superficie, cursos de agua, cascadas y regiones. Los lagos se quedan. Guarda después para eliminar también el archivo. Deshacer recupera el diseño.

## Las estaciones cambian el agua <!-- #seasons-change-the-water -->

Con las estaciones activadas, el agua que diseñas cambia a lo largo del año: las crecidas hinchan los ríos y las cascadas, las sequías los secan y el invierno los hiela, de modo que las unidades pueden andar sobre el hielo. En una sequía, un río se reduce a un hilo de uno o dos metros de ancho por el centro de su lecho, y un río ancho, a cerca de un tercio de su anchura; el hilo de un arroyo en pendiente sigue sin interrupción hasta el borde de su cascada o hasta el lago en el que desemboca. En tiempo seco, su cascada se reduce a unas pocas hebras tenues; en una sequía dura, solo ese hilo baja por la roca. Las desembocaduras cercanas al mar siguen llenas. Consulta [las estaciones y el tiempo](../../mechanics/seasons-weather.md).

> wkbai: el juego original no tiene diseños del agua, cascadas ni regiones marinas. Lee los lagos de un mapa, pero solo los 63 primeros.
