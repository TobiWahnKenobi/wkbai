---
title: Calidad
order: 5
translation-of: 0b266d7eb5c8
---

# Calidad <!-- #quality -->

La primera página de gráficos. Una sola elección fija todos los gráficos, desde el aspecto del juego original hasta todo lo que wkbai sabe dibujar; la prueba de rendimiento busca el nivel más alto que tu equipo mueve con fluidez.

![Gráficos > Calidad](shot:options-preset)

## Calidad gráfica <!-- #graphics-quality -->

Seis niveles. Cada uno fija los ajustes de las demás páginas de gráficos (la distancia de visión y la niebla, el agua, las nubes, la luz, las sombras, la hierba, el terreno, los efectos y el suavizado de bordes) de modo que encajen entre sí:

| | Original | Bajo | Medio | Alto | Muy alto | Ultra |
|---|---|---|---|---|---|---|
| [Distancia de visión](view-fog.md#view-distance) | 350 (la del original) | 500 | 700 | 1000 | 5000 | Mapa entero |
| [Niebla](view-fog.md) | La del original | Desde la mitad | Desde la mitad | Desde el 60 % | Desde el 70 % | Ninguna en el mapa |
| [Bruma del tiempo](shadows-light.md#weather-haze-air-fog) | Desactivado | Activado | Activado | Activado | Activado | Activado |
| [Bancos de niebla](shadows-light.md#fog-banks-kinds-of-fog) | Desactivado | Desactivado | Desactivado | Activado | Activado | Activado |
| [Agua](water.md#water) | Original | Bajo | Medio | Alto | Muy alto | Ultra |
| [Cascadas](water.md) | Desactivado | Bajo | Medio | Alto | Alto | Ultra |
| [Nubes](sky-weather.md) | Original | Sombras móviles | Volumétricas | Volumétricas | Volumétricas | Volumétricas |
| Calidad / detalle de las nubes | - | - | Bajo / Medio | Medio / Alto | Alto / Muy alto | Ultra / Ultra |
| [Nubes en dos niveles](sky-weather.md#two-levels-of-cloud) | - | - | Desactivado | Desactivado | Activado | Activado |
| Fuego | Original | Bajo | Bajo | Alto | Alto | Alto |
| Efectos del tiempo y las estaciones | Bajo | Bajo | Medio | Alto | Alto | Ultra |
| Calidad de la nieve / del hielo | Bajo / Bajo | Bajo / Bajo | Medio / Medio | Medio / Medio | Alto / Alto | Ultra / Alto |
| Superficies mojadas con la lluvia | Desactivado | Desactivado | Bajo | Alto | Alto | Alto |
| Iluminación de los modelos | Por vértice (original) | Por píxel, luz del cielo | Por píxel, luz del cielo | Por píxel, luz del cielo | Por píxel, luz del cielo | Por píxel, luz del cielo |
| Luz del cielo / luz indirecta | Desactivado / Desactivado | Desactivado / Desactivado | Activado / Desactivado | Activado / Bajo | Activado / Alto | Activado / Ultra |
| Reflejos en edificios y unidades | Bajo | Bajo | Bajo | Alto | Alto | Ultra (trazado de rayos) |
| Sombras y reflejos en el agua con trazado de rayos | Desactivado | Desactivado | Desactivado | Desactivado | Desactivado | Activado |
| Detalle de sombras de edificios | Original | Original | Original | Alto | Muy alto | Muy alto |
| Sombras de los muros, sombras reales de los personajes | Desactivado | Muros | Ambas | Ambas | Ambas | Ambas |
| Sombras de contacto | Desactivado | Desactivado | Desactivado | Activado | Activado | Activado |
| Sombras de árboles en el suelo | Desactivado | Activado | Activado | Activado | Activado | Activado |
| Hierba (densidad; distancia) | Desactivado | Desactivado | 1,5; 60 | 3; 80 | 4; 120 | 6; 200 |
| Árboles al viento | Desactivado | Balanceo | Balanceo y hojas | Balanceo y hojas | Balanceo y hojas | Balanceo y hojas |
| Teselación del terreno | Desactivado | Desactivado | Bajo | Medio | Medio | Alto |
| Paralaje (terreno / modelos) | Desactivado / Desactivado | Desactivado / Desactivado | Desactivado / Bajo | Desactivado / Alto | Medio / Alto | Alto / Alto |
| [Ampliar el mapa](terrain-grass.md) | Desactivado | Desactivado | Desactivado | Cerca | Lejos | Horizonte, detalle Ultra |
| Tierras lejanas: texturas, árboles y sombras de los árboles | - | - | - | - | Activado | Activado |
| Oclusión ambiental, resplandor | Desactivado | Desactivado | Activado | Activado | Activado | Activado |
| [Suavizado de bordes](anti-aliasing.md#anti-aliasing) | Desactivado | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Filtrado anisotrópico | Desactivado | 4x | 8x | 16x | 16x | 16x |
| Arcoíris, luz de los fuegos, luz a través de hojas | Desactivado | Activado | Activado | Activado | Activado | Activado |
| Alcance de las luces nocturnas | 240 | 240 | 240 | 240 | 300 | 400 |
| [Aspecto HDR](picture.md#hdr-look), Fresnel del suelo | Desactivado | Activado | Activado | Activado | Activado | Activado |

La fila Niebla indica dónde empieza la niebla de la distancia, como parte de la distancia a la que termina. En una partida con [día y noche o estaciones](../../ui/frontend/skirmish/weather.md) activados en la sala, la bruma del tiempo ocupa su lugar y la niebla de la distancia es solo una franja corta antes del final de la vista.

**Original** es el aspecto del juego original: su distancia de visión y su niebla, su agua, su fuego y sus sombras de nubes, sin aspecto HDR, con los modelos iluminados por sus vértices como en el original, sin hierba y sin efectos posteriores sobre la imagen.

**Ultra** enseña lo que wkbai puede hacer: casi todos los ajustes al máximo, el mapa entero a la vista y la tierra hasta el horizonte, sin la niebla de la distancia. Solo queda la [bruma del tiempo](shadows-light.md#weather-haze-air-fog): en un día claro ves hasta el horizonte; la lluvia, la nieve y la neblina acortan la vista. (Para ver también a través de ellas, activa [Sin niebla](view-fog.md#fog-off).) La primera vez que se carga un mapa, crear sus tierras lejanas lleva hasta unos 12 segundos más; después se leen del disco. Ultra necesita una tarjeta gráfica con [trazado de rayos](index.md#ray-tracing) para sus sombras y reflejos con trazado de rayos; sin ella mantiene las sombras y los reflejos de Muy alto y el resto de Ultra.

Si después cambias alguno de estos ajustes en otra página, la calidad pasa a **Personalizado**: tu propia combinación. Al elegir de nuevo un nivel se vuelven a fijar todos.

Cada nivel fija también la distancia de visión, la niebla, la bruma del tiempo, el aspecto HDR y el Fresnel del suelo, pero puedes cambiarlos sin perderlo: la página dice entonces, por ejemplo, que juegas en Alto **con tu propia distancia de visión y niebla**. Los bancos de niebla también se pueden cambiar sin perder el nivel; eso la página no lo menciona.

Un nivel no toca lo que depende de tu gusto o de tu pantalla: los controles deslizantes de [Imagen](picture.md), el campo visual, el escalado, el desenfoque de movimiento y el efecto maqueta, V-sync y el modo de pantalla.

**Cuándo se aplica:** al momento, salvo **Detalle de sombras de edificios** y **Filtrado anisotrópico**, que se aplican a partir del próximo mapa, y **Ampliar el mapa**, cuyas tierras se crean al pulsar Aceptar (tarda unos segundos).

**Tras una actualización**, un nivel puede suponer otros ajustes que antes. Los ajustes guardados en un nivel se ponen al día al iniciar wkbai y siguen en ese nivel; tu propia distancia de visión, tu niebla y tu aspecto HDR se conservan. Tu propia combinación (Personalizado) no se cambia nunca. Si una actualización convierte Ultra en un nivel más exigente, esta página te lo dice una vez: cuando vaya demasiado lento, Muy alto es la opción más ligera.

## La primera vez <!-- #on-the-first-start -->

La primera vez que se inicia, con un archivo de ajustes nuevo, wkbai elige un nivel para tu tarjeta gráfica y lo anota en el archivo de ajustes (`graphicsPresetChosen` registra cuál y por qué). Nunca cambia ajustes que ya hayas hecho. Las reglas:

- **Gráficos integrados** (en el procesador): Bajo; los potentes (como Radeon 780M y 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max y Ultra): Medio.
- **Una tarjeta gráfica**, según su propia memoria: menos de 3 GB, Bajo; menos de 6 GB, Medio; menos de 10 GB, Alto; más, Muy alto. Una tarjeta sin trazado de rayos (de una generación anterior) recibe como máximo Alto.
- **Ultra** solo para la GeForce RTX 5090 (la tarjeta de sobremesa; su versión para portátiles recibe Muy alto). Cualquier otra tarjeta empieza como máximo en Muy alto: Ultra lo eliges tú.
- Una tarjeta que wkbai no reconoce: Medio.

Las reglas son una primera estimación; la prueba de rendimiento de abajo mide tu propio equipo.

## Prueba de rendimiento <!-- #benchmark -->

Busca el nivel más alto que tu equipo mueve con fluidez. Iníciala desde las Opciones del menú principal (durante una partida, el botón aparece en gris): sale de la pantalla de opciones, deshace los cambios que no hayas guardado con Aceptar y muestra una escena corta, el nivel original *4 Peaks* en pausa, mientras la cámara da una vuelta completa.

Prueba los niveles uno tras otro desde Bajo hacia arriba, unos segundos cada uno, mientras una ventana indica cuál es y cuánto lleva (**Cancelar** la detiene). Antes de Muy alto y Ultra, la imagen puede quedarse quieta varios segundos mientras se crean sus tierras lejanas. Se detiene en el primer nivel que no alcanza el objetivo: **60 fotogramas por segundo en el 95 % de los fotogramas**, a la resolución de tu ventana y con V-sync desactivado durante la prueba. Si ni siquiera Bajo lo alcanza, prueba Original. Después muestra el tiempo por fotograma de cada nivel y propone el más alto que lo ha cumplido:

- **Aceptar** pone la calidad gráfica en ese nivel y la guarda.
- **Cancelar** deja tus ajustes exactamente como estaban. Durante la prueba no se guarda nada, así que también se conservan si cierras wkbai o sales de la escena.

Después, la pantalla de opciones se abre otra vez en esta página.

El detalle de sombras de edificios y el filtrado anisotrópico solo cambian con el próximo mapa, así que la prueba los mide tal como los tienes. El escalado también es cosa tuya: si está activado, todos los niveles se miden con él, y quizá aguante uno más alto.

Puedes poner otro objetivo en el [archivo de ajustes](../config-file.md): `"benchmarkTargetFps": 30` (de 20 a 360) para 30 fotogramas por segundo, o 144 para una pantalla rápida.
