---
title: Asedio
order: 110
translation-of: d3fe60d2ce65
---

# Asedio <!-- #siege -->

Los edificios y los muros son resistentes. Una espada o una lanza solo hace **0,1** de daño estructural por golpe, así que un ejército sin máquinas de asedio puede tardar una eternidad con una sola casa. Para tomar una ciudad necesitas las herramientas adecuadas.

## Daño estructural <!-- #structural-damage -->

El daño a los edificios se cuenta aparte del daño a las unidades. Algunos ejemplos de los datos del juego:

| Atacante | Daño estructural |
|---|---|
| soldados, campesinos | 0,1 por golpe |
| [Zapador](../units/sapper.md) | 20 por golpe |
| [Ariete](../units/battering-ram.md), [bestia fomoriana](../units/rock-thrower.md) | 40 por golpe |
| Piedra de [mangonel](../units/mangonel.md) | 40 |
| Bala de [bombarda](../units/bombard.md) | 50 |
| Piedra de [trabuquete](../units/trebuchet.md) | 65 |
| [Lanzacohetes](../units/rocket-launcher.md) | 135 por golpe; los cohetes, 250 cerca de donde caen |
| [Elefante de guerra imperial](../units/war-elephant.md), elementales grandes | de 80 a 100 |
| [Arcángel](../units/michael.md), [Abadón](../units/abaddon.md) | 150 |

El fuego también causa un daño continuo ([edificios y construcción](buildings-and-construction.md#fire)).

## Máquinas de asedio <!-- #siege-engines -->

- **Alcance.** Las máquinas de asedio disparan lejos (un mangonel, 90 m; una bombarda, 150 m; un trabuquete, 160 m; los cohetes, 200 m), pero no aciertan a nada que esté cerca: 15 m para un mangonel, 20 m para un trabuquete o una bombarda, 25 m para los cohetes.
- **Preparación.** Un trabuquete se construye en el sitio y allí se queda: no puede moverse. Un lanzacohetes hay que engancharlo ([Enganchar](../commands/limber.md), 5 segundos) para moverlo y [emplazarlo](../commands/unlimber.md) para disparar. Los mangoneles y las bombardas disparan de inmediato.
- **Impacto en área.** Las piedras dañan a todos en un radio de 8 m de donde caen, también a tus hombres ([combate](combat.md#splash-and-friendly-fire)). También resultan heridos quienes construyen o reparan el edificio alcanzado.
- **El fuego griego** (investigación para el trabuquete) incendia los edificios en un radio de 10 m.
- **La munición** se agota; un [carro de suministros](../units/supply-wagon.md) la repone.
- **Protégelas.** Las máquinas de asedio son lentas y débiles de cerca. La caballería ligera y las tropas cuerpo a cuerpo acaban enseguida con una sin escolta.

## Cruzar los muros <!-- #getting-over-and-through-walls -->

- **[Torre de asedio](../units/siege-tower.md):** arrimada a un muro, permite que las tropas que lleva dentro [suban](../commands/scale-siege-tower.md) y bajen al otro lado.
- **Los [zapadores](../units/sapper.md)** excavan [minas explosivas](../buildings/explosive-mine.md) (se investigan en la armería) bajo muros y edificios y las hacen estallar. Un zapador enemigo puede [desactivar](../commands/defuse-mine.md) una mina.
- **Los [espías](../units/spy.md)** pueden prender fuego a los edificios ([Incendiar](../commands/arson.md)) y [volar las puertas](../commands/blow-open-gates.md).
- **Un camino cortado:** cuando los soldados no pueden llegar a su objetivo porque un muro o un edificio enemigo se interpone, atacan ese muro o ese edificio. Los arqueros y los mosqueteros le disparan.

## Defenderse <!-- #defending -->

- **Los muros** vienen con la ciudad. Las investigaciones de la casa de los gremios convierten tu empalizada en muros de piedra y después en los muros renacentistas e imperiales ([Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md), [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md)).
- **Las puertas fortificadas** dejan salir a tus tropas y mantienen a los enemigos delante del muro. Ábrelas y ciérralas desde su panel.
- **Las torres y los fuertes** disparan cuando tienen guarnición ([guarniciones](buildings-and-construction.md#garrisons)). La guarnición sale ilesa cuando su edificio baja del 10 %.
- **Repara** los muros con campesinos ([Reparar el muro](../commands/repair-wall.md)), incluso durante un ataque.

![Un trabuquete y varios mangoneles bombardean un muro de piedra mientras unos hombres de armas los protegen](shot:mech-siege-trebuchet)

> **wkbai.** Ni en el original ni en wkbai se puede caminar por lo alto de los muros: las tropas de la torre de asedio bajan al suelo al otro lado del muro.
