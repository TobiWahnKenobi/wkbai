---
title: Modelos
order: 60
translation-of: 76b73a577845
---

# Modelos <!-- #models -->

Cómo se iluminan los edificios, las unidades, los árboles y los demás objetos.

![Gráficos > Modelos](shot:options-models)

## Brillos en modelos <!-- #model-highlights -->

Desactivado de forma predeterminada. Activado: los modelos se iluminan punto por punto en lugar de vértice por vértice como en el original, y el sol brilla en las partes pulidas: el metal, la piedra mojada, el cristal. Los modelos y las texturas que traen sus propios mapas de superficie (como los mods HD) solo muestran todo su detalle con esta opción. **Coste:** unas cuantas lecturas de textura más por píxel de modelo; pequeño.

## Reflejos en edificios y unidades <!-- #reflections-on-buildings-and-units -->

Con «Brillos en modelos»: qué reflejan las superficies brillantes.

- **Bajo** (predeterminado): el cielo y el suelo.
- **Alto (espacio de pantalla):** también lo que hay en la pantalla a su alrededor.
- **Ultra (+ trazado de rayos):** lo mismo que Alto y, además, lo que queda fuera de la pantalla, mediante el trazado de rayos. Necesita una tarjeta gráfica con trazado de rayos; sin ella se ve como Alto.

**Coste:** pequeño en Bajo; Alto y Ultra añaden una pasada sobre la pantalla, y Ultra también los rayos.

## Detalle de superficie (modelos) <!-- #model-surface-detail -->

Con «Brillos en modelos»: en las texturas sin mapa de superficie propio, con qué fuerza se muestran sus partes claras y oscuras como pequeños relieves: de 0 (plano) a 8; predeterminado, 2.

## Relieve por paralaje (modelos) <!-- #parallax-occlusion-mapping-models -->

Con «Brillos en modelos»: da verdadero relieve a las texturas de los modelos HD, por ejemplo a las juntas entre ladrillos y a la veta de las tablas, con sus propias sombras pequeñas. Necesita texturas con mapas de altura, como las de los modelos HD ([mapas de material](../../mechanics/mods.md)).

- **Desactivado**.
- **Bajo:** menos pasos por rayo.
- **Alto** (predeterminado): el aspecto que tenían los modelos antes de que existiera este ajuste.

**Coste:** pequeño: unos 0,05 ms en una vista con varios edificios HD en Alto.

## Profundidad del paralaje (modelos) <!-- #parallax-depth-models -->

Con «Relieve por paralaje (modelos)» activado: la profundidad del relieve, de 0 a 4 veces la real (predeterminado, 1, hasta 6 cm; con 4 son 24 cm). Con el zoom habitual del juego, la profundidad real desplaza la superficie menos de un píxel, así que se ven sobre todo las sombras del relieve; súbela para ver más. **Coste:** ninguno.

## Luz ambiental en modelos <!-- #model-ambient-light -->

La luz que llega a los modelos desde todas partes, de 0 a 1. Predeterminado: 0,38, como en el original. Con valores más altos, los lados en sombra se ven más claros.

## Luz solar en modelos <!-- #model-sunlight -->

La fuerza con que el sol ilumina los modelos, de 0 a 1,5. Predeterminado: 0,78, como en el original.

> wkbai: el original ilumina los modelos vértice por vértice, con los dos valores Luz ambiental en modelos y Luz solar en modelos. Los brillos, los reflejos y el detalle de superficie son propios de wkbai.
