---
title: Bombarda
order: 10
translation-of: 0060df1fe37a
---

# Bombarda

<!-- gen:icon -->
![Bombarda](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 100 madera, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,5, retaguardia 0,5) |
| Ataque a distancia | 45 cada 10 s, alcance 150 m |
| Daño a edificios | 50 por proyectil |
| Velocidad | 3,7 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The bombard is an early cannon: 45 damage (50 to buildings) every 10 seconds or so, from 20 m out to about 150 m. It needs [Bombard Upgrade](../upgrades/gunpowder.md) and is hidden once you take a pure path. It has only 100 hit points, armour 5 at the front and almost none behind, and starts on Hold Fire.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (investigación)](../upgrades/gunpowder.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](../buildings/michael-statue.md) o [El Hombre de mimbre](../buildings/wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Fuego (bombarda)](../commands/fire-bombard.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Fire (Bombard)](../commands/fire-bombard.md):** 45 damage and 50 structure damage, one shot every 8-12 s. It picks targets by itself out to about 140 m and fires from up to 150 m. It cannot hit anything closer than 20 m. Every unit within 8 m of the hit, yours included, takes a tenth of the damage.
- **Ammunition:** 3 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One shot takes about 43 s to come back on its own.
- **[Hold Fire](../commands/hold-fire.md):** it starts with fire held; give it [Fire at Will](../commands/fire-at-will.md) or a target.
- **Arrow armour:** arrows and javelins do only a quarter of their damage. It cannot climb slopes steeper than 30°.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Towers, forts and buildings**: 50 structure a shot from outside their range.
- **Heavy targets.** A ball does 33 to a knight, 30 to an [Imperial Pikeman](man-at-arms.md) and still 20 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md), where arrows do nothing.
- **Archers**: their arrows do it nothing from the front.

## Débil contra <!-- #weak-against -->

- **Cavalry and anything that gets close.** Inside 20 m it cannot fire; a knight does 24 a blow and it has 100 hit points. Every kind of cavalry and infantry is rated well against it.
- **Gunners**: 15 a bullet.

## Consejos <!-- #tips -->

- Shell towers and forts from a safe distance.
- Bring a [Supply Wagon](supply-wagon.md): three shots go fast, and refilling alone is slow.
- Guard it with pikes or spears against cavalry.
