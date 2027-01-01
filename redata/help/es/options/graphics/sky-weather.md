---
title: Cielo y tiempo
order: 20
translation-of: 033994b517e1
---

# Cielo y tiempo <!-- #sky-and-weather -->

El cielo y sus nubes, y qué parte del tiempo se dibuja. El tiempo que hace en una partida, y si sus nubes son apacibles o de tormenta, se elige en la [pestaña Estaciones y tiempo](../../ui/frontend/skirmish/weather.md) de la sala; esta página solo decide su aspecto.

![Gráficos > Cielo y tiempo](shot:options-sky)

## Cielo <!-- #sky -->

Activado (predeterminado): se dibuja el cielo. Desactivado: no se dibuja ningún cielo detrás del paisaje, y «Modelo del cielo» aparece en gris.

## Modelo del cielo <!-- #sky-model -->

Cómo se dibuja el cielo detrás de las nubes volumétricas:

- **Normal:** el cielo pintado del original.
- **Físico** (predeterminado): un cielo calculado a partir de la posición del sol: el azul en lo alto (azul claro a mediodía), la bruma del horizonte con los colores del propio cielo, más cálida hacia un sol bajo, y la sombra de la Tierra, que sube tras la puesta de sol. Al amanecer y al anochecer, el cielo pasa del amarillo del sol al turquesa y al azul, y en el lado opuesto al sol sube la banda oscura de la sombra de la Tierra con una banda rosada encima. Cerca del horizonte, el sol y la luna se ven hasta la mitad más anchos.

Necesita «Cielo» activado y «Nubes» en Volumétricas. **Coste:** prácticamente ninguno.

## Sombras de las nubes <!-- #cloud-shadows -->

Activado (predeterminado): las sombras de las nubes pasan sobre la tierra. Desactivado: no hay sombras de nubes, y los ajustes de nubes de abajo aparecen en gris.

## Nubes <!-- #clouds -->

Cómo están hechas las nubes. Necesita «Sombras de las nubes».

- **Original:** las sombras de nubes del original, un dibujo que se desliza por el suelo.
- **Sombras móviles:** un campo de nubes que se mueve con el viento; sus sombras caen donde las pone el sol.
- **Rayos de luz:** lo mismo, con rayos de sol que atraviesan el aire entre las sombras.
- **Volumétricas** (predeterminado): además, nubes de verdad en el cielo, iluminadas en toda su profundidad, con los bordes claros hacia el sol. De cerca, sus bordes se ven blandos; de lejos, más firmes. El cielo tiene varias clases de nubes según la zona: largas calles de nubes alineadas con el viento (tal como soplaba al empezar la partida), bandadas de copos pequeños, cúmulos redondos y moles enormes de más de un kilómetro de ancho. Se forman, se desplazan y cambian con el tiempo. Su parte inferior es más o menos gris según cuánta nube tenga encima: una capa fina se mantiene blanca hasta la base, una nube alta se vuelve gris por debajo y una nube de lluvia profunda, oscura. Con aire húmedo las nubes crecen más; con aire seco se quedan más planas.

**Bancos y claros:** los tres últimos tipos no reparten las nubes por igual hasta el horizonte. Bancos más densos y claros más abiertos, de unos kilómetros de ancho, se desplazan con las nubes, y las sombras sobre el terreno los siguen. La intensidad del efecto cambia de un periodo de tiempo a otro: un día nublado es casi uniforme y el siguiente se rompe en bancos. Con chubascos y vendavales el cielo siempre está roto. La lluvia, la nieve y el aguanieve mantienen el cielo cerrado, con claros tenues como mucho cuando las nubes son más finas; la niebla conserva su capa uniforme, y la tormenta, sus propias torres. Es solo el aspecto: no cambia nada del tiempo en sí.

**Según el tiempo, la hora y el viento:** con las estaciones y el tiempo de la partida activados, los cúmulos están bajos en una mañana húmeda y suben a medida que el día se calienta. Son más planos antes del amanecer y más altos a media tarde, sobre todo en verano. Las capas cerradas de la lluvia y la nieve apenas siguen este ritmo, y las nubes de tormenta, nada. Los chubascos traen cúmulos altos de base oscura con cielo azul entre ellos; el aguanieve, una capa baja y húmeda, más oscura que la de la nieve; y el vendaval, nubes bajas y desgarradas bajo estrías altas. Las nubes bajas se inclinan con el viento, más cuanto más fuerte sopla; los velos altos se desplazan más deprisa y un poco a la derecha del viento de abajo. También esto es solo el aspecto.

**Antes de la lluvia y después:** en una partida con un [clima](../../mechanics/climate.md), el cielo muestra lo que viene. Durante los últimos dos minutos y medio antes de la lluvia, el aguanieve o la nieve, unos velos altos se espesan en el cielo; después se cierra debajo una capa gris que va bajando, y el sol es solo un disco pálido a través de ella. Antes de un vendaval o de una tormenta solo llegan los velos. Esta señal no aparece mientras ya llueve, nieva, hay tormenta o niebla, ni con el tiempo clásico. Durante unos tres minutos después de que la lluvia, la nieve o una tormenta den paso a un tiempo más seco, los cúmulos son más altos. También esto es solo el aspecto.

