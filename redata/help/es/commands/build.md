---
title: Construir
order: 10
translation-of: de00c4b31f3e
---

# Construir

<!-- gen:icon -->
![Construir](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Construir es el trabajo de levantar un edificio desde sus cimientos. En wkbai no pulsas un botón llamado «Construir»: el menú de construcción del constructor muestra un botón por cada edificio que puede levantar. Elige uno, colócalo ([colocar edificios](../controls/building-placement.md)) y los constructores seleccionados irán hasta allí y se pondrán a trabajar.

## Funcionamiento <!-- #how-it-works -->

- **Quién construye qué:** los [campesinos](../units/peasant.md) levantan los edificios de tu ciudad. El [zapador](../units/sapper.md) es el único que puede construir máquinas de asedio y [minas explosivas](../buildings/explosive-mine.md); la [suma sacerdotisa](../units/high-priestess.md) es la única que puede levantar el [círculo de piedras](../buildings/henge.md).
- **Alcance:** el constructor trabaja a un máximo de 6,5 m de la obra.
- **Avance:** cada golpe de la animación de trabajo del constructor añade la misma parte de la solidez del edificio. Esa parte depende del tiempo de construcción del edificio, así que los edificios grandes necesitan muchos más golpes que los pequeños (una [catedral](../buildings/cathedral-stone.md) da diez veces más trabajo que un [puerto](../buildings/dock-wood.md)).
- **Varios constructores:** sus golpes simplemente se suman. Dos constructores acaban el doble de rápido y tres, el triple; no hay tope.
- **Coste:** el precio se paga al colocar los cimientos. Construirlo no cuesta nada más.
- **Daños durante la obra:** si la obra recibió impactos mientras se levantaba, al terminar el trabajo aún le falta solidez. Entonces cuenta como edificio dañado y los constructores pasan a [Reparar](repair.md), que cuesta recursos.
- **Cuando está terminado:** el armazón se convierte en el edificio acabado y todos los constructores paran. Cada uno sigue después con los cimientos sin terminar más cercanos a menos de 50 m; los que construyen muros siguen con el siguiente tramo ([Construir un muro](build-wall.md)).
- **Límites:** una unidad [poseída](possess.md) no puede construir.

> **wkbai.** Los datos del juego también incluyen un botón «Construir» a secas; el panel de órdenes de wkbai lo omite y solo muestra los botones «Construir <edificio>».

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md), [Observatorio](../buildings/observatory.md), [Suma sacerdotisa](../units/high-priestess.md), [Zapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

