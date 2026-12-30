---
title: Dragón a caballo
order: 10
translation-of: b80021e41b3e
---

# Dragón a caballo

<!-- gen:icon -->
![Dragón a caballo](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 20 oro |
| Consumo de comida | 1 |
| Puntos de vida | 120 |
| Armadura | 7 (frente 1, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 22 cada 2 s |
| Ataque a distancia | 20 cada 4 s, alcance 75 m |
| Velocidad | 12 |
| Campo de visión | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The Dragoon is a horseman with a firearm: speed 12, 120 hit points and a 20-point shot every 4 seconds out to 75 m, for 100 food and 20 gold at the [Stables](../buildings/stables.md). It needs [Gunpowder](../upgrades/celestial-gunpowder.md) and is not offered on the Pagan path. It is light cavalry, armoured almost nowhere (1 at the front, none elsewhere).

## Habilidades <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 13 shots on a full charge bar; the bar refills by about 1 a second, faster near a [Supply Wagon](supply-wagon.md). It needs a clear line of sight and won't fire over hills or walls.
- **Bullets are not arrows:** units that shrug off arrows (siege engines, priests, the Archangel) take a bullet's full damage less their armour.
- **[Skirmish](../commands/skirmish-mode.md):** when enemy heavy infantry, heavy cavalry or a fighting siege beast comes within about 37 m, it rides away to the far side and keeps shooting. It doesn't skirmish in a formation, or with your Palings or heavy infantry close in front of it. [Hold Ground](../commands/hold-ground.md) switches this off.
- **[Follow Next Unit Selected](../commands/follow.md)** keeps it next to another unit.

## Fuerte contra <!-- #strong-against -->

- **Slow heavy infantry**, which light cavalry rates as its ideal target: 12 a shot through a [Spearman](spearman.md)'s front, 19 in its back, and the spearman can't catch it.
- **Siege engines and priests**: 15 a shot to a [Mangonel](mangonel.md), where an archer does nothing.
- **Light foot**: 18 a shot to an [Archer](archer.md).

## Débil contra <!-- #weak-against -->

- **Heavy cavalry**: a [Knight](knight.md) does 28 a blow and kills it in five.
- **Any melee**: its own blow is 22, but with armour 1 it loses every close fight.
- **Archers**: an [Archer](archer.md) does 14 a shot.
- Hills, walls and woods that block its view.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Establo](../buildings/stables.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Pólvora](../upgrades/celestial-gunpowder.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](../buildings/maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Seguir a la siguiente unidad seleccionada](../commands/follow.md)
- [Interrogar](../commands/interrogate.md)
- [Fuego (bala)](../commands/fire-bullet.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Entrenarse](../commands/train.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Ride in, fire, ride out: it is a raider, not a line unit. Leave Skirmish on so it backs away from heavy troops by itself.
- Shoot enemy siege engines and clergy, which archers can hardly hurt.
- Keep your own spearmen near it to fend off cavalry.
