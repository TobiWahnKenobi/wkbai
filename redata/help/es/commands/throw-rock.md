---
title: Lanzar una roca
order: 10
translation-of: c1683aa55b26
---

# Lanzar una roca

<!-- gen:icon -->
![Lanzar una roca](game:interface/icons/SIC_Missile_Attack.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

La [bestia fomoriana](../units/rock-thrower.md) lanza una roca que funciona como la piedra de un trabuquete: destroza edificios y hiere a las unidades cercanas al lugar donde cae. Pulsa el botón y haz clic en un objetivo, o haz clic derecho sobre él.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** cualquier unidad, edificio o formación del enemigo. Por debajo de 15 m, el cursor muestra «demasiado cerca» y la orden se rechaza.
- **Alcance:** de 15 m a unos 95 m (campo de visión × 7,9 m), un poco más desde terreno elevado. Si el objetivo está más lejos, la bestia se acerca primero hasta tenerlo a su alcance.
- **Cadencia:** una roca cada 3 s aproximadamente, con una variación al azar de hasta el 20 %.
- **Daño:** 35 a la unidad alcanzada, menos su armadura; como mínimo 1. Los edificios pierden 50 puntos de solidez por impacto. Lanzar desde lo alto añade un 5 % por metro de altura, hasta el doble.
- **Zona:** una roca que da en una unidad en tierra, o en el suelo, hiere a todas las unidades a menos de 8 m con una décima parte del daño, menos su armadura: también a las tuyas y a las de tus aliados. Si alcanza un edificio, hiere del mismo modo a las unidades que lo construyen o lo reparan.
- **Puntería:** no hay tirada de acierto. La dispersión crece con la distancia, hasta unos 8 m a cada lado al alcance máximo, y baja hasta 2 m con la [experiencia](../mechanics/experience.md). Los disparos contra un edificio no se dispersan. Por el camino, el proyectil atraviesa a tus unidades y a las de tus aliados.
- **Munición:** 30 por roca, de una barra de 100 (3 rocas). Se recarga sola, 2 puntos cada 2 s aproximadamente, y 10 cada 5 s a menos de 25 m de un [carro de suministros](../units/supply-wagon.md) o de un cuartel, una armería, un fuerte, una torre de vigilancia, un torreón, un castillo o un palacio (50 m con [Logística](../upgrades/logistics.md)).
- **No disparar:** una bestia fomoriana nueva empieza sin disparar: solo lanza cuando se lo ordenas, hasta que pulses [Disparar a discreción](fire-at-will.md). Dar esta orden desactiva [No disparar](hold-fire.md). Cuando ya está atacando un objetivo que le has dado, No disparar no la detiene.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Bestia fomoriana](../units/rock-thrower.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->
