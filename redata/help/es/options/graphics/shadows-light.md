---
title: Sombras y luz
order: 30
translation-of: ae94f15125e2
---

# Sombras y luz <!-- #shadows-and-light -->

Las sombras del sol y el resto de la luz que cae sobre la tierra: la de los fuegos, la del cielo y la que rebota en el suelo y los muros.

![Gráficos > Sombras y luz](shot:options-lighting)

## Sombras de los edificios <!-- #building-shadows -->

Activado (predeterminado): los edificios y los árboles proyectan sombras al sol. Desactivado: ninguna, y los ajustes de sombras que dependen de ellas aparecen en gris.

wkbai también da sombra a los objetos fijos que en el original no la tienen: las ruinas y los edificios destruidos (también los del Círculo de piedras), los afloramientos de roca, los yacimientos de oro, los pecios, los árboles caídos, las piedras, los tocones, los portales, el observatorio, la tienda de piedra, la taberna local independiente, el pedestal de la estatua, el muñeco de entrenamiento, el carro de suministros roto y los gigantes.

## Luz en sombras de edificios <!-- #light-in-building-shadows -->

Con «Sombras de los edificios»: cuánta luz queda en las sombras, de 0 (negro) a 1 (sin sombra alguna). Predeterminado: 0,71, como en el original.

## Sombras de los muros <!-- #wall-shadows -->

Con «Sombras de los edificios»; activado de forma predeterminada. Los muros y las empalizadas también proyectan sombra. En el original no la tienen.

## Detalle de sombras de edificios <!-- #building-shadow-detail -->

Con «Sombras de los edificios»: la nitidez de las sombras.

- **Original** (predeterminado): como en el original.
- **Alto:** el doble de finas.
- **Muy alto:** cuatro veces más finas.

El mapa de sombras más fino se aplica a partir del próximo mapa. **Coste:** más memoria gráfica y un poco más de tiempo para dibujar las sombras.

## Sombras de los personajes <!-- #character-shadows -->

Activado (predeterminado): las unidades proyectan sombra. En wkbai también la proyectan las gallinas, las ovejas, las carretas, los campesinos granjeros y los escuderos; en el original no la tienen.

## Sombras reales de los personajes <!-- #real-character-shadows -->

Con «Sombras de los personajes» y «Sombras de los edificios»; activado de forma predeterminada. Las unidades proyectan sombras con su forma real, que se mueven con ellas, en lugar de la mancha oscura y redonda que el original pone debajo de cada una.

## Sombras con trazado de rayos <!-- #ray-traced-shadows -->

