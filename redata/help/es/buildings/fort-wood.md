---
title: Fuerte
order: 10
translation-of: 10908c932ed4
---

# Fuerte

<!-- gen:icon -->
![Fuerte](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 700 madera, 70 oro |
| Tiempo de construcción | 40 s |
| Solidez (estado del edificio) | 400 |
| Ataque a distancia | 15 por flecha |
| Coste de reparación | 700 madera, 70 oro |
| Campo de visión | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El fuerte es una posición de madera para diez hombres. Con guarnición, dispara a los enemigos de alrededor y repone la munición de tus arqueros. Necesita la [investigación del fuerte](../upgrades/fort-wood.md) en la casa de los gremios y un cuartel, y se puede reconstruir en piedra como [fortaleza santa](fort-stone.md).

## Efecto <!-- #what-it-does -->

- **Guarnición:** dentro caben 10 de tus unidades, a pie o a caballo, también campesinos (pero no máquinas de asedio ni carretas). Selecciónalas y haz clic derecho en el edificio ([Guarnecer](../commands/garrison.md)).
- **Disparo:** solo dispara mientras haya alguien dentro. Cada 5 segundos más o menos, cada arquero de dentro dispara una flecha y cada mosquetero una bala (25 de daño). Las demás tropas se refugian, pero no disparan hasta que la catedral investiga la [ballesta](../upgrades/crossbow.md): a partir de entonces disparan todos los que están dentro.
- **Alcance y daño:** el alcance es el campo de visión del edificio (18, unos 90 m, un poco más desde un terreno elevado). Solo apunta a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 15 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Órdenes:** [Atacar (fuerte)](../commands/fort-attack.md) elige un objetivo a su alcance; [No disparar](../commands/hold-fire.md) detiene los disparos y [Disparar a discreción](../commands/fire-at-will.md) los reanuda.
- **Salida:** [Sacar la guarnición](../commands/ungarrison.md) hace salir a todos, que forman un círculo de 10 m alrededor; [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md), solo a los que no disparan. Cuando cae por debajo del 10 % de su solidez, todos los que están dentro salen corriendo ilesos.
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).
- **Mejora:** [Mejora a fortaleza santa](../upgrades/upgrade-to-stone-fort.md) tras investigar el [Escudo de Dios](../upgrades/masonry.md): 20 plazas, solidez 900.

## Defensa <!-- #defence -->

- **Solidez:** 400.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 7,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** [Convertir la torre de vigilancia en fuerte](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Fuerte (investigación)](../upgrades/fort-wood.md)
- construir: [Cuartel](barracks-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Mejora a fortaleza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Atacar (fuerte)](../commands/fort-attack.md)
- [Sacar la guarnición](../commands/ungarrison.md)
- [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Guarnécelo con arqueros o mosqueteros: las demás tropas solo se refugian (hasta que investigues la ballesta).
- Diez arqueros son diez flechas cada 5 segundos contra cinco objetivos.
- Los arqueros y las máquinas de asedio que combaten a su lado siempre tienen munición.
- [Mejora a fortaleza santa](../upgrades/upgrade-to-stone-fort.md) tras investigar el [Escudo de Dios](../upgrades/masonry.md).
