---
title: Pestaña Viento y mareas
order: 35
translation-of: b91387bd8501
---

# Viento y mareas <!-- #wind--tides -->

Propio de wkbai: un viento que sopla sobre todo el mapa y el flujo y reflujo del mar, iguales para todos los jugadores. La mitad izquierda de la pestaña fija el viento y las mareas; la derecha enumera lo que hace el viento en la partida.

![La pestaña Viento y mareas con el viento activado](shot:frontend-skirmish-wind)

## Viento <!-- #wind -->

Activado al principio. El viento tiene una dirección y una fuerza, y ambas cambian a lo largo de la partida. Las nubes, la lluvia y la nieve, el humo y las llamas, las olas del mar, la hierba, los estandartes y los árboles se mueven con él. Desactivado: todo se ve como antes, con una brisa ligera y constante, y el viento no cambia nada en la partida.

Los ajustes siguientes aparecen cuando está activado.

## Desde <!-- #from -->

De dónde viene el viento. Un clic pasa a la opción siguiente, dando la vuelta a la rosa de los vientos.

- **Al azar (sobre todo del oeste)** (al principio): se elige de nuevo en cada partida, en algún punto del lado oeste de la rosa de los vientos (del sursureste al nornoroeste), como los vientos del oeste que soplan sobre Europa. Con las estaciones y un [clima](../../../mechanics/climate.md), cada periodo de tiempo trae en cambio su propio viento, casi siempre el que predomina en la latitud del mapa (los alisios, los vientos del oeste o los vientos polares del este) y de vez en cuando de cualquier parte ([viento](../../../mechanics/seasons-weather.md#wind)).
- **Norte**, **Nornoreste**, **Noreste**, **Estenoreste**, **Este** y así sucesivamente por los 16 puntos de la rosa, hasta **Nornoroeste**: desde ese lado toda la partida. El norte es la parte superior del minimapa.

## Intensidad <!-- #strength -->

La fuerza con que sopla el viento. Un clic pasa a la opción siguiente.

- **Según el tiempo** (al principio): la fija el tiempo. En calma con niebla, ligero en una ola de calor, brisa cuando está despejado o nublado, fresco con lluvia, aguanieve, chubascos y sequía, fuerte con lluvia fuerte, y temporal con tormentas, ventiscas y temporales. Un clima lo hace más ventoso o más tranquilo, y los frentes traen rachas. Cuando el tiempo cambia, el viento sube o baja para acompañarlo en unos 40 segundos, y más deprisa si llega una tormenta. Sin las estaciones, la fija el cielo elegido en la [pestaña Estaciones y tiempo](weather.md#clouds).
- **Calma**, **Ligero**, **Brisa**, **Fuerte**, **Temporal**: más o menos esa fuerza toda la partida.

En ambos casos sube y baja un poco sobre la marcha, y hay rachas.

## Cambia de dirección <!-- #changes-direction -->

Activado al principio. El viento cambia de dirección despacio, hasta 35 grados a cada lado de su procedencia, y más deprisa con tormenta. Desactivado: mantiene su dirección toda la partida, salvo que, con un clima, el paso de un frente aún lo desvía unos minutos.

## Efectos en la partida <!-- #effects-on-the-game -->

Activado al principio. Desactivado: el viento solo se ve. Activado, hace lo siguiente:

- **Incendios forestales:** con las [estaciones](weather.md#seasons-and-weather), en una ola de calor o una sequía, el fuego en el campo se declara más a menudo cuando hay viento. Se extiende más deprisa y más lejos, sobre todo a favor del viento, arde con más calor, se consume antes y prende más a menudo en los edificios. Con viento fuerte lanza pavesas muy por delante de las llamas.
- **Sensación térmica:** con las estaciones, el viento acentúa el frío: unos 1,5 grados menos con una brisa débil, 5 con un temporal. Las unidades a la intemperie se congelan antes, sobre todo en una ventisca. Con calor, las refresca un poco.
- **Barcos:** navegan más rápido con el viento a favor y más lento con el viento en contra ([barcos](../../../mechanics/naval.md#sailing-and-the-wind)).

El viento también levanta las olas del mar: más altas y largas cuanto más fuerte sopla y cuanta más agua abierta hay a barlovento, bajas en un lago, ninguna en calma, y siempre avanzan hacia donde sopla el viento. El oleaje rompe en las costas a las que llegan las olas; en una costa resguardada del viento, el agua apenas lame la orilla. Sin el viento, las olas son como en el original.

## Mareas <!-- #ebb-and-tide -->

Activado al principio. El mar abierto baja y sube dos veces por día de juego: más con luna nueva y luna llena (mareas vivas), menos con media luna (mareas muertas). En marea baja, las unidades vadean los bajíos; el agua que sube corta el paso a las que siguen allí; los barcos encallan. Los lagos y los ríos no tienen marea, y la línea de agua del mapa es lo más alto que llega la marea. Funciona con viento o sin él. Consulta [Mareas](../../../mechanics/tides.md). Desactivado: el mar se queda en la línea del mapa.

El movimiento de los árboles y la hierba con el viento es un ajuste gráfico tuyo: Opciones, Terreno y hierba, [Árboles al viento](help:option/windTrees) y [Hierba al viento](help:option/grassWind). El [indicador de viento](../../hud/top-bar.md#wind-gauge) muestra el viento durante la partida.

> wkbai: el juego original no tiene viento ni mareas. Con ambos desactivados, la partida se juega como antes. La campaña no tiene ninguno de los dos.
