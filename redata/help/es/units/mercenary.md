---
title: Mercenario
order: 10
translation-of: 8ab09b0dc874
---

# Mercenario

<!-- gen:icon -->
![Mercenario](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 20 oro |
| Puntos de vida | 120 |
| Armadura | 8 (frente 10, costados 5, retaguardia 2) |
| Ataque cuerpo a cuerpo | 25 cada 3 s |
| Velocidad | 3 |
| Campo de visión | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The mercenary is paid in gold only (20 gold at the [Tavern](../buildings/tavern-wood.md)) and eats no food, which makes it useful when food is short. It is heavy infantry with 120 hit points, a 25-point blow every 3 seconds and armour 10 from the front, 5 on the sides and 2 from behind. It can also set buildings on fire.

## Habilidades <!-- #abilities -->

- **[Arson Attack](../commands/arson.md):** the mercenary stands at an enemy building for 15 seconds and sets it alight. If it is interrupted, nothing burns. A fresh fire takes 5 structure at once and then keeps burning, growing stronger and spreading to buildings within 25 m until peasants put it out. A formation that is given the order breaks up and every member sets a fire.

## Fuerte contra <!-- #strong-against -->

- **Buildings**, through arson: fire does far more than its 0.1 structure damage a blow.
- **Light foot**: 23 a blow to an [Archer](archer.md) or [Gunner](gunner.md).

## Débil contra <!-- #weak-against -->

- **Regular heavy infantry.** It does 17 every 3 seconds to a [Spearman](spearman.md); the spearman does 20 every 2.5 seconds back.
- **Cavalry**: a [Knight](knight.md) does 19 a blow and the mercenary only 13 back.
- **The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md)**: idle mercenaries flee from them.
- It sees little (sight 3) and is slow (speed 3).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Taberna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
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
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
- Use them to burn outlying enemy buildings while your army keeps the enemy busy.
- Pair them with faster units that spot for them.
