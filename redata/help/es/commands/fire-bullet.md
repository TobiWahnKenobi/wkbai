---
title: Fuego (bala)
order: 10
translation-of: 1fbf67c3212c
---

# Fuego (bala)

## Función <!-- #role -->

El disparo de arma de fuego del [mosquetero](../units/gunner.md), el [mosquetero con bayoneta](../units/gunner-bayonet.md) y el [dragón a caballo](../units/mounted-hand-gunner.md). Haz clic derecho en un enemigo. También disparan por sí solos a los enemigos que ven, a menos que les hayas ordenado [No disparar](hold-fire.md).

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** cualquier unidad, edificio o formación del enemigo.
- **Alcance:** 70 m los mosqueteros y 75 m el dragón (campo de visión × 5 m), algo más desde un terreno elevado. Si el objetivo está más lejos, el mosquetero se acerca primero hasta tenerlo a su alcance. Con [Mantener la posición](hold-ground.md) o en una formación, en cambio, desiste.
- **Línea de tiro:** los mosqueteros nunca disparan por elevación. Si se interpone un muro, un edificio o la cresta de una colina, no hacen el disparo (un símbolo indica que el mosquetero no ve el objetivo) y no gastan munición.
- **Cadencia:** alrededor de un disparo cada 4,2 s (el dragón, 4 s), con variaciones al azar de hasta el 20 %.
- **Daño:** 20, menos la armadura del objetivo en el lado del impacto; siempre pasa como mínimo 1. +5 % por cada metro que el mosquetero esté por encima del objetivo, hasta el doble. La protección contra flechas no sirve contra las balas. Un edificio pierde 1 por disparo de mosquetero y 0,1 por disparo de dragón.
- **Puntería:** no hay tirada de acierto: la bala alcanza lo que encuentra en su trayectoria casi recta, pero atraviesa a tus unidades y a las de tus aliados. Se dispersa más que una flecha, hasta unos 5 m a cada lado al alcance máximo, menos con la [experiencia](../mechanics/experience.md).
- **Munición:** 15 por disparo de una barra de 250 (16 disparos; el dragón, 200, 13 disparos). Se recarga sola, 2 puntos cada 2 s aproximadamente, y 10 cada 5 s a menos de 25 m de un [carro de suministros](../units/supply-wagon.md) o de un cuartel, una armería, un fuerte, una torre de vigilancia, un torreón, un castillo o un palacio (50 m con [Logística](../upgrades/logistics.md)).
- **Retroceder:** mientras dispara, el mosquetero comprueba cada 2 s si hay infantería pesada o caballería pesada enemigas a menos de la mitad de su alcance. Si las encuentra, se retira al lado opuesto a ellas. No se mueve con [Mantener la posición](hold-ground.md), en una formación, detrás de una cerca de estacas, detrás de tu propia infantería pesada ni cuando el enemigo está al otro lado de un precipicio (véase [Hostigar](skirmish-mode.md)).
- Dar esta orden desactiva [No disparar](hold-fire.md).

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Dragón a caballo](../units/mounted-hand-gunner.md), [Mosquetero con bayoneta](../units/gunner-bayonet.md), [Mosquetero](../units/gunner.md)
- Sin botón propio: se da con un clic derecho sobre el objetivo (véase [Dar órdenes](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

