---
title: Fortaleza santa
order: 10
translation-of: efe8843ca555
---

# Fortaleza santa

<!-- gen:icon -->
![Fortaleza santa](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 1000 madera, 150 oro |
| Tiempo de construcción | 60 s |
| Solidez (estado del edificio) | 900 |
| Ataque a distancia | 20 por flecha |
| Coste de reparación | 1000 madera, 150 oro |
| Campo de visión | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La fortaleza santa es la posición aislada más fuerte: solidez 900, sitio para 20 hombres y el mayor alcance de todos los edificios (campo de visión 23). Necesita el [Escudo de Dios](../upgrades/masonry.md) y no se ofrece en la senda pagana.

## Efecto <!-- #what-it-does -->

- **Guarnición:** dentro caben 20 de tus unidades, a pie o a caballo, también campesinos (pero no máquinas de asedio ni carretas). Selecciónalas y haz clic derecho en el edificio ([Guarnecer](../commands/garrison.md)).
- **Disparo:** solo dispara mientras haya alguien dentro. Cada 5 segundos más o menos, cada arquero de dentro dispara una flecha y cada mosquetero una bala (30 de daño). Las demás tropas se refugian, pero no disparan hasta que la catedral investiga la [ballesta](../upgrades/crossbow.md): a partir de entonces disparan todos los que están dentro.
- **Alcance y daño:** el alcance es el campo de visión del edificio (23, unos 115 m, un poco más desde un terreno elevado). Solo apunta a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 20 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Órdenes:** [Atacar (fuerte)](../commands/fort-attack.md) elige un objetivo a su alcance; [No disparar](../commands/hold-fire.md) detiene los disparos y [Disparar a discreción](../commands/fire-at-will.md) los reanuda.
- **Salida:** [Sacar la guarnición](../commands/ungarrison.md) hace salir a todos, que forman un círculo de 10 m alrededor; [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md), solo a los que no disparan. Cuando cae por debajo del 10 % de su solidez, todos los que están dentro salen corriendo ilesos.
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).

## Defensa <!-- #defence -->

- **Solidez:** 900.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 1 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** [Mejora a fortaleza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Escudo de Dios](../upgrades/masonry.md)
- [Fuerte (investigación)](../upgrades/fort-wood.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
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

- Llénala de arqueros o mosqueteros: veinte tiradores hacen veinte disparos cada 5 segundos.
- Tras investigar la [ballesta](../upgrades/crossbow.md) disparan todos los que están dentro, no solo los arqueros.
- Constrúyela donde se reúnen tus ejércitos: les repone la munición.
