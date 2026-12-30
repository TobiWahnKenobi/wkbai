---
title: Casa señorial
order: 10
translation-of: 1499f6046693
---

# Casa señorial

<!-- gen:icon -->
![Casa señorial](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 750 madera, 150 oro |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 600 |
| Ataque a distancia | 15 por flecha |
| Coste de reparación | 750 madera, 150 oro |
| Campo de visión | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La casa señorial es el corazón de tu ciudad. Entrena campesinos y carretas, almacena mercancías, dispara a los atacantes y es donde empieza la mayoría de las partidas. A medida que construyes los edificios de una senda va creciendo: primero torreón, luego castillo y por fin palacio, cada vez más fuerte.

## Efecto <!-- #what-it-does -->

- **Arqueros propios:** dentro viven cuatro arqueros. Cada 5 segundos más o menos, cada uno dispara una flecha. El alcance es el campo de visión del edificio (10, unos 50 m, un poco más desde un terreno elevado). Solo apuntan a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 15 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Refugio para los campesinos:** 50 plazas. [Refugio (tocar la campana)](../commands/ring-bell.md) envía a cada campesino al más cercano de tus edificios con sitio a menos de 200 m; [Refugio (llamar a los campesinos)](../commands/recall-peasants.md) los devuelve al trabajo que dejaron. A los soldados no se les puede ordenar que entren (solo Artos puede). Tras investigar la [ballesta](../upgrades/crossbow.md), disparan todos los que están dentro, incluidos los campesinos refugiados.
- **Almacena mercancías:** los campesinos y las carretas entregan aquí, directamente en tus reservas. Si un enemigo destruye el edificio, se lleva una parte de tus reservas ([sacos y pérdidas](../mechanics/resources.md#sacks-and-losses)).
- **Milicia:** [Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md) arma a todos los campesinos de una vez; [Devolver a toda la milicia al campo](../commands/demob-all-militia.md) los manda de vuelta al trabajo.

## Defensa <!-- #defence -->

- **Solidez:** 600.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Castillo imperial](castle-celestial.md) o construir: [Castillo pagano](castle-pagan.md) o construir: [Castillo renacentista](castle-tech.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Campesino](../units/peasant.md), [Carreta](../units/cart.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Atacar (fuerte)](../commands/fort-attack.md)
- [Sacar la guarnición](../commands/ungarrison.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Refugio (tocar la campana)](../commands/ring-bell.md)
- [Refugio (llamar a los campesinos)](../commands/recall-peasants.md)
- [Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md)
- [Devolver a toda la milicia al campo](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Que no deje de entrenar campesinos durante la mayor parte del principio de la partida.
- Toca la campana ([Refugio (tocar la campana)](../commands/ring-bell.md)) cuando lleguen los saqueadores: los campesinos se esconden y vuelven al trabajo cuando los llamas.
- Dispara sin guarnición, pero solo cuatro flechas a la vez: ante un ataque de verdad necesita soldados alrededor.
- [Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md) arma a toda la ciudad de una vez; [Devolver a toda la milicia al campo](../commands/demob-all-militia.md) los manda de vuelta al trabajo.
- Para una segunda casa señorial necesitas antes un castillo.