**Atardecer y amanecer:** con el [modelo del cielo Físico](#sky-model), mientras el sol está unos grados por encima del horizonte o justo por debajo, las crestas de las nubes y los flancos que miran al sol se encienden en dorado, naranja y después rojo a medida que baja, sobre cuerpos de un gris violeta; las nubes alejadas del sol toman un matiz rosado, los velos altos son los últimos en encenderse y la parte baja del cielo se vuelve naranja en todo el horizonte. Con tormenta, lluvia o nieve, o con el cielo cubierto del todo, hay poco o nada de esto: el anochecer se queda en un gris azulado de pizarra.

**Coste:** las tres primeras no cuestan casi nada (unos 0,1 ms). Lo que cuesta Volumétricas depende de la [calidad de las nubes](#cloud-quality).

## Calidad de las nubes <!-- #cloud-quality -->

Con las nubes volumétricas: la finura con que se calculan las nubes.

- **Bajo:** a un cuarto del tamaño de la pantalla, con el mínimo de pasos.
- **Medio** (predeterminado): a la mitad del tamaño.
- **Alto:** a tamaño completo, con más pasos.
- **Ultra:** a tamaño completo, con el máximo de pasos y una luz más fina.

Bajo y Medio se amplían con suavidad al tamaño de la pantalla, sin bordes pixelados.

En Alto y Ultra, la sombra de una nube sobre el terreno tiene la forma de la propia nube. En Bajo y Medio solo depende de cuánta nube haya encima.

Con el [Dibujo más rápido de las nubes](#faster-cloud-drawing), Alto y Ultra calculan de nuevo en cada fotograma una cuarta parte de los píxeles de las nubes y toman los demás de los fotogramas anteriores, desplazados con la cámara y el viento. Así tardan alrededor de un tercio de lo que costaría calcularlos todos. En un giro muy rápido, los bordes suaves de las nubes pequeñas pueden mostrar por un momento un dibujo tenue.

**Coste:** uno de los ajustes gráficos más pesados. Con muchas nubes a la vista, el cielo y sus nubes tardan alrededor de 1 ms por fotograma en Bajo, 3 ms en Alto y 4 ms en Ultra (hasta 6,5 ms cuando el cielo llena la imagen), medido a 1280 x 720 con una Radeon RX 6900 XT; Medio queda entre Bajo y Alto. Una imagen más grande cuesta más. El cielo oculto tras la tierra o por debajo del horizonte no cuesta tiempo.

## Detalle de las nubes <!-- #cloud-detail -->

Con las nubes volumétricas: lo detalladas que son las formas de las nubes.

En todos los niveles, la superficie de las nubes se abomba y se hunde, con pliegues más oscuros entre ellos.

- **Bajo:** una densidad uniforme en toda la capa de nubes.
- **Medio** (predeterminado): nubes gruesas y finas; un manto de nubes con partes más densas y más tenues.
- **Alto:** también nubes de tormenta en forma de torres bajo anchos yunques.
- **Muy alto:** también abultamientos que se dan sombra unos a otros, más pasos a través de la nube y luz reflejada hacia arriba por el suelo.
- **Ultra:** también la luz que se dispersa muchas veces dentro de la nube, según lo densa que sea en cada punto: el centro grueso de las nubes, un poco más claro y suave.

**Coste:** los niveles más altos añaden lecturas de textura por cada píxel de cielo, y Muy alto y Ultra dan una cuarta parte más de pasos a través de las nubes. Ultra no cuesta prácticamente más que Muy alto.

A partir de Alto, una nube de tormenta tiene un centro alto que baja hacia hombros más bajos, con cúpulas y salientes en los costados, y un yunque de fibras peinadas por el viento con bolsas que cuelgan debajo. Sus nubes en torre tienen vida propia: cuando llega la tormenta, una nube baja se dispara hacia arriba en unos 12 segundos, su cabeza se hincha más que el tallo y en lo alto se extiende un yunque. Cuando ha pasado, se deshacen en unos 15 segundos: el yunque se aclara, la torre se hunde y se ensancha, se abren huecos y los bordes se deshilachan en jirones. Sus sombras en el suelo las siguen. Todo esto va con el tiempo del juego, así que se detiene mientras la partida está en pausa.

> wkbai: antes de esta versión, Ultra era lo que ahora es Muy alto.

## Nubes en dos niveles <!-- #two-levels-of-cloud -->

Con las nubes volumétricas. Activado: bandadas de nubes pequeñas flotan más arriba que la base plana de los grandes cúmulos, de modo que las nubes bajas están a dos alturas. Una capa cerrada y una tormenta siguen siendo de una pieza. Desactivado: todas las nubes bajas tienen la base a la misma altura. Los [niveles de calidad](quality.md) lo activan a partir de Muy alto; puedes cambiarlo sin perder tu nivel. **Coste:** entre 0,1 y 0,3 ms, más o menos.

## Dibujo más rápido de las nubes <!-- #faster-cloud-drawing -->

Con las nubes volumétricas, la [calidad de las nubes](#cloud-quality) en Alto o Ultra y las [sombras de las nubes](#cloud-shadows) activadas; en gris en los demás casos. Activado (predeterminado): cada fotograma dibuja de nuevo una cuarta parte de los píxeles de las nubes y toma los demás de los fotogramas anteriores. Desactivado: cada fotograma los dibuja todos de nuevo. Desactívalo si las nubes dejan rastros o parpadean, por ejemplo en giros muy rápidos. Ningún nivel de calidad lo cambia, y puedes cambiarlo sin perder tu nivel. **Coste:** con muchas nubes a la vista, el cielo y sus nubes tardan alrededor de 3 ms por fotograma en Alto y 4 ms en Ultra si está activado, y unos 7,6 y 11,2 ms si está desactivado (1280 x 720, Radeon RX 6900 XT).

## Nubes desde arriba <!-- #clouds-from-above -->

Con las nubes volumétricas; desactivado de forma predeterminada, y ningún nivel de calidad lo cambia. Desactivado: las nubes se desvanecen cuando la cámara sube a través de ellas, y el terreno queda despejado para jugar. Activado: con la cámara por encima de las nubes, las ves desde arriba, extendidas sobre el terreno, con las colinas delante de ellas. Está pensado para capturas de pantalla y películas, porque las nubes tapan el terreno y todo lo que hay en él. **Coste:** entre 5 y 8,5 ms por fotograma, más o menos, mientras la cámara está por encima de las nubes, y nada mientras está por debajo.

## Efectos del tiempo y las estaciones <!-- #weather-and-season-effects -->

Qué parte del tiempo se dibuja, cuando la partida tiene [estaciones y tiempo](../../ui/frontend/skirmish/weather.md#seasons-and-weather):

- **Bajo:** un tercio de la lluvia y la nieve.
- **Medio:** dos tercios; nieve sobre los tejados y los modelos, modelos mojados más oscuros.
- **Alto** (predeterminado): toda; huellas en la nieve y el barro.
- **Ultra:** la mitad más de lluvia y nieve, y más huellas, que duran más tiempo.

Las inundaciones, la nieve y el hielo del suelo y la luz del día y de la noche se dibujan en todos los niveles: son parte del juego, no un adorno. **Coste:** sobre todo para el procesador, con lluvia o nieve fuertes.

## Calidad de la nieve <!-- #snow-quality -->

El aspecto de la nieve del suelo:

- **Bajo:** simples manchas blancas.
- **Medio** (predeterminado): manchas más suaves que siguen cubriendo el suelo hasta muy lejos, más azuladas donde la nieve es fina.
- **Alto:** también los destellos del sol en la nieve.
- **Ultra:** además, en los edificios, los árboles y las unidades la nieve se posa según el relieve de sus superficies: sobre los ladrillos y las piedras, en las crestas de la corteza y en las hojas vueltas hacia arriba; y cuando aumenta, rellena los huecos de todo lo que mira hacia arriba.

**Coste:** muy pequeño hasta Alto; Ultra cuesta un poco más en los modelos nevados (unas cuantas lecturas de textura más por píxel).

## Calidad del hielo <!-- #ice-quality -->

El aspecto del agua helada:

- **Bajo:** un simple gris azulado.
- **Medio** (predeterminado): iluminado, refleja el cielo, con grietas.
- **Alto:** también un brillo pulido, escarcha reluciente y burbujas atrapadas en el hielo.

En Medio y Alto, el hielo es de un blanco grisáceo pálido, iluminado como la tierra abierta que lo rodea. Cuando hay nieve, una capa fina cubre el hielo, con ventisqueros más anchos, y el hielo poco profundo de las orillas queda bajo la nieve.

Los agujeros que la artillería abre en el hielo ([romper el hielo](../../mechanics/seasons-weather.md#breaking-the-ice)) se ven en todos los niveles como placas rotas y témpanos, con iluminación plana en Bajo.

**Coste:** muy pequeño.

## Superficies mojadas con la lluvia <!-- #wet-surfaces-in-rain -->

Lo mojada que se ve la tierra y todo lo que hay en ella, mientras llueve y hasta que se seca:

- **Desactivado:** el suelo y los modelos mojados solo se oscurecen.
- **Bajo:** también brillan: el suelo, los edificios, las unidades y las briznas de hierba reflejan el cielo y el sol.
- **Alto** (predeterminado): también charcos en el suelo más llano, donde las gotas de lluvia forman ondas.

## Arcoíris <!-- #rainbows -->

Activado (predeterminado): puede aparecer un arcoíris en el lado opuesto al sol cuando este está bajo y brilla mientras llueve o acaba de llover.

## Aire tembloroso en las olas de calor <!-- #heat-shimmer-in-a-heatwave -->

Activado (predeterminado): en una ola de calor, el aire tiembla muy ligeramente en la distancia durante el día.

> wkbai: el original tiene un cielo pintado y una sombra de nubes que se desliza, y el nivel Original los conserva. Todo lo demás de esta página es propio de wkbai.
