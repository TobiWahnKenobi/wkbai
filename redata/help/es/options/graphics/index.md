---
title: Gráficos
order: 10
translation-of: 878012fd0942
---

# Gráficos <!-- #graphics -->

La pestaña Gráficos tiene diez páginas. Entre todas deciden hasta dónde ves, qué aspecto tienen el cielo, la luz, el agua y el suelo, y qué retoques finales recibe la imagen. La primera, Calidad, fija de una vez la mayoría de los ajustes de las demás.

| Página | Qué ajusta |
|---|---|
| [Calidad](quality.md) | La calidad gráfica en conjunto (Original, Bajo, Medio, Alto, Muy alto, Ultra) y la prueba de rendimiento, que busca el nivel más alto que tu equipo mueve con fluidez |
| [Visión y niebla](view-fog.md) | Hasta dónde ves, la niebla de la distancia, la niebla del borde del mapa, el campo visual |
| [Cielo y tiempo](sky-weather.md) | El cielo, las nubes, cuánta lluvia y nieve se dibuja, la nieve y el hielo, los arcoíris |
| [Sombras y luz](shadows-light.md) | Las sombras de edificios y unidades, las sombras con trazado de rayos, la luz de los fuegos y del cielo, la luz indirecta, la oclusión ambiental |
| [Agua](water.md) | El aspecto del agua, los ríos con corriente, las cascadas, los reflejos |
| [Terreno y hierba](terrain-grass.md) | La forma y el brillo del suelo, la tierra más allá del borde del mapa, la hierba |
| [Modelos](models.md) | Cómo se iluminan los edificios y las unidades |
| [Imagen](picture.md) | Exposición, brillo, contraste, saturación |
| [Suavizado de bordes](anti-aliasing.md) | Bordes suaves, escalado, nitidez, filtrado de texturas |
| [Efectos](effects.md) | Resplandor, desenfoque de movimiento, efecto maqueta |

## Los gráficos mejorados <!-- #the-enhanced-renderer -->

La mayoría de los efectos propios de wkbai (las nubes volumétricas, el agua nueva, la hierba, la teselación, la luz del cielo y de los fuegos, el trazado de rayos, los retoques finales de la imagen) necesitan los gráficos mejorados, que están activados de forma predeterminada (`enhancedGraphics` en el [archivo de ajustes](../config-file.md#enhancedgraphics)). Sin ellos, el juego se dibuja como en el original y esos ajustes no tienen efecto.

## Lo que más cuesta <!-- #what-costs-the-most -->

Los tiempos por fotograma que siguen se midieron a 1920 x 1080 en una Radeon RX 6900 XT; una tarjeta gráfica más lenta paga más, pero en la misma proporción.

- **Calidad de las nubes** en Alto o Ultra: con muchas nubes a la vista, el cielo y sus nubes tardan alrededor de 3 ms por fotograma en Alto y 4 ms en Ultra, frente a 1 ms en Bajo (medido a 1280 x 720; una imagen más grande cuesta más). Es uno de los mayores costes.
- **Agua** y **Cascadas:** unos 0,6 ms por fotograma en Alto y 0,9 ms en Ultra por encima de Original, en una vista con un río grande y una cascada.
- **Suavizado de bordes** con AMD FSR 3.1 a resolución completa: unos 0,5 ms; con el escalado FSR 3.1, en cambio, cada fotograma tarda menos.
- **Reflejos con trazado de rayos:** entre 0,3 y 0,4 ms. Las sombras con trazado de rayos cuestan unos 5 o 6 ms más que el mapa de sombras al que sustituyen, pero dan menos trabajo al procesador ([Sombras con trazado de rayos](shadows-light.md#ray-traced-shadows)).
- **Luz indirecta** (GI dinámica) en Bajo o Alto: de 0,1 a 0,3 ms.
- **Ampliar el mapa:** casi nada por fotograma, pero crear las tierras lejanas lleva unos segundos al cargar un mapa: pocos en Medio y Alto, hasta unos 12 segundos en Ultra (menos cuando ya están guardadas en el disco).
- La mayoría de los demás ajustes (la hierba, la niebla, los arcoíris, los controles de imagen, la iluminación de los modelos) cuestan demasiado poco para medirlo.

## En un equipo lento <!-- #on-a-slower-computer -->

Lo más rápido: una [calidad gráfica](quality.md#graphics-quality) más baja, o dejar que la [prueba de rendimiento](quality.md#benchmark) elija una. Si quieres conservar tu propia combinación, baja primero estos ajustes, en este orden:

1. **Escalado** a Calidad o Equilibrado ([Suavizado de bordes](anti-aliasing.md#upscaling-amd-fsr)): lo que más se gana con la menor pérdida.
2. **Calidad de las nubes** a Bajo, o **Nubes** a Rayos de luz ([Cielo y tiempo](sky-weather.md)).
3. **Agua** a Medio o Bajo ([Agua](water.md#water)).
4. **Luz indirecta** desactivada, **Efectos del tiempo y las estaciones** a Bajo.
5. **Distancia de la hierba** y **Densidad de la hierba**, más bajas ([Terreno y hierba](terrain-grass.md)).

Si partiste de Muy alto o Ultra, prueba también una [distancia de visión](view-fog.md#view-distance) más corta y [Ampliar el mapa](terrain-grass.md#extend-map) en Cerca o Desactivado: esos dos niveles muestran la tierra mucho más allá del mapa.

## Trazado de rayos <!-- #ray-tracing -->

Las **Sombras con trazado de rayos**, los **Reflejos en el agua con trazado de rayos** y el nivel Ultra de **Reflejos en edificios y unidades** necesitan una tarjeta gráfica capaz de trazar rayos desde sus sombreadores (trazado de rayos 1.1 de DirectX 12, o su equivalente en Vulkan). Sin una, se usa el método normal y no cuestan nada.
