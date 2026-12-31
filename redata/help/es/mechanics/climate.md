---
title: El clima del mapa
order: 141
translation-of: 479e6f8bd754
---

# El clima del mapa <!-- #the-maps-climate -->

Con las [estaciones](seasons-weather.md) activadas, un mapa puede tener un clima: cuánto dura cada estación, qué temperatura hace, qué tiempo trae y cómo crecen los ríos. El clima de un mapa depende de dónde está (su [latitud](../ui/editor/latitude.md)) y de lo que hay en él. El ajuste [Clima](../ui/frontend/skirmish/weather.md#climate) de la sala permite elegir otro, o **Clásico**: las cuatro estaciones iguales del propio juego (unos 12, 24, 11 y −3 °C) y su tiempo, como se describe en [estaciones y tiempo](seasons-weather.md).

## Los climas <!-- #the-climates -->

| Clima | El año (primavera / verano / otoño / invierno) | Media en °C | Tiempo |
|---|---|---|---|
| **Oceánico templado** (Gran Bretaña) | a partes iguales | 9 / 16 / 10 / 4 | lluvia y niebla todo el año, pocas tormentas, poca nieve |
| **Continental** | 20 / 30 / 20 / 30 % | 9 / 20 / 8 / −8 | inviernos fríos, secos y nevados; tormentas en verano; crecidas con el deshielo de primavera |
| **Mediterráneo** | 25 / 35 / 20 / 20 % | 15 / 26 / 18 / 10 | veranos secos y calurosos con olas de calor y sequía; inviernos húmedos y suaves, casi sin nieve |
| **Estepa** | 20 / 35 / 20 / 25 % | 10 / 24 / 9 / −6 | seco; veranos calurosos, inviernos fríos y nevados; ríos bajos |
| **Desierto cálido** | 25 / 40 / 20 / 15 % | 24 / 34 / 26 / 16 | despejado, olas de calor y sequía; tormentas escasas y violentas; hasta 48 °C |
| **Oasis fluvial** | como el desierto | como el desierto | como el desierto, más la [crecida anual](#the-annual-flood) del río |
| **Monzónico** | una estación seca (60 %) y una lluviosa (40 %) | 27 / 28 | la estación seca, despejada y calurosa; la lluviosa, lluvia fuerte y tormentas día tras día |
| **Selva tropical** | una estación menos lluviosa (35 %) y una lluviosa (65 %) | 27 / 26 | lluvia, tormentas y niebla todo el año |
| **Subártico** | 15 / 15 / 15 / 55 % | 0 / 13 / 0 / −18 | un largo invierno de nieve y ventiscas; un verano corto y suave |
| **Subártico marítimo** (Islandia, las Feroe, la costa de Noruega) | 20 / 20 / 25 / 35 % | 2 / 10,5 / 5 / 0,5 | veranos frescos; inviernos en torno a 0 °C, con lluvia, aguanieve y nieve por turnos; nublado, húmedo y ventoso todo el año, con más temporales que en ningún otro; el tiempo cambia cada minuto o dos |

**Montañas:** en un mapa de mucho relieve, cualquier clima salvo el monzónico y la selva tropical es además un clima de montaña: el invierno es más largo, hace 2 °C menos, hay más nieve y niebla, y en primavera el deshielo hace crecer más los ríos.

Cuanto más alto está el mapa sobre el nivel del mar, más frío hace (0,65 °C por cada 100 m); cuanto más mar tiene, más suaves son sus estaciones, más niebla hay y más ventoso y cambiante es su tiempo; los bosques traen algo más de lluvia y niebla; la arena y el desierto, menos lluvia. El subártico marítimo ya incluye el mar en sus cifras: el mar no lo hace más suave ni más cambiante.

**El mar a barlovento** también cuenta: el aire que llega a un mapa ha cruzado la tierra o el mar del lado del que sopla el [viento](seasons-weather.md#wind) dominante. A un mapa se le cuenta como mar el mayor de estos dos valores: la parte de mar abierto de todo el mapa o el 60 % del mar de ese lado (cuanto más cerca está una casilla de ese borde, más cuenta). El mar a lo largo del borde de barlovento cuenta mucho más que el mismo mar a sotavento.

**Una corriente cálida** frente a la costa (como la del Golfo), que un mapa puede indicar en su `map.json` ([el formato de mapa](../ui/editor/map-format.md)): el mapa cuenta como costa (al menos un 25 % de mar) al calcular su clima, sus estaciones son más suaves, como si tuviera más mar, y al norte o al sur de los 40° su primavera, su otoño y su invierno son más cálidos: a partir de los 60°, en 1, 1,5 y 3 °C.

## Chubascos, aguanieve y temporales <!-- #showers-sleet-and-gales -->

Todos los climas menos el Clásico tienen tres tipos de tiempo propios:

- **Chubascos:** aguaceros con claros. Una parte de la lluvia de cada clima cae en forma de chubascos (del 30 al 50 %), casi siempre después de la lluvia, cuando el tiempo mejora.
- **Aguanieve:** lluvia y nieve a la vez, cerca de 0 °C.
- **Temporal:** una tormenta seca de viento, más frecuente en los otoños e inviernos del subártico marítimo y del oceánico, y rara en verano.

Lo que hace cada uno en la partida está en [estaciones y tiempo](seasons-weather.md#weather).

## Con qué rapidez cambia el tiempo <!-- #how-fast-the-weather-changes -->

Con un clima, un periodo de tiempo dura lo que uno clásico (del 10 al 35 % de una estación, entre 45 segundos y 10 minutos) multiplicado por el ritmo del clima en esa estación, pero al menos 20 segundos y como máximo 30 minutos. En un mapa con mucho mar, el tiempo cambia hasta un cuarto más rápido. El ajuste [Cambios de tiempo](../ui/frontend/skirmish/weather.md#weather-changes) de la sala vuelve a multiplicarlo.

| Clima | Ritmo (primavera / verano / otoño / invierno) | Viento (primavera / verano / otoño / invierno) | Frentes |
|---|---|---|---|
| **Oceánico templado** | 0,5 / 0,6 / 0,5 / 0,45 | 1,2 / 1 / 1,25 / 1,4 | fuertes |
| **Continental** | 0,9 / 1 / 1 / 2,2 | 1 / 0,85 / 0,95 / 1 | medianos |
| **Mediterráneo** | 0,9 / 1,8 / 0,8 / 0,7 | 1 / 0,9 / 0,95 / 1,1 | medianos |
| **Estepa** | 1 / 1,6 / 1,2 / 2 | 1,2 / 1 / 1,1 / 1,2 | débiles |
| **Desierto cálido** | 2,2 / 2,8 / 2,2 / 2 | 1 / 1 / 0,9 / 0,9 | débiles |
| **Oasis fluvial** | como el desierto | 0,8 | débiles |
| **Monzónico** | seca 1,6, lluviosa 1,2 | seca 0,8, lluviosa 1,2 | débiles |
| **Selva tropical** | menos lluviosa 0,7, lluviosa 0,6 | 0,6 | débiles |
| **Subártico** | 0,8 / 0,8 / 0,8 / 1,6 | 1 / 0,9 / 1,1 / 1,1 | medianos |
| **Subártico marítimo** | 0,3 / 0,35 / 0,3 / 0,25 | 1,5 / 1,25 / 1,6 / 1,8 | los más fuertes |

- **Ritmo** por debajo de 1: periodos más cortos, así que el tiempo cambia más a menudo; por encima de 1: periodos más largos y estables (el sol de un desierto, las heladas de un invierno continental).
- **Viento:** la fuerza del viento propia de cada tipo de tiempo se multiplica por este valor ([viento](seasons-weather.md#wind)); el mar añade hasta un cuarto.
- **Frentes:** hasta qué punto el tiempo avanza en frentes (más abajo).

## El tiempo en frentes <!-- #weather-in-fronts -->

Con un clima, el tiempo siguiente depende del actual. Los tipos de tiempo parecidos se suceden con más frecuencia: las nubes vienen antes y después de casi todo; la lluvia, la lluvia fuerte y los chubascos se siguen unos a otros; una ola de calor da paso a una tormenta o a una sequía; la niebla rara vez se convierte en temporal. A lo largo de una estación, cada tipo de tiempo aparece tantas veces como marca la mezcla del clima.

Además, el tiempo avanza en **frentes**: despejado, se nubla, lluvia, chubascos, otra vez despejado, con más frecuencia que al revés. Una ola de calor acaba en tormenta y luego despeja. Hasta qué punto lo cumple el tiempo depende del clima (la tabla de arriba): sobre todo en el subártico marítimo y junto al océano, y poco en los desiertos y los trópicos. Cuando pasa un frente, el [viento](seasons-weather.md#wind) cambia de dirección y sopla a ráfagas. La lluvia y la nieve se anuncian en el cielo unos minutos antes ([antes de la lluvia](../options/graphics/sky-weather.md#clouds)).

## La estación seca y la lluviosa <!-- #the-dry-and-the-wet-season -->

El clima monzónico y la selva tropical no tienen primavera ni invierno: su año es una **estación seca** y una **estación lluviosa**, y así las llama la [línea meteorológica](../ui/hud/top-bar.md#weather-line).

## Cómo fija el mapa su clima <!-- #how-the-map-sets-its-climate -->

El `map.json` de un mapa puede indicar su clima ([el formato de mapa](../ui/editor/map-format.md)) o dejar que el juego lo calcule (**Según la latitud y el mapa**):

- **La latitud** da la base: selva tropical cerca del ecuador, luego monzónico, desierto, mediterráneo (o estepa en el interior), oceánico (o continental en el interior) y, más allá de los 58° norte o sur: oceánico en una costa sin nieve hasta los 64°, subártico marítimo en una costa más al norte o con algo de nieve, y subártico en el interior o con mucha nieve.
- **Las casillas** deciden entre ellos: mucha arena o mucho desierto dan un desierto; mucha nieve, un clima continental; una tierra seca lejos del mar, una estepa; y una tierra seca con un río que llega de más allá del borde del mapa, un oasis fluvial. En el extremo norte, una costa es un mapa con al menos un 20 % de mar, contando el mar a barlovento (arriba); una corriente cálida siempre lo convierte en costa.

La [sección Clima del editor de mapas](../ui/editor/climate.md) muestra qué dice el mapa y por qué.

## La crecida anual <!-- #the-annual-flood -->

En un oasis fluvial, el río crece cada año desde aguas arriba, hasta 2,5 m entre finales del verano y el otoño, haga el tiempo que haga en el mapa, y luego vuelve a bajar. Cubre las tierras bajas junto al río como lo hace una inundación por lluvia ([inundaciones](seasons-weather.md#floods)). Las tierras de cultivo que cubrió rinden un **25 % más** durante el año siguiente. Los generales IA construyen fuera de las tierras inundables.

## Deshielo y bosques <!-- #snowmelt-and-forests -->

- **Deshielo:** tras un invierno nevado, los ríos crecen en primavera, y más cuanta más nieve haya caído (sobre todo en los climas continental, subártico y de montaña).
- **Los bosques retienen la lluvia:** en un mapa con mucho bosque, las inundaciones suben menos y más despacio, hasta la mitad de altas.

## Los mapas originales <!-- #the-original-maps -->

Los mapas originales tienen latitudes propias de wkbai: las provincias de la campaña, desde 37° N (Samnos) hasta 52° N (Angland), según su lugar en el mapa de campaña; los mapas multijugador, desde 35° N (Batalla de Abbasid) hasta 62° N (Pico nevado), según su nombre y su aspecto. Con el ajuste Clima de la sala en **El del mapa**, se juegan con el clima calculado a partir de esa latitud y de sus casillas (la mayoría son oceánicos templados o mediterráneos). Las carpetas de mapa propias de wkbai sin clima en su `map.json` (del editor de mapas o de las herramientas de mapas) se calculan igual, a partir de su latitud y sus casillas. Otros mapas sin clima, y las partidas guardadas antes de que existieran los climas, conservan las estaciones clásicas.

> wkbai: el juego original no tiene estaciones ni clima. Elige **Clásico** en la sala para tener las estaciones como eran antes de los climas.
