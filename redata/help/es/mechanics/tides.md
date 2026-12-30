---
title: Mareas
order: 106
translation-of: 3d4056041a30
---

# Mareas <!-- #ebb-and-tide -->

Con las [mareas](../ui/frontend/skirmish/wind.md#ebb-and-tide) de la sala activadas (lo están al principio), el mar abierto baja y sube dos veces por día de juego, igual para todos los jugadores. El agua del mapa, tal como la dibujó su autor, es lo más alto que llega nunca la marea: solo baja por debajo de ella, así que la tierra, los edificios y los puertos de la orilla no se inundan nunca.

## El día y el mes de la marea <!-- #the-tides-day-and-month -->

- **Dos pleamares y dos bajamares por día de juego.** Con el día de 20 minutos, hay una pleamar cada 10 minutos más o menos. La luna sale cada día un poco más tarde, y las pleamares se retrasan un poco con ella.
- **Mareas vivas y muertas:** con luna nueva y luna llena, la marea es máxima (mareas vivas): desde la línea del agua del mapa hasta toda la amplitud. Con las medias lunas es mínima (mareas muertas): más o menos un tercio de la amplitud (37 %), así que incluso su pleamar se queda un poco por debajo de la línea.
- La [línea meteorológica](../ui/hud/top-bar.md#weather-line) muestra la marea, por ejemplo «Sube la marea, pleamar en 1,5 h (marea viva)» (horas de juego).

## Dónde hay marea <!-- #where-the-tide-runs -->

- **Solo el mar abierto** tiene marea: el mar que llega al borde del mapa. Los lagos, los ríos y las aguas cerradas no la tienen. En la desembocadura de un río, la marea se apaga a lo largo de unas pocas casillas, para que el agua no forme un escalón.
- **La amplitud** (de la pleamar a la bajamar en mareas vivas) es de unos 1,5 m en una costa abierta. Las plataformas poco profundas y las bahías tienen más, hasta 3 m; un mar casi rodeado de tierra tiene menos, hasta un cuarto de metro.
- Un mapa puede fijar sus propias amplitudes y la hora de su pleamar para cada zona del mar ([el panel de mareas del editor](../ui/editor/tides.md)).
- La marea termina en el borde del mapa: el mar que se dibuja más allá se queda en la línea del mapa.

## Bajíos y pasos <!-- #flats-and-crossings -->

- Las unidades vadean el agua del mar hasta 1,5 m de profundidad, como hacen en los vados. Con la marea baja quedan al descubierto los bajíos y los bancos de arena de la costa: las unidades andan por ellos, y sus rutas los cruzan cuando así se acorta el camino.
- Con la marea alta, los bajíos vuelven a ser mar. Mientras la marea sube, las rutas los evitan; mientras baja, los aprovechan.

## Aislados por la marea <!-- #cut-off-by-the-flood -->

Una unidad que sigue en los bajíos cuando vuelve el agua y pasa de 1 m (los no muertos, 0,5 m) está en aguas profundas. Pierde un 5 % de sus puntos de vida por segundo (los no muertos, un 10 %; las máquinas de asedio se hunden) y nada hasta la tierra más cercana donde pueda estar de pie, como en una [inundación](seasons-weather.md). Retira tus unidades antes de que cambie la marea.

## Barcos encallados <!-- #boats-aground -->

Un barco necesita 0,8 m de agua. Donde la marea que baja deja menos, encalla: no puede moverse hasta que vuelve el agua (a 0,9 m), y mientras tanto es un blanco fácil. Las rutas de los barcos evitan el agua demasiado poco profunda. Un puerto en aguas poco profundas puede quedar durante un rato fuera del alcance de los barcos con la marea baja ([barcos](naval.md)).

## Los generales IA <!-- #the-ai-generals -->

La IA conoce la marea: saca a sus unidades de los bajíos antes de que vuelva el agua, retrasa un ataque a través de ellos hasta que la marea baje (4 minutos como máximo) y solo desembarca tropas donde el agua seguirá siendo lo bastante profunda.

## Qué aspecto tiene <!-- #how-it-looks -->

- La superficie del mar baja con la marea y deja ver el fondo y los bajíos.
- El suelo que el agua ha dejado al descubierto está oscuro y mojado, con charcos en las hondonadas y un brillo de cielo y sol; la franja justo por encima del agua que baja es la más mojada.
- Cuando hay nieve, llega hasta el agua según esté la marea: los bajíos que deja la bajamar están blancos como la tierra, no oscuros.

> wkbai: el juego original no tiene mareas. Con las mareas desactivadas, o en un mapa sin mar abierto, el mar se queda en la línea del mapa. Las partidas guardadas y las grabaciones conservan los ajustes de las mareas; el nivel del agua sale del reloj de la partida, así que todos los equipos ven la misma marea.
