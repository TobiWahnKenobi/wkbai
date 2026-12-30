---
title: Agua
order: 40
translation-of: 52b1f4ee4c04
---

# Agua <!-- #water -->

Los mares, los lagos y los ríos, y las cascadas y los saltos de agua donde caen los ríos.

![Gráficos > Agua](shot:options-water)

## Agua <!-- #water -->

Cómo se dibuja el agua. Cada clic pasa al nivel siguiente.

- **Original:** el agua del original: dos capas de la textura de agua del mapa que se deslizan una sobre otra.
- **Desactivado:** un color liso.
- **Muy bajo:** la textura del agua con ondas rizadas y el destello del sol.
- **Bajo:** también el cielo reflejado en ella (con [nubes volumétricas](sky-weather.md#clouds), también las formas de las propias nubes y las células de tormenta, en los lagos, el mar y el hielo; se quita con [Nubes en el agua](#clouds-in-the-water)), agua más oscura donde es más profunda, sombras de nubes, espuma en las orillas, un aspecto distinto para los ríos y el mar, y reflejos cortos de la tierra.
- **Medio:** el aspecto de mar abierto de Alto sobre una superficie plana, con reflejos más largos.
- **Alto** (predeterminado): la propia superficie se mueve con las olas, con espuma en las crestas y en la rompiente. Necesita una tarjeta gráfica capaz de teselar; sin ella se ve como Medio.

  Las crestas blancas dependen del viento: ninguna hasta una brisa suave, más cuanto más fuerte sopla; más en los últimos 150 m antes de una costa hacia la que corren las olas y menos en alta mar. Una cresta que rompe es blanca en el centro, con una red de hilos de espuma rotos detrás. Su claridad sigue a la luz, así que no brilla de noche.
- **Muy alto:** entre Alto y Ultra.
- **Ultra:** olas más finas hasta más lejos y los reflejos más largos. Doce olas de longitudes sin relación entre sí corren en torno a la dirección del viento, de modo que no se ve ningún patrón repetido.

**Coste:** en una vista con un río grande y una cascada, Original tardó 4,8 ms por fotograma, Alto 5,4 y Ultra 5,7 (el agua y las cascadas juntas, Radeon RX 6900 XT); desde entonces, las olas de Ultra se han vuelto alrededor de un tercio más rápidas. La primera vez que inicias una versión nueva de wkbai con el agua en Ultra puede tardar varios minutos, mientras se prepara su sombreador para tu tarjeta gráfica; las siguientes veces se usa el guardado.

**El mar lejano:** con [Ampliar el mapa](terrain-grass.md#extend-map), el mar más allá del borde del mapa tiene olas y se encrespa según la fuerza y la dirección del viento hasta el horizonte: en calma refleja la tierra, con viento fuerte la imagen reflejada se rompe. El agua cercana se transforma en él con la distancia, así que no hay ningún borde ni rectángulo donde acaba el mapa, y el agua muy lejana no se convierte en un espejo.

## Ríos con corriente <!-- #flowing-rivers -->

Con «Agua» en Bajo o superior; activado de forma predeterminada. Los ríos corren aguas abajo en vez de ondular en el sitio, siguiendo los ríos del propio mapa. **Coste:** ninguno que se pueda medir. Calcular la corriente lleva un momento cuando se carga un mapa con muchos ríos.

## Cascadas <!-- #waterfalls -->

Las cascadas y los saltos de agua donde caen los ríos pintados, y los rápidos, los saltos y las cascadas de los ríos en pendiente de una carpeta de mapa ([ríos con agua](../../ui/editor/map-format.md#the-land-from-a-plan)):

Los rápidos se dibujan como agua que corre: cabezas blancas, hilos de espuma a lo largo de la corriente y lenguas transparentes entre ellos.

- **Desactivado:** ninguna (el original tampoco las tiene).
- **Bajo:** la cortina de agua que cae y los saltos.
- **Medio:** también espuma en el agua de abajo y algo de neblina.
- **Alto** (predeterminado): también se ve a través de la cortina, que se rasga en hebras cada vez más rápidas al caer, con más neblina y salpicaduras. La cortina transparente necesita «Agua» en Bajo o superior.
- **Ultra:** el detalle más fino, una cortina que oscila, ondas en anillo que se extienden desde su pie, y toda la neblina y las salpicaduras.

**Coste:** parte del coste del agua indicado arriba; solo donde hay una cascada a la vista.

## Reflejos en el agua en espacio de pantalla <!-- #screen-space-water-reflections -->

Con «Agua» en Bajo o superior; activado de forma predeterminada. El agua refleja la tierra, los edificios y las unidades que están sobre ella, mientras estén en la pantalla. Desactivado: refleja solo el cielo (y los reflejos con trazado de rayos, si están activados).

## Reflejos en el agua con trazado de rayos <!-- #ray-traced-water-reflections -->

Con «Agua» en Bajo o superior; desactivado de forma predeterminada. Los edificios, los árboles y las unidades se reflejan incluso cuando están fuera de la pantalla o tapados, mediante el trazado de rayos. La tierra la siguen mostrando los reflejos en espacio de pantalla. Necesita una tarjeta gráfica con trazado de rayos; consulta [Gráficos](index.md#ray-tracing). **Coste:** entre 0,3 y 0,4 ms, casi todo para preparar la escena para los rayos en cada fotograma. Si también están activadas las sombras con trazado de rayos, ambas cosas juntas cuestan menos, porque ya no se dibuja el mapa de sombras.

## Nubes en el agua <!-- #clouds-in-the-water -->

Con «Agua» en Bajo o superior y las nubes volumétricas; activado de forma predeterminada. Los lagos, el mar y el hielo reflejan las formas de las propias nubes y las torres de una tormenta, que se desplazan con las nubes del cielo; las olas las rompen. Desactivado: el agua refleja solo los colores del cielo, agrisados por igual según la nubosidad. **Coste:** unos 0,1 ms.

> wkbai: el agua del original es el nivel Original. Todo lo que está por encima, la corriente y las cascadas son propios de wkbai.
