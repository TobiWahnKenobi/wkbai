---
title: Día y noche
order: 130
translation-of: 9f27cdafb18e
---

# Día y noche <!-- #day-and-night -->

> **wkbai.** El día y la noche son propios de wkbai. En el juego original siempre es mediodía. Están desactivados a menos que los actives en la pestaña *Estaciones y tiempo* de la sala ([la pestaña del tiempo](../ui/frontend/skirmish/weather.md)), y la campaña nunca los tiene.

![Un día y una noche: el campo de visión y la jornada de los campesinos](../../img/mechanics/day-night.svg)

## El reloj <!-- #the-clock -->

- **Duración del día:** un día completo con su noche dura de 2 a 240 minutos de tiempo de juego (20 de forma predeterminada).
- **Hora de inicio:** de 0 a 23 (las 8 de la mañana de forma predeterminada). El reloj está parado hasta que el mapa se ha cargado por completo en tu pantalla, tarde lo que tarde, así que una partida nueva empieza a su hora de inicio del día 1; si pides una pausa durante la carga, se mantiene. Una partida guardada continúa a la hora en que se guardó.
- **El sol** sale por el este y se pone por el oeste, a la altura que corresponde a la latitud del mapa: la propia del mapa ([Sol y latitud](../ui/editor/latitude.md)), la de la tabla de wkbai si es un mapa original ([los mapas originales](climate.md#the-original-maps)) y, si no, 47° norte; en la sala puedes fijar otra ([Latitud](../ui/frontend/skirmish/weather.md#latitude)). Sin estaciones, está como en el equinoccio (12 horas de luz). Con estaciones, un día de verano es más largo (unas 16 de las 24 horas) y uno de invierno más corto (unas 8): con un día de 20 minutos, unos 13 y 7 minutos de luz.
- **Las sombras** siguen al sol todo el día. Al oscurecer, brillan ventanas iluminadas en las casas cercanas a la cámara.
- La interfaz muestra la hora del día ([la barra superior](../ui/hud/top-bar.md)).

## Visión nocturna <!-- #night-sight -->

De noche, las unidades ven menos, salvo que el lugar que miran esté iluminado. La regla es la misma para todos los jugadores, incluida la IA.

- **Lejos de la luz**, el campo de visión se reduce al anochecer y vuelve a crecer al amanecer. Hasta dónde baja depende de [la luna](#the-moon): a **0,40** del que tiene de día en una noche sin luz de luna, y hasta **0,70** con luna llena, alta y en un cielo despejado.
- **Las nubes** tapan la luna: con luna llena queda en torno a 0,55 en una noche nublada, y en menos con el cielo cubierto.
- **La niebla, la lluvia y la nieve** lo recortan aún más, tanto de noche como de día ([la visión con mal tiempo](seasons-weather.md#sight-in-bad-weather)), igual que la niebla matinal, la niebla marina y las nubes en las colinas allí donde se posan, si en la sala están activados los [tipos de niebla](seasons-weather.md#the-kinds-of-fog). Nunca baja de 0,3, o de 0,25 dentro de una niebla con los tipos de niebla activados. Si están desactivados, una noche de niebla queda en 0,3 sin luna y en torno a 0,35 con luna llena.
- **Luz:** un objetivo a menos de 20 m de cualquier edificio terminado, o a menos de 40 m de uno en llamas, se ve a la distancia completa.
- **El alcance de los proyectiles** no se acorta: un arquero dispara igual de lejos de noche, pero solo a lo que ve.
- La niebla de guerra de tu pantalla sigue la misma regla ([niebla de guerra](fog-of-war.md)).

## La luna <!-- #the-moon -->

- **Natural** (lo predeterminado): la luna pasa por sus fases en un mes de 29,5 días de juego, a partir de la fase que tenía el primer día de la estación inicial.
- **Una fase fija:** una de las ocho fases durante toda la partida.
- **Su luz** cae sobre el terreno y amplía la [visión nocturna](#night-sight): cuanto más iluminado está su disco y más alta está, más lejos ven todos. Una luna nueva, una luna que no ha salido o ya se ha puesto y una luna tras nubes espesas no dan casi nada.

## Cómo influye la noche en la partida <!-- #what-night-does-to-play -->

- **Los campesinos duermen** bajo techo por la noche si esa opción está activada, y no traen nada hasta el amanecer: consulta [los campesinos de noche y en invierno](peasant-lodging.md).
- **Las incursiones** son más fáciles: los enemigos ven menos lo que se les viene encima, sobre todo en una noche sin luna o con niebla, y los campos de una ciudad dormida están vacíos.
- **La IA** conoce la noche: la IA de wkbai puede reservar sus oleadas para la oscuridad o lanzarlas entonces.

![La misma ciudad a mediodía y a medianoche con luna llena](shot:mech-night-town)
