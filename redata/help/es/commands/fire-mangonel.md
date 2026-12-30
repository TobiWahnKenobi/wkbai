---
title: Fuego (mangonel)
order: 10
translation-of: 3c852a4f5a34
---

# Fuego (mangonel)

## Función <!-- #role -->

El lanzamiento de piedras del [mangonel](../units/mangonel.md) y la [carraca](../units/mangonel-boat.md): una bola pesada que destroza edificios y hiere a todas las unidades cercanas al punto de caída. Haz clic derecho en una unidad o un edificio del enemigo.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** cualquier unidad, edificio o formación del enemigo. El cursor muestra «demasiado cerca» si el objetivo está a menos de 15 m, y la orden se rechaza.
- **Alcance:** 90 m el mangonel y 150 m la carraca (campo de visión × 7,5 m), algo más desde un terreno elevado; como mínimo 15 m. Si el objetivo está más lejos, la máquina se acerca primero. Si después el objetivo sale de su alcance, se detiene.
- **Cadencia:** un lanzamiento cada 7 s, más o menos (la carraca, 8 s), con variaciones al azar de hasta el 20 %.
- **Daño:** mangonel 30, carraca 35 a la unidad alcanzada, menos su armadura; como mínimo 1. Los edificios pierden 40 (carraca: 25) puntos de solidez por impacto. Disparar desde arriba añade un 5 % por metro de altura, hasta el doble.
- **Zona:** cuando la bola da en una unidad en tierra, o en el suelo, todas las unidades a menos de 8 m reciben una décima parte del daño, menos su propia armadura. Eso incluye a tus unidades y a las de tus aliados. Cuando da en un edificio, reciben esa décima parte las unidades que lo construyen o reparan. Una bola que cae en un campo daña el campo.
- **Puntería:** no hay tirada de acierto. La dispersión crece con la distancia, hasta unos 8 m a cada lado al alcance máximo, y baja hasta 2 m con la [experiencia](../mechanics/experience.md). La de la carraca siempre es de al menos 5 m, incluso de cerca. El disparo de un mangonel contra un barco no se dispersa, ni tampoco ningún disparo contra un edificio. Por el camino, el disparo atraviesa a tus unidades y a las de tus aliados.
- **Munición:** el mangonel gasta 20 por lanzamiento de una barra de 75 (3 lanzamientos). Se recarga sola, 2 puntos cada 2 s aproximadamente, y 10 cada 5 s a menos de 25 m de un [carro de suministros](../units/supply-wagon.md) o de un cuartel, una armería, un fuerte, una torre de vigilancia, un torreón, un castillo o un palacio (50 m con [Logística](../upgrades/logistics.md)). Los lanzamientos de la carraca no cuestan nada.
- **No disparar:** un mangonel nuevo empieza sin disparar: solo tira cuando se lo ordenas, hasta que pulses [Disparar a discreción](fire-at-will.md). Dar esta orden desactiva [No disparar](hold-fire.md).

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Carraca](../units/mangonel-boat.md), [Mangonel](../units/mangonel.md)
- Sin botón propio: se da con un clic derecho sobre el objetivo (véase [Dar órdenes](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

