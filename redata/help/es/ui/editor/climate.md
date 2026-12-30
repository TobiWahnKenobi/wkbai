---
title: Clima
order: 86
translation-of: 1c3dbbbc16d1
---

# Clima <!-- #climate -->

La sección **Clima** fija el [clima](../../mechanics/climate.md) del mapa: la duración, las temperaturas y el tiempo de las estaciones, y cómo crecen sus ríos, en las partidas con estaciones. Aparece en todos los modos del [editor de mapas](index.md), debajo de [Sol y latitud](latitude.md); haz clic en su título para abrirla. En la sala se puede elegir otro clima para una partida ([Clima](../frontend/skirmish/weather.md#climate)).

## Clase <!-- #class -->

- **Según la latitud y el mapa:** el juego calcula el clima a partir de la latitud y de las casillas del mapa cada vez que se juega, así que tiene en cuenta tus cambios.
- **Clásico (las estaciones del propio juego):** cuatro estaciones de igual duración, a unos 12, 24, 11 y −3 °C, y el tiempo propio del juego, como en el original. En el mapa guardado sigue siendo Clásico.
- **Uno de los diez climas** (de Oceánico templado a Subártico, además de Subártico marítimo): ese clima, diga lo que diga el mapa.

**Según el mapa** indica el clima que resulta de la latitud y de las casillas, y por qué: por ejemplo, «Según el mapa: Mediterráneo (38,0 N: 31 % de mar, 4 % de bosque, 6 % de desierto, 0 % de nieve, desnivel de 45 m)», con «, de montaña» después del clima en un mapa de mucho relieve y «un río que viene de fuera» si alguno entra por el borde.

## Volver a medir <!-- #measure-again -->

Vuelve a medir las casillas del mapa (el mar, el agua, el bosque, la arena y la nieve, la altura y las pendientes, si entra un río por el borde) después de que las hayas cambiado, y actualiza lo que dice el mapa.

## El año <!-- #the-year -->

Una barra que representa el año: qué parte ocupa cada estación y su temperatura media. El clima monzónico y la selva tropical muestran una estación seca y otra húmeda.

## El gráfico <!-- #the-chart -->

El año en un gráfico: en **naranja**, la temperatura media; en **azul**, lo húmeda que es cada estación; y en **cian**, la [crecida anual](../../mechanics/climate.md#the-annual-flood), si el clima la tiene. Las líneas marcan el pleno verano y el pleno invierno.

## Crecidas, deshielo y bosque <!-- #floods-snowmelt-and-forest -->

Debajo del gráfico se explica cómo influye el clima en el agua:

- **La crecida anual** (en un oasis fluvial): cuánto sube el río cada año desde aguas arriba, y que las tierras de cultivo que cubre rinden un 25 % más durante un año.
- **Deshielo:** cuánto crecen las aguas en primavera tras un invierno con mucha nieve.
- **El bosque** retiene la lluvia: cuánto más bajas y lentas son las crecidas.

## Guardar <!-- #saving -->

[Guardar](saving.md#save-map) escribe el clima en el archivo `map.json` del mapa, como `environment.climate` ([el formato de mapas de wkbai](map-format.md)): Clásico como `classic` y **Según la latitud y el mapa** como `auto`. Una carpeta de mapa sin esa clave también se juega como `auto`.

En un mapa original, el editor toma la latitud de la tabla de mapas originales de wkbai ([los mapas originales](../../mechanics/climate.md#the-original-maps)).

> wkbai: el juego original no tiene climas.
