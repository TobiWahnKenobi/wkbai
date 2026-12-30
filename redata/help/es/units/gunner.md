---
title: Mosquetero
order: 10
translation-of: 45b44ca213fc
---

# Mosquetero

<!-- gen:icon -->
![Mosquetero](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 15 oro |
| Consumo de comida | 1 |
| Puntos de vida | 50 |
| Armadura | 6 (frente 2, costados 1, retaguardia 0) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Ataque a distancia | 20 cada 4,2 s, alcance 70 m |
| Daño a edificios | 1 por proyectil |
| Velocidad | 5,5 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The gunner fires a musket for 20 damage about every 4 seconds, out to 70 m. It costs 100 food and 15 gold at the [Barracks](../buildings/barracks-stone.md) and needs [Bombard Upgrade](../upgrades/gunpowder.md), [Gunpowder](../upgrades/celestial-gunpowder.md) or a [University](../buildings/university.md). It is hidden once you take a pure path (Statue of the Archangel or Wickerman). It has 50 hit points and armour 2 at the front.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Cuartel](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (investigación)](../upgrades/gunpowder.md) o [Pólvora](../upgrades/celestial-gunpowder.md) o construir: [Universidad](../buildings/university.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](../buildings/michael-statue.md) o [El Hombre de mimbre](../buildings/wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Fuego (bala)](../commands/fire-bullet.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 20 damage, one shot every 3.4-5 s, range 70 m. It needs a clear line of sight: it does not fire over walls or hills.
- **Bullets go through arrow armour.** Siege engines, clerics and monsters that shrug off arrows take full damage from bullets.
- **Ammunition:** 16 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)).
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 40 m from approaching enemies.
- **[Take Cart](../commands/take-cart.md).**
- The [Bayonet](../upgrades/upgrade-to-bayonet.md) research turns every gunner into a [Gunner (with Bayonet)](gunner-bayonet.md).

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Siege engines and clerics.** 15 a bullet to a mangonel, a bombard or a bishop, where an arrow does nothing.
- **Light troops**: 18 to an archer, 19 to a peasant or a javelin rider.
- **Armour, better than arrows do**: 8 to a knight's or a [Man-at-Arms](pikeman.md)'s front, against 3 for an arrow.

## Débil contra <!-- #weak-against -->

- **Archers**: the game rates archers better against gunners than the other way round, and archers can shoot over cover while the gunner needs a clear view.
- **Heavy cavalry.** A knight does 27 a blow: two blows. Heavy cavalry is rated well against all missile troops.
- **The heaviest armour**: 2 to a [Warrior of the Sun](pagan-pikeman.md), 1 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md).

## Consejos <!-- #tips -->

- Gunners are fragile (50 hit points): keep them behind a line.
- Use them against what arrows cannot hurt: engines, clerics and arrow-armoured monsters.
- Give them open ground; behind a hedge or a crest they will not fire.
