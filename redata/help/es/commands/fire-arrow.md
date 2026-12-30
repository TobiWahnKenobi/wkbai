---
title: Disparar una flecha
order: 10
translation-of: 7bd7a1209c4b
---

# Disparar una flecha

## Función <!-- #role -->

El disparo de las tropas de arco. Selecciona [arqueros](../units/archer.md), cazadoras, [arqueros imperiales](../units/celestial-archer.md) o [cazadoras a caballo](../units/pagan-mounted-bowoman.md) y haz clic derecho en un enemigo. También disparan por sí solos a los enemigos que ven, a menos que les hayas ordenado [No disparar](hold-fire.md).

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** cualquier unidad, edificio o formación del enemigo. El cursor es una flecha. Una vez investigadas las [flechas incendiarias](../upgrades/flaming-arrow.md), muestra una flecha en llamas sobre los edificios, los barcos, las [carretas explosivas](../units/explosive-cart.md) y los [elementales de madera](../units/wood-elemental.md) del enemigo, y tus arqueros les disparan flechas incendiarias (véase más abajo).
- **Alcance:** el campo de visión del arquero × 5 m: 70 m el arquero y las dos cazadoras a pie, 75 m la cazadora a caballo y 125 m el arquero imperial. Estar más alto da más alcance (unos 0,6 m por cada metro sobre el suelo más bajo del mapa). Si el objetivo está más lejos, el arquero se acerca primero hasta tenerlo a su alcance. Con [Mantener la posición](hold-ground.md) o en una formación, en cambio, desiste.
- **Cadencia:** una flecha por animación de disparo. Dura unos 3,2 s para el arquero, 4 s para las cazadoras a pie y a caballo y 6 s para el arquero imperial, con variaciones al azar de hasta el 20 %.
- **Daño:** arquero 15, cazadora del alba 20, cazadora del sol 24, arquero imperial 20, cazadora a caballo 18. Se resta la armadura del objetivo en el lado del impacto (frente, flancos o espalda); siempre pasa como mínimo 1. Disparar desde arriba añade un 5 % por metro de altura, hasta el doble. La bonificación de ataque de una formación lo multiplica.
- **Objetivos a prueba de flechas:** la mayoría de las máquinas de asedio y las carretas, los barcos, los sacerdotes, los elementales, Abadón y el Arcángel solo reciben una cuarta parte del daño de una flecha. Un edificio pierde solo 0,1 por flecha.
- **Puntería:** no hay tirada de acierto. Una flecha alcanza lo que encuentra en su trayectoria. La dispersión crece con la distancia: hasta unos 3 m a cada lado al alcance máximo para un arquero nuevo, menos con la [experiencia](../mechanics/experience.md). Con la línea de tiro despejada, la flecha vuela recta. Por encima de un muro o de la cresta de una colina, el arquero dispara por elevación, en un arco alto y lento que se dispersa el triple.
- **A quién alcanza:** las flechas atraviesan a tus unidades y a las de tus aliados, y también los árboles y los campos. Las demás unidades y cualquier edificio que se interponga las detienen.
- **Munición:** cada flecha gasta 15 de la barra de munición: 100 para el arquero (6 flechas), 150 para los demás (10 flechas). Con menos de 15, el arquero deja de disparar. La barra se recarga sola, 2 puntos cada 2 s aproximadamente, y 10 cada 5 s a menos de 25 m de un [carro de suministros](../units/supply-wagon.md) o de un cuartel, una armería, un fuerte, una torre de vigilancia, un torreón, un castillo o un palacio (50 m con [Logística](../upgrades/logistics.md)).
- **Flechas incendiarias:** cada una gasta 30 de munición. El edificio alcanzado se incendia, a menos que esté protegido contra el fuego. La unidad alcanzada pierde el daño del arquero, o más si arde con facilidad, sin descontar armadura.
- Dar esta orden también desactiva [No disparar](hold-fire.md).

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Arquero imperial](../units/celestial-archer.md), [Arquero](../units/archer.md), [Cazadora a caballo](../units/pagan-mounted-bowoman.md), [Cazadora del alba](../units/pagan-archer.md), [Cazadora del sol](../units/pagan-archer-upgrade.md)
- Sin botón propio: se da con un clic derecho sobre el objetivo (véase [Dar órdenes](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

