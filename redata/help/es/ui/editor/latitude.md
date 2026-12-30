---
title: Sol y latitud
order: 85
translation-of: a8c1599f2a59
---

# Sol y latitud <!-- #sun-and-latitude -->

La sección **Sol y latitud** fija a qué distancia del ecuador, al norte o al sur, está tu mapa. Aparece en todos los modos del [editor de mapas](index.md), encima del nombre del mapa.

La latitud determina el recorrido del sol y la duración del día según la estación, en las partidas con [día y noche](../../mechanics/day-night.md) o con [estaciones](../../mechanics/seasons-weather.md). Cuanto más lejos del ecuador, más bajo está el sol y más largos son los días de verano y las noches de invierno. También determina la altura del polo en el cielo nocturno y el [clima](climate.md) que se calcula para el mapa.

## La latitud <!-- #the-latitude -->

- **Latitud:** el control deslizante, de 75° S a 75° N.
- **Britania:** la fija en 53° N. Un mapa sin latitud propia se abre con la de Britania; un mapa original, con la que le da la tabla de wkbai ([los mapas originales](../../mechanics/climate.md#the-original-maps)).
- **Como…:** una lista de lugares de los que partir: el Ecuador, el Sáhara, Roma, Europa central, Londres, Edimburgo, Oslo y el Círculo polar ártico.

Al sur del ecuador, el verano del juego sigue siendo la estación de los días largos; el sol de mediodía queda entonces al norte.

## Los tres días <!-- #the-three-days -->

Un dibujo muestra la altura del sol sobre el horizonte durante 24 horas en pleno verano, en el equinoccio y en pleno invierno. Debajo, para cada uno de esos días:

- **la duración del día,** o **sol de medianoche** si el sol no se pone, o **noche polar** si no sale;
- **la altura del sol a mediodía.**

La última línea traduce las horas al reloj del juego: cuántos minutos de luz tiene un día de juego en pleno verano y en pleno invierno.

| Latitud | Día de pleno verano | Día de pleno invierno | Sol a mediodía en pleno verano |
|---|---|---|---|
| 0° (el ecuador) | 12 h | 12 h | 67° |
| 47° N (Europa central) | 15,7 h | 8,3 h | 66° |
| 53° N (Britania) | 16,7 h | 7,3 h | 60° |
| 70° N | sol de medianoche | noche polar | 43° |

Con un día de juego de 20 minutos a 53° N, son unos 14 minutos de luz en pleno verano y 6 en pleno invierno.

## Previsualizar el día aquí <!-- #preview-the-day-here -->

**Previsualizar el día aquí** activa el día y la noche y las estaciones, con tiempo despejado, para que veas el sol sobre tu mapa. Con ella aparecen dos controles:

- **Estación:** primavera, verano (pleno verano), otoño o invierno (pleno invierno).
- **Hora:** la hora del día, de 0 a 24 h.

El reloj sigue corriendo desde la hora que elijas. Si desmarcas la casilla, vuelven los ajustes de antes; el mapa se guarda sin la vista previa.

## Guardar <!-- #saving -->

[Guardar](saving.md#save-map) escribe la latitud en el archivo `map.json` del mapa, como `environment.latitude` ([el formato de mapas de wkbai](map-format.md)). Tiene efecto en todas las partidas que se empiecen en el mapa.

> wkbai: el sol del juego original siempre se mueve como a 47° N. wkbai da a los mapas originales latitudes propias (de 35° a 62° N); tus mapas sin latitud se quedan en 47° N. La opción [Latitud](../frontend/skirmish/weather.md#latitude) de la sala puede fijar otra para una partida.
