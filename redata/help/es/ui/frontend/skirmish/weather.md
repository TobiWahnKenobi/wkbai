---
title: Pestaña Estaciones y tiempo
order: 30
translation-of: 80b6e5be6239
---

# Pestaña Estaciones y tiempo <!-- #seasons--weather-tab -->

Propio de wkbai: un día que transcurre, estaciones que cambian y un tiempo que influye. Al principio está todo desactivado, así que una partida se juega como en el original hasta que lo actives. La mitad izquierda fija el día y las estaciones; la derecha, el tiempo de cada estación.

![La pestaña Estaciones y tiempo con ambas opciones activadas](shot:frontend-skirmish-weather)

## Día y noche <!-- #day-and-night -->

Activado: el sol cruza el cielo y sus sombras lo siguen; de noche está oscuro. Por la noche, el campo de visión se reduce y la niebla de guerra se cierra, salvo cerca de edificios iluminados y fuegos. Los ajustes siguientes aparecen cuando está activado.

## Día (min) <!-- #day-min -->

Cuánto dura un día completo con su noche, en minutos de juego: de 2 a 240, al principio 20.

## Hora de inicio <!-- #start-hour -->

La hora a la que empieza la partida, de 0 a 23; al principio, las 8 de la mañana. El reloj espera a que el mapa se haya cargado en la pantalla de todos los jugadores, así que una carga larga no te cuesta la mañana.

## Luna <!-- #moon -->

