---
title: Terreno y hierba
order: 50
translation-of: 55d007fd5509
---

# Terreno y hierba <!-- #terrain-and-grass -->

El suelo: su forma y su brillo, la tierra que se dibuja más allá del borde del mapa, la hierba que lo cubre y cómo se mueven los árboles y la hierba con el viento.

![Gráficos > Terreno y hierba](shot:options-terrain)

## Fresnel del suelo (reflejo del cielo) <!-- #ground-fresnel-sky-sheen -->

Cuánto refleja el suelo el cielo cuando lo miras en ángulo rasante, como hace el suelo real: de 0 (desactivado) a 1; predeterminado, 0,35. **Coste:** unos 0,1 ms cuando se ve mucho terreno lejano.

## Teselación del terreno <!-- #terrain-tessellation -->

Cerca de la cámara, el suelo se divide en piezas más finas y se suaviza entre los puntos de altura del mapa, de modo que las colinas son redondas y no angulosas. Los edificios y las unidades se apoyan en el suelo suavizado; las alturas con las que cuenta el juego no cambian. En los mapas propios de wkbai, los acantilados que cruzan la cuadrícula en diagonal siguen siendo paredes rectas en vez de redondearse en escalones ([acantilados en diagonal](../../ui/editor/map-format.md#cliffs-across-the-diagonal)).

- **Desactivado:** el suelo del original.
- **Bajo:** hasta 4 piezas por borde de casilla.
- **Medio** (predeterminado): hasta 8.
- **Alto:** hasta 16.

Necesita una tarjeta gráfica capaz de teselar. **Coste:** pequeño en Medio, mayor en Alto con la cámara baja.

## Relieve por paralaje (terreno) <!-- #parallax-occlusion-mapping-terrain -->

Da verdadero relieve a las texturas del suelo: las piedras, las rodadas y los terrones sobresalen, tapan lo que tienen detrás y proyectan sus propias sombras pequeñas. Necesita texturas del suelo con mapas de altura, de un mod o un paquete de texturas ([mapas de material](../../mechanics/mods.md#material-maps-for-the-ground)); las del propio juego no los tienen, así que sin un paquete así este ajuste no cambia nada.

- **Desactivado** (predeterminado).
- **Bajo**, **Medio**, **Alto:** más pasos a lo largo de cada rayo de visión y de sol, con un relieve más fino y bordes más limpios.

El suelo tan lejano que su relieve tendría menos de un tercio de píxel de profundidad se dibuja sin él. **Coste:** hasta unos 0,5 ms en Alto cuando el suelo cercano llena la pantalla, unos 0,2 ms en las vistas habituales (Radeon RX 6900 XT, 1920 x 1080).

## Profundidad del paralaje (terreno) <!-- #parallax-depth-terrain -->

Con «Relieve por paralaje (terreno)» activado: la profundidad del relieve del suelo, de 0 a 4 veces la real (predeterminado, 1, hasta 12 cm; con 4 son 48 cm). Con el zoom habitual del juego, la profundidad real parece escasa: súbela para ver mejor el relieve. **Coste:** ninguno.

## Ampliar el mapa <!-- #extend-map -->

La tierra continúa más allá del borde del mapa, con colinas, costas y mares que encajan con él, para que el mundo no acabe en la frontera. Solo se dibuja: las unidades no pueden ir allí y el juego en sí no cambia. Un mapa que trae sus propias tierras lejanas (por ejemplo, el de un lugar real) muestra esas en su lugar ([tierras lejanas guardadas](../../ui/editor/map-format.md#stored-far-land)); un mapa también puede indicar qué hay más allá de cada lado, como un mar, unas montañas o por dónde siguen sus ríos ([indicaciones para las tierras lejanas](../../ui/editor/map-format.md#hints-for-the-far-land)). Las tierras lejanas toman el aspecto del propio mapa: su suelo y su hierba continúan al otro lado del borde, sus árboles son de las especies del mapa, las de un mapa desértico (con más del 30 % de la tierra de arena) siguen siendo arena con pocos árboles, sus montañas son blancas por encima de la línea de nieve del mapa y el sol centellea en su mar igual que en el agua del mapa.

- **Desactivado** (predeterminado).
- **Cerca:** una franja de tierra alrededor del mapa, de 64 casillas de ancho.
- **Lejos:** tierra más basta más allá, hasta unos 3,6 km del mapa.
- **Horizonte:** hasta unos 30 km, tan lejos como alcanza la vista.

Para ver Lejos y Horizonte necesitas una [distancia de visión](view-fog.md#view-distance) larga; las calidades Muy alto y Ultra la fijan.

Un cambio se aplica al pulsar Aceptar (y al cargar un mapa), porque crear las tierras lejanas lleva unos segundos. No se muestra en el editor de mapas. **Coste:** casi nada por fotograma (de 0,1 a 0,2 ms); el tiempo de creación se indica en «Detalle de la ampliación».

## Detalle de la ampliación <!-- #extend-map-detail -->

Con «Ampliar el mapa» en Lejos u Horizonte: la finura de las tierras lejanas: **Bajo**, **Medio** (predeterminado), **Alto** o **Ultra**. Cada nivel es el doble de fino que el anterior. **Coste:** el tiempo de crearlas al cargar un mapa: unos segundos en Medio y Alto, hasta unos 12 segundos en Ultra. Conservarlas en el disco (más abajo) ahorra ese tiempo la próxima vez.

## Texturas de las tierras lejanas <!-- #far-land-textures -->

Con «Ampliar el mapa» en Lejos u Horizonte; activado con las calidades Muy alto y Ultra, desactivado por debajo. Las tierras lejanas muestran sobre sus colores las imágenes del suelo del mapa (hierba, bosque, arena, roca y nieve): cerca del mapa a la escala de una casilla, luego cada vez más bastas con la distancia, hasta que solo quedan los colores. Desactivado, muestran únicamente sus colores. **Coste:** unas cuantas lecturas de textura por cada píxel de tierras lejanas.

## Árboles lejanos <!-- #far-land-trees -->

Con «Ampliar el mapa» en Lejos u Horizonte; activado con las calidades Muy alto y Ultra, desactivado por debajo. Los bosques y las arboledas de las tierras lejanas reciben árboles, hasta unos 4 km más allá del mapa: imágenes de las especies del propio mapa, en su misma proporción, vistas desde el lado del que miras e iluminadas como las tierras lejanas que los rodean (el sol, las sombras de las colinas, el cielo, la nieve y la bruma). A partir de unos 1,2 km escasean, y los que quedan son un poco más grandes. No proyectan sombras propias; consulta «Sombras de los árboles lejanos». **Coste:** unos 0,5 ms por fotograma en un mapa grande con unos 20 000 árboles lejanos, y menos de un segundo, una sola vez, al crear las tierras lejanas.

## Sombras de los árboles lejanos <!-- #far-land-tree-shadows -->

Con «Árboles lejanos»; activado con Muy alto y Ultra, desactivado por debajo. Una sombra suave bajo cada árbol lejano: una mancha oscura al pie con cualquier luz y la sombra de la copa en el lado opuesto al sol, más larga cuanto más baja el sol, que se desvanece de noche, bajo las nubes y en la bruma. **Coste:** demasiado pequeño para medirlo.

## Sombras de las tierras lejanas <!-- #far-land-shadows -->

Con «Ampliar el mapa» en Lejos u Horizonte; activado de forma predeterminada. Las colinas de las tierras lejanas se dan sombra unas a otras cuando el sol está bajo. Crearlas lleva un poco más de tiempo.

## Conservar las tierras lejanas en el disco <!-- #keep-the-far-land-on-disk -->

Con «Ampliar el mapa» en Lejos u Horizonte; activado de forma predeterminada. Una vez creadas, las tierras lejanas se guardan en tu carpeta de usuario y solo se vuelven a crear cuando cambia el mapa o un ajuste que las modifica. La próxima partida en el mismo mapa empieza antes.

## Caché de las tierras lejanas (MB) <!-- #far-land-cache-size-mb -->

Con «Conservar las tierras lejanas en el disco»: el espacio máximo que pueden ocupar, de 256 a 32 768 MB, en pasos de 256; predeterminado, 4 096. Cuando se llena, se borran primero las tierras lejanas que llevan más tiempo sin usarse.

## Árboles al viento <!-- #trees-in-the-wind -->

Cómo se mueven los árboles y los arbustos con el [viento](../../ui/frontend/skirmish/wind.md) del juego. El tronco sigue firme en sus raíces y la copa y las ramas se doblan en el sentido del viento, más cuanto más fuerte sopla y en las rachas. Los árboles se balancean en unas cuantas decenas de grupos, así que los vecinos no se mueven a la vez. Sus sombras se doblan con ellos, también las [sombras con trazado de rayos](shadows-light.md#ray-traced-shadows).

- **Desactivado:** los árboles están quietos.
- **Balanceo:** los árboles se doblan y se balancean.
- **Balanceo y hojas** (predeterminado): también se agitan las ramitas y las hojas.

Con el viento desactivado en la sala, los árboles y la hierba se mueven igualmente, como con una brisa suave y constante. **Coste:** prácticamente ninguno (como mucho unos 0,04 ms con cientos de árboles a la vista).

Los bosques grandes los dibuja la propia tarjeta gráfica: los árboles que están quietos se quedan en ella, y ella misma escoge y dibuja los que están a la vista, con sus sombras. Un mapa con 30 000 árboles se dibuja varias veces más rápido que antes. Un árbol que se está talando, está seleccionado o está bajo el ratón se dibuja mientras tanto a la manera antigua. Si los bosques se ven mal en tu tarjeta gráfica, [`forest`](../config-file.md#forest) lo desactiva.

## Luz a través de hojas y piel <!-- #light-through-leaves-and-skin -->

Activado (predeterminado): la luz del sol atraviesa las hojas, así que una copa a contraluz resplandece en verde amarillento, sobre todo cuando miras hacia el sol a través de ella. En la piel, la luz envuelve las formas con suavidad y calidez. **Coste:** muy pequeño.

## Hierba <!-- #grass -->

Activado (predeterminado): cerca de la cámara crecen briznas de hierba en el suelo verde. Toman el color y la luz del suelo en el que crecen, de modo que un prado y el suelo entre sus briznas y más allá parecen una misma superficie. Junto a la cámara, cada brizna tiene su propio tono, un poco más claro u oscuro, más amarillo o azulado, en manchas de unos metros de ancho; entre unos 15 m y 70 m de distancia, esto se funde con el color del suelo. Una mancha de tierra, roca o arena entre casillas con hierba no tiene briznas.

## Hierba al viento <!-- #grass-in-the-wind -->

Con «Hierba»: cómo se mueven las briznas con el [viento](../../ui/frontend/skirmish/wind.md) del juego.

- **Desactivado:** las briznas están quietas.
- **Ondas:** las briznas se inclinan en el sentido del viento, y las rachas recorren la hierba en ondas.
- **Campo** (predeterminado): el viento a ras de suelo. Es más tranquilo al abrigo de colinas, bosques, edificios y muros, y más fuerte en las crestas. Las rachas pasan por zonas, la dirección del viento gira un poco en remolinos y las puntas se agitan.

**Coste:** Ondas, casi nada; Campo, unos 0,14 ms más.

## Densidad de la hierba <!-- #grass-density -->

Con «Hierba»: cuántas briznas crecen en cada unidad cuadrada de suelo, de 0 a 24; predeterminado, 3. **Coste:** pequeño; más briznas significan más que dibujar con la cámara baja.

## Altura de la hierba <!-- #grass-height -->

Con «Hierba»: la altura de las briznas, de 0,2 a 3 veces la habitual; predeterminado, 1.

## Distancia de la hierba <!-- #grass-distance -->

Con «Hierba»: hasta qué distancia de la cámara se dibuja la hierba, de 10 a 250 unidades; predeterminado, 80. **Coste:** cuanto más lejos, más briznas hay que dibujar.

## Relieve del terreno <!-- #terrain-bump-mapping -->

Activado (predeterminado): la textura del suelo muestra pequeños relieves con la luz, como en el original.

> wkbai: de esta página, el suelo del original solo tiene el relieve del terreno. En el original no hay viento.
