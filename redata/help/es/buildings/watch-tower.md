---
title: Torre de vigilancia
order: 10
translation-of: f804f876f2a9
---

# Torre de vigilancia

<!-- gen:icon -->
![Torre de vigilancia](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 madera |
| Tiempo de construcción | 15 s |
| Solidez (estado del edificio) | 150 |
| Ataque a distancia | 18 por flecha |
| Coste de reparación | 400 madera |
| Campo de visión | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La torre de vigilancia es un puesto de vigía aislado, de madera. Ve lejos, te avisa de los enemigos y, con tropas dentro, les dispara. Necesita un cuartel y se puede convertir en un [fuerte](fort-wood.md).

## Efecto <!-- #what-it-does -->

- **Guarnición:** dentro caben 5 de tus unidades, a pie o a caballo, también campesinos (pero no máquinas de asedio ni carretas). Selecciónalas y haz clic derecho en el edificio ([Guarnecer](../commands/garrison.md)).
- **Disparo:** solo dispara mientras haya alguien dentro. Cada 5 segundos más o menos, cada arquero de dentro dispara una flecha y cada mosquetero una bala (28 de daño). Las demás tropas se refugian, pero no disparan hasta que la catedral investiga la [ballesta](../upgrades/crossbow.md): a partir de entonces disparan todos los que están dentro.
- **Alcance y daño:** el alcance es el campo de visión del edificio (15, unos 75 m, un poco más desde un terreno elevado). Solo apunta a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 18 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Órdenes:** [Atacar (fuerte)](../commands/fort-attack.md) elige un objetivo a su alcance; [No disparar](../commands/hold-fire.md) detiene los disparos y [Disparar a discreción](../commands/fire-at-will.md) los reanuda.
- **Salida:** [Sacar la guarnición](../commands/ungarrison.md) hace salir a todos, que forman un círculo de 10 m alrededor; [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md), solo a los que no disparan. Cuando cae por debajo del 10 % de su solidez, todos los que están dentro salen corriendo ilesos.
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).
- **Vigía:** te avisa cuando descubre enemigos, igual que un explorador.
- **Mejora:** [Convertir la torre de vigilancia en fuerte](../upgrades/upgrade-to-wooden-fort.md) la transforma en un [fuerte](fort-wood.md) (10 plazas, más solidez) cuando la casa de los gremios ha terminado la [investigación del fuerte](../upgrades/fort-wood.md).

## Defensa <!-- #defence -->

- **Solidez:** 150. Es débil para una posición defensiva: unos pocos disparos de asedio la derriban.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 7,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Cuartel](barracks-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Convertir la torre de vigilancia en fuerte](../upgrades/upgrade-to-wooden-fort.md)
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

- Una torre de vigilancia vacía no dispara. Mete en ella cinco arqueros.
- Pon una en cada acceso a una aldea alejada: su aviso te da tiempo.
- Constrúyela en terreno elevado: ve y dispara más lejos, y sus flechas pegan más fuerte.
- [Convertir la torre de vigilancia en fuerte](../upgrades/upgrade-to-wooden-fort.md) está disponible tras la investigación del fuerte en la casa de los gremios.
