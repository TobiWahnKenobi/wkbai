---
title: Torre fortificada
order: 10
translation-of: d2e8583d5591
---

# Torre fortificada

<!-- gen:facts -->
```facts
blueprint: Unaligned Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| Solidez (estado del edificio) | 400 |
| Ataque a distancia | 15 por flecha |
| Campo de visión | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La torre fortificada es un tramo de muro fortificado convertido en torre ([Convertir el muro en torre fortificada](../upgrades/upgrade-to-unaligned-tower.md)). Las tropas de la guarnición disparan desde ella.

## Efecto <!-- #what-it-does -->

- **Guarnición:** dentro caben 5 de tus unidades, a pie o a caballo, también campesinos (pero no máquinas de asedio ni carretas). Selecciónalas y haz clic derecho en el edificio ([Guarnecer](../commands/garrison.md)).
- **Disparo:** solo dispara mientras haya alguien dentro. Cada 5 segundos más o menos, cada arquero de dentro dispara una flecha. Las demás tropas se refugian, pero no disparan hasta que la catedral investiga la [ballesta](../upgrades/crossbow.md): a partir de entonces disparan todos los que están dentro.
- **Alcance y daño:** el alcance es el campo de visión del edificio (19, unos 95 m, un poco más desde un terreno elevado). Solo apunta a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 15 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Órdenes:** [Atacar (fuerte)](../commands/fort-attack.md) elige un objetivo a su alcance; [No disparar](../commands/hold-fire.md) detiene los disparos y [Disparar a discreción](../commands/fire-at-will.md) los reanuda.
- **Salida:** [Sacar la guarnición](../commands/ungarrison.md) hace salir a todos, que forman un círculo de 10 m alrededor. Cuando cae por debajo del 10 % de su solidez, todos los que están dentro salen corriendo ilesos.
- **Nace de un muro:** la torre es un tramo de muro que se eleva con una investigación en ese mismo tramo. Corta el paso igual que el muro que la rodea.

## Defensa <!-- #defence -->

- **Solidez:** 400.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Procede de:** [Convertir el muro en torre fortificada](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Atacar (fuerte)](../commands/fort-attack.md)
- [Sacar la guarnición](../commands/ungarrison.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Una torre vacía no dispara: mete cinco arqueros en cada una.
- Levanta torres en las esquinas y junto a las puertas, donde se amontonan los atacantes.