Con «Sombras de los edificios»; desactivado de forma predeterminada. Las sombras del sol de edificios, árboles y unidades se trazan rayo a rayo en vez de dibujarse a partir de un mapa de sombras, así que son exactas a cualquier distancia y nunca se ven pixeladas. Necesita una tarjeta gráfica con trazado de rayos; consulta [Gráficos](index.md#ray-tracing). **Coste:** menos trabajo para el procesador que antes, pero más para la tarjeta gráfica: en la prueba de rendimiento de wkbai, unos 5 o 6 ms más de tarjeta gráfica por fotograma que el mapa de sombras al que sustituyen (10 ms en total en lugar de 4,4, Radeon RX 6900 XT). Donde es el procesador el que frena el juego, como en ese equipo de pruebas, el juego va más rápido a pesar de todo; con una tarjeta gráfica más débil puede ir más lento.

## Sombras de contacto <!-- #contact-shadows -->

Activado (predeterminado): las sombras pequeñas donde los pies de las unidades, las cercas y los muros tocan el suelo, que las sombras normales son demasiado bastas para mostrar. **Coste:** pequeño.

## Sombras de árboles en el suelo <!-- #tree-ground-shadows -->

Activado a partir de Bajo (desactivado con Original). El mapa de sombras del sol solo alcanza un tramo por delante de la cámara, de modo que los árboles más lejanos se quedaban sin sombra. Con esta opción, cada uno recibe una sombra suave en el suelo, la del pie y la de la copa, en el lado opuesto al sol, tan oscura como las sombras normales, que va apareciendo donde estas terminan. No se usa con las [sombras con trazado de rayos](#ray-traced-shadows), que ya dan sombra a todos los árboles. **Coste:** pequeño.

## Luz de los fuegos <!-- #light-from-fires -->

Activado (predeterminado): los fuegos iluminan el suelo y los modelos que los rodean: edificios en llamas, flechas incendiarias, hechizos de fuego, hasta 16 a la vez. Con [Fuego](#fire) en Bajo o Alto, la luz es más anaranjada y parpadea y oscila con las llamas; en Alto, además, es más fuerte y llega más lejos cuanto más dañado está el edificio. Los fuegos cercanos entre sí comparten una sola luz mayor, un árbol en llamas ilumina una zona más amplia y las ventanas iluminadas conservan su luz junto a un gran fuego. De día el sol eclipsa la luz de los fuegos; de noche es más fuerte. Muchos fuegos juntos no iluminan el suelo más que unos pocos.

## Fuego <!-- #fire -->

El aspecto de los fuegos.

- **Original:** las imágenes de llamas del juego original.
- **Bajo:** llamas dibujadas que suben y parpadean, metidas en el edificio que arde en vez de estar delante de él, con hollín que se aclara y se desvanece al subir, y una columna de humo sobre el edificio en llamas.
- **Alto** (predeterminado): las llamas de Bajo, más finas, con un halo alrededor de cada fuego, una columna de humo más densa y el aire caliente que tiembla encima.

Con Bajo y Alto, las llamas se inclinan y se mueven con el [viento](../../mechanics/seasons-weather.md#wind), y un árbol en llamas levanta una sola columna de humo. La [luz de los fuegos](#light-from-fires) es más anaranjada y parpadea y oscila con las llamas. Bajo y Alto necesitan los gráficos mejorados; sin ellos los fuegos se ven como en Original. El fuego es solo apariencia: no cambia nada en el juego, y las grabaciones siguen siendo iguales.

## Luz del cielo <!-- #light-from-the-sky -->

Activado (predeterminado): la tierra y los modelos reciben la luz y los colores del cielo en la medida en que lo tienen a la vista, de modo que los valles, los espacios entre las casas y los lados en sombra son más oscuros y toman el color del cielo; donde el cielo queda tapado, la luz del sol que rebota en el suelo rellena el hueco. Desactivado: la regla sencilla del original, que mantiene todas las laderas al menos un poco iluminadas. **Coste:** unos 0,3 ms.

## Luz indirecta (GI dinámica) <!-- #bounced-light-dynamic-gi -->

Con «Luz del cielo». La luz del sol, de la luna, del cielo y de los fuegos rebota en el suelo y en los edificios hacia lo que tienen alrededor, con el color de aquello en lo que ha rebotado.

- **Desactivado** (predeterminado): solo el rebote sencillo de «Luz del cielo».
- **Bajo:** en el suelo y los edificios, una vez.
- **Alto:** también en las unidades, dos veces y recogida desde más lejos.
- **Ultra:** lo mismo que Alto; además, las ventanas iluminadas, los fuegos y las lámparas de los edificios dan de noche luz de verdad desde donde están, con su color.

**Coste:** Bajo, unos 0,1 ms; Alto, entre 0,2 y 0,3 ms; la luz de las ventanas en Ultra añade unas centésimas más.

## Intensidad de la luz indirecta <!-- #bounced-light-strength -->

Con la luz indirecta activada: la fuerza del rebote, de 0 a 3; predeterminado, 1.

## Intensidad de la luz de las ventanas (Ultra) <!-- #window-light-strength-ultra -->

Con la luz indirecta en Ultra: la fuerza de la luz de ventanas, fuegos y lámparas, de 0 a 3; predeterminado, 1, que se suma al rebote.

## Alcance de las luces nocturnas <!-- #night-light-distance -->

Hasta qué distancia del punto que miras llega la luz de ventanas, lámparas, antorchas y fuegos, de 100 a 600; predeterminado, 240. Las luces brillan con toda su fuerza hasta el 70 % de esa distancia y se van apagando hacia el límite, así que aparecen y desaparecen con suavidad al moverte. Un alcance mayor cuesta un poco más con la luz indirecta en Ultra.

## Bruma del tiempo (niebla del aire) <!-- #weather-haze-air-fog -->

Activado (predeterminado): la bruma de la distancia sigue al tiempo. Con el aire seco y limpio tras la lluvia ves lejos; un día de verano húmedo o caluroso es más brumoso; la lluvia, la nieve y la llovizna acortan la vista, sobre todo la lluvia fuerte y la ventisca; el polvo de una sequía vuelve el aire cálido y turbio; y en una mañana de neblina, la niebla se posa en los valles. Las nubes y las tierras lejanas se funden en la misma bruma, que toma el color del cielo en cada dirección, más clara hacia el sol. El propio cielo se vuelve más lechoso con el aire brumoso. Desactivado: la niebla de antes, a la misma distancia haga el tiempo que haga. No tiene efecto cuando «Sin niebla» o «Distancias de niebla propias» está activado, ni en una partida con [el día y la noche y las estaciones](../../ui/frontend/skirmish/weather.md) desactivados en la sala.

- **Coste:** muy pequeño.

## Bancos de niebla (tipos de niebla) <!-- #fog-banks-kinds-of-fog -->

Activado (a partir de Alto): en una partida con [Tipos de niebla](../../ui/frontend/skirmish/weather.md#kinds-of-fog) activado en la sala, la niebla matinal, la niebla marina y las nubes en las cimas de las colinas se dibujan donde están, como bancos con un límite superior. Desactivado: una niebla baja y tenue por todo el mapa representa la niebla matinal y la marina, y las nubes en las colinas no se dibujan. Las reglas son las mismas en ambos casos: el campo de visión es corto donde hay niebla, se dibuje o no. Necesita «Bruma del tiempo»; con [Sin niebla](view-fog.md#fog-off) o [Distancias de niebla propias](view-fog.md#own-fog-distances) activado, no se dibuja ninguna de estas nieblas.

- **Coste:** pequeño, y ninguno mientras no haya niebla de este tipo.

## Oclusión ambiental <!-- #ambient-occlusion -->

Activado (predeterminado): los rincones, el suelo junto a los edificios y los huecos entre las cosas son un poco más oscuros, como con la luz real. **Coste:** pequeño.

## Intensidad de la oclusión ambiental <!-- #ambient-occlusion-strength -->

Con «Oclusión ambiental» activado: cuánto se oscurecen esos lugares, de 0 (nada) a 1; predeterminado, 0,7. Su alcance se fija en el [archivo de ajustes](../config-file.md#ssaoradius).

> wkbai: el original tiene las sombras de los edificios (con el detalle Original, sin los muros), las sombras redondas de las unidades y su propia iluminación sencilla. El resto de esta página es propio de wkbai.
