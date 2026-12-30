---
title: Visión y niebla
order: 10
translation-of: be9c88d402b3
---

# Visión y niebla <!-- #view-and-fog -->

Hasta dónde puedes ver, la bruma de la distancia y la amplitud de la vista de la cámara. Las distancias están en unidades del juego (una casilla del mapa son 5 unidades).

La [calidad gráfica](quality.md) fija la distancia de visión y la niebla; aquí puedes cambiarlas después sin perder el nivel.

![Gráficos > Visión y niebla](shot:options-view)

## Distancia de visión: mapa entero <!-- #view-distance-whole-map -->

Activado: se dibuja todo lo que hay en el mapa, por lejos que esté. Desactivado (predeterminado): vale la «Distancia de visión» de abajo.

- **Coste:** con la cámara muy alta sobre un mapa grande se dibuja mucho más. En los equipos actuales suele ser poco.

## Distancia de visión <!-- #view-distance -->

Hasta qué distancia de la cámara se dibuja el paisaje con todo lo que contiene: de 100 a 50 000; predeterminado, 350 (la del original). La niebla de la distancia crece con ella, de modo que el límite lejano se desvanece en vez de cortarse de golpe. Aparece en gris mientras «Distancia de visión: mapa entero» está activado.

- **Coste:** cuanto más lejos llega, más hay que dibujar; solo se nota con la cámara alta.

## Sin niebla <!-- #fog-off -->

Activado: no hay ninguna niebla de la distancia; el paisaje se ve claro hasta la distancia de visión, y la lluvia, la nieve y la neblina tampoco acortan la vista ([Bruma del tiempo](shadows-light.md#weather-haze-air-fog)). Desactivado de forma predeterminada y con todas las calidades; Ultra no tiene niebla de la distancia en el mapa aunque no lo actives, solo la bruma del tiempo.

## Distancias de niebla propias <!-- #own-fog-distances -->

Activado: la niebla usa las dos distancias de abajo en lugar de seguir a la distancia de visión. Desactivado de forma predeterminada. Aparece en gris mientras «Sin niebla» está activado.

## Inicio de niebla <!-- #fog-near -->

Con «Distancias de niebla propias»: dónde empieza la niebla, de 1 a 50 000. Predeterminado: 166.

## Final de niebla (opaca) <!-- #fog-far-opaque -->

Con «Distancias de niebla propias»: dónde la niebla ya lo oculta todo, de 1 a 50 000. Predeterminado: 332. Mantenlo dentro de la distancia de visión, o el paisaje acabará antes que la niebla.

## Inicio de niebla (respecto al final) <!-- #fog-start-of-fog-end -->

Sin «Distancias de niebla propias»: dónde empieza la niebla, como parte de la distancia a la que termina: de 0 a 0,99; predeterminado, 0,5 (a mitad de camino). Los valores más bajos dan una bruma larga y suave; los más altos, una franja corta cerca del final. En una partida con [día y noche o estaciones](../../ui/frontend/skirmish/weather.md) activados en la sala, la [bruma del tiempo](shadows-light.md#weather-haze-air-fog) ocupa el lugar de esta niebla: la niebla de la distancia es entonces solo una franja corta antes del final de la vista, y este ajuste no tiene efecto y aparece en gris.

## Color de niebla propio <!-- #own-fog-colour -->

Activado: la niebla tiene el color fijado abajo en lugar del que trae el mapa. Desactivado de forma predeterminada.

## Color de niebla: rojo <!-- #fog-colour-red -->

Con «Color de niebla propio»: el componente rojo del color de la niebla, de 0 a 1. Predeterminado: 0,62.

## Color de niebla: verde <!-- #fog-colour-green -->

Con «Color de niebla propio»: el componente verde, de 0 a 1. Predeterminado: 0,77.

## Color de niebla: azul <!-- #fog-colour-blue -->

Con «Color de niebla propio»: el componente azul, de 0 a 1. Predeterminado: 0,90. Una muestra junto a este control deslizante enseña el color que forman los tres.

## Niebla del borde <!-- #map-edge-fog -->

Activado (predeterminado): la tierra fuera de la zona de juego se funde en la niebla antes de que acabe la malla del mapa, así que nunca ves su borde caer al vacío. Con [Ampliar el mapa](terrain-grass.md#extend-map) activado, la tierra dibujada llega más lejos, más allá del mapa.

## Niebla del borde: inicio <!-- #edge-fog-starts -->

Con «Niebla del borde»: dónde empieza la niebla, medido en la franja que va del borde de la zona de juego (0) al final de la malla del mapa (1). De -1 a 0,95; predeterminado, -0,25: un poco dentro de la zona de juego.

## Niebla del borde: opaca en <!-- #edge-fog-opaque-at -->

Con «Niebla del borde»: dónde lo oculta todo, en la misma escala, de 0 a 0,95. Predeterminado: 0,5, a mitad de camino hacia fuera.

## Campo visual <!-- #field-of-view -->

La amplitud con que ve la cámara, de arriba abajo, en grados: de 20 a 100; predeterminado, 52. Los valores estrechos se ven como con un teleobjetivo; los amplios muestran más de lo que te rodea.

> wkbai: el original tiene una distancia de visión y una niebla fijas. Todos estos ajustes son propios de wkbai; los valores predeterminados y la calidad Original dan los del original.