La fase de la luna, que determina lo claras que son las noches, a qué distancia ven en ellas las unidades ([visión nocturna](../../../mechanics/day-night.md#night-sight)) y cuánta sombra proyecta la luz de la luna. **Natural** (al principio) empieza con la luna tal como estaba en el año 1000 el primer día de la estación inicial y la deja crecer y menguar día a día; las otras ocho opciones (de Luna nueva a Luna menguante) mantienen una misma fase toda la partida. Un clic pasa a la siguiente.

## Estaciones y tiempo <!-- #seasons-and-weather -->

Activado: el año pasa por la primavera, el verano, el otoño y el invierno, con sus temperaturas y su tiempo: lluvia, tormentas, niebla, nieve, olas de calor y sequías. El tiempo tiene efectos en la partida:

- Las unidades a la intemperie sufren con el frío (marchar por la nieve es peor) y pueden morir de sed con mucho calor. Están a salvo en las aldeas y casas señoriales propias o aliadas.
- La niebla, la lluvia y la nieve acortan el campo de visión de todos, de día y de noche.
- El suelo mojado o nevado frena a las unidades.
- Los rayos alcanzan a las unidades e incendian edificios. La lluvia apaga los edificios en llamas, y la nieve en un tejado frena el fuego.
- Los ríos crecen en primavera y se hielan bajo cero en invierno; las crecidas dañan edificios y ahogan a las unidades en aguas profundas.

Las reglas están en [estaciones y tiempo](help:mechanic/seasons-weather). El viento tiene su propia pestaña ([Viento y mareas](wind.md)).

## Estación (min) <!-- #season-min -->

Cuánto dura cada estación, en minutos: hasta 600, al principio 30. Con Día y noche activado, una estación dura al menos un día.

## Primera estación <!-- #first-season -->

La estación en la que empieza la partida: **Primavera** (al principio), **Verano**, **Otoño** o **Invierno**.

## Temperatura <!-- #temperature -->

La escala en que se muestran las temperaturas durante la partida: **Celsius** (al principio), **Fahrenheit** o **Kelvin**.

## Cambios de tiempo <!-- #weather-changes -->

Cada cuánto cambia el tiempo:

- **Frecuente:** un tiempo nuevo cada 1 a 4 minutos.
- **Normal:** cada 3 a 10 minutos.
- **Poco frecuente:** cada 8 a 20 minutos.
- **Al azar** (al principio): cada tiempo dura del 10 al 35 % de una estación, entre 45 segundos y 10 minutos.
- **Personalizado:** tú fijas el plazo más corto y el más largo entre cambios, **Mín. (min)** y **Máx. (min)**, de 1 a 120 minutos cada uno (al principio 3 y 10). El más corto no puede superar al más largo. Con Personalizado también eliges qué tipos de tiempo pueden darse (más abajo).

Con un [clima](#climate) distinto de Clásico, el clima marca el ritmo ([con qué rapidez cambia el tiempo](../../../mechanics/climate.md#how-fast-the-weather-changes)) y este ajuste lo modifica: **Frecuente** hace que cada periodo dure 0,4 veces lo normal y **Poco frecuente**, el doble; **Normal** y **Al azar** mantienen el ritmo del propio clima. **Personalizado** mantiene sus propios minutos.

## Tiempo que puede hacer <!-- #weather-that-may-come -->

Solo con Personalizado: un interruptor para cada uno de los diez tipos de tiempo (Despejado, Nublado, Lluvia, Lluvia fuerte, Tormenta, Niebla, Nieve, Ventisca, Ola de calor, Sequía). Los tipos de tiempo propios de los climas dependen de estos: Chubascos, de Lluvia; Aguanieve, de Nieve; Temporal, de Tormenta. Las estaciones siguen decidiendo cuándo puede darse cada uno: nieve solo en invierno, olas de calor solo en verano, etcétera. Una estación en la que no pueda darse ninguno de los elegidos queda despejada, y la pestaña indica cuál es.

## Nubes <!-- #clouds -->

Con las estaciones desactivadas: las nubes del cielo, que se quedan como las elijas toda la partida. **Según la nubosidad** (al principio) muestra nubes de buen tiempo en la parte del cielo que indique **Nubosidad**; las demás opciones muestran el cielo de un tiempo concreto (Despejado, Nublado, Lluvia, etcétera). Es solo el aspecto del cielo; la lluvia, la nieve y sus efectos vienen únicamente con las estaciones.

## Nubosidad <!-- #cover -->

Con Nubes en Según la nubosidad: qué parte del cielo está cubierta, del 0 al 100 %, al principio el 45 %.

## Clima <!-- #climate -->

Con las estaciones activadas. El clima que siguen las estaciones: su duración, sus temperaturas y su tiempo ([el clima del mapa](../../../mechanics/climate.md)). Un clic pasa a la opción siguiente.

- **El del mapa** (al principio): el clima que indica el mapa; en un mapa original, o en una carpeta de mapa propia de wkbai sin clima, el que se calcula a partir de su latitud y sus casillas; cualquier otro mapa sin clima usa Clásico.
- **Según la latitud y el mapa:** calculado a partir de la latitud y las casillas del mapa, en cualquier mapa.
- **Clásico (el propio del juego):** cuatro estaciones iguales y el tiempo descrito en esta página.
- **Oceánico templado**, **Continental**, **Mediterráneo**, **Estepa**, **Desierto cálido**, **Oasis fluvial (crecida anual)**, **Monzónico (seco y húmedo)**, **Selva tropical**, **Subártico**, **Subártico marítimo:** ese clima, en cualquier mapa.

## Latitud <!-- #latitude -->

Con las estaciones activadas. A qué distancia al norte o al sur está el mapa, lo que determina el recorrido del sol, la duración de los días y, con un clima calculado, el clima. **La del mapa** (al principio): la latitud propia del mapa ([Sol y latitud](../../editor/latitude.md)). **−** y **+** fijan una de 75 S a 75 N, en pasos de 1 grado, o de 10 si mantienes Mayús; por debajo de 75 S vuelve a la del mapa.

## El tiempo de cada estación <!-- #each-seasons-weather -->

Con las estaciones activadas, un botón por estación: lo inclemente que es su tiempo.

- **Suave:** estaciones más templadas, pocas tormentas.
- **Normal.**
- **Inclemente:** inviernos más fríos, veranos más calurosos, más tormentas, crecidas y sequías.
- **Al azar** (al principio): se elige de nuevo cada año.

Bajo cada estación, la pestaña enumera lo que trae: en invierno, nieve, ventiscas y heladas; en primavera, lluvia, tormentas y crecida de los ríos; en verano, olas de calor, sequías y tormentas; en otoño, lluvia, lluvia fuerte y niebla. Con un clima, las estaciones traen en su lugar el tiempo de ese clima.

## Los campesinos duermen de noche <!-- #peasants-sleep-at-night -->

Con Día y noche activado; activado al principio. Por la noche, los campesinos se van a sus casas, aldeas, casas señoriales y castillos, y vuelven a salir por la mañana. Un enemigo cerca de un edificio despierta a los que duermen dentro, pero nadie trabaja antes del amanecer ([los campesinos de noche](../../../mechanics/peasant-lodging.md#woken-by-the-enemy)).

## Granjeros en casa en invierno <!-- #farmers-winter-indoors -->

Con las estaciones activadas; activado al principio. Los granjeros pasan el invierno a cubierto, cuando no crece nada.

## Corriente de los ríos <!-- #river-currents -->

Con las estaciones activadas; activado al principio. El agua en movimiento arrastra río abajo a las unidades que hay en ella y, donde es profunda o rápida, las hiere. Las unidades nadan hacia la orilla. La lluvia y las crecidas aceleran el agua. Consulta [agua, corrientes y natación](help:mechanic/river-currents).

## Tipos de niebla <!-- #kinds-of-fog -->

Junto al interruptor Estaciones y tiempo, con las estaciones activadas; desactivado al principio. Desactivado: hay un solo tipo de niebla, el tiempo Niebla, siempre igual de densa y la misma en todo el mapa. Activado: ese tiempo va de la bruma ligera a la niebla densa, y llegan tres nieblas que solo cubren algunos lugares: niebla matinal en los valles, niebla marina en las costas y nubes en las cimas de los montes. Acortan el campo de visión allí donde están. La niebla matinal necesita además Día y noche. Las tres llegan aunque Niebla esté desactivado en [Tiempo que puede hacer](#weather-that-may-come), que se refiere solo al tiempo Niebla. En multijugador, la elección del anfitrión vale para todos. Consulta [los tipos de niebla](../../../mechanics/seasons-weather.md#the-kinds-of-fog).

## Modo trucos <!-- #cheat-mode -->

Solo en escaramuza, nunca en multijugador; desactivado al principio. Activado: **F9** abre durante la partida un panel para poner a voluntad la hora del día, la estación y el tiempo. También activa las demás [teclas de trucos](help:key/serverWindow).

> wkbai: nada de esto está en el juego original, donde la luz y el tiempo no cambian nunca. Con todo esto desactivado, wkbai se juega como el original.
