---
title: Guerrero santo
order: 10
translation-of: 8a8197dd9685
---

# Guerrero santo

<!-- gen:icon -->
![Guerrero santo](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 20 oro |
| Consumo de comida | 2 |
| Puntos de vida | 180 |
| Armadura | 12 (frente 16, costados 9, retaguardia 6) |
| Ataque cuerpo a cuerpo | 37 cada 2,5 s |
| Velocidad | 8,5 |
| Campo de visión | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The Holy Warrior is a holy knight from the [Holy Chapter](../buildings/holy-chapter.md): 180 hit points, a 37-point blow every 2.5 seconds, speed 8.5 and good armour all round (16 at the front, 9 on the sides, 6 behind), for 100 food and 20 gold. It is heavy cavalry that also heals and fights demons.

## Habilidades <!-- #abilities -->

- **[Heal](../commands/monastic-knight-heal.md):** costs 10 charge a second and heals one ally within 5 m by 15 hit points a second (25 after [Surgery](../upgrades/surgery.md)). A full charge bar (30) gives three ticks, 45 hit points. When the patient is whole it moves on to the nearest wounded ally within 30 m. Siege engines and other repairable units can't be healed this way.
- **Heals itself** when it stands idle, hurt and with no enemy within 30 m, as long as it has charge.
- **[Exorcise Demons](../commands/exorcism.md):** 20 damage to a demonic unit within 70 m, shared with the target's demonic comrades within 10 m. It costs 15 charge.
- **Holy protection:** enemy spells fail on your units within 50 m of a Holy Warrior (Charm, Possess, Berserker Rage). It can't be charmed itself.
- The charge bar refills by about 1 a second.

## Fuerte contra <!-- #strong-against -->

- **Archers and gunners**: 35 a blow to an [Archer](archer.md); 32 to a [Mangonel](mangonel.md).
- **Missiles**: arrows do little through armour 16 (an [Archer](archer.md) does 1, a [Huntress of the Dawn](pagan-archer.md) 4).
- **Pagan casters and demons** such as the [Succubus](succubus.md), which it hits hard and whose spells it blocks.

## Débil contra <!-- #weak-against -->

- **Formed pikes from the front**: a [Warrior of the Sun](pagan-pikeman.md) does 24 a blow, and a formed line makes it break off after one blow unless it is in a Wedge.
- **Monsters and giants**: a [Stone Elemental](stone-elemental-large.md) or the [Imperial War Elephant](war-elephant.md) outclass it.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Santo capítulo](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Santo capítulo](../buildings/holy-chapter.md)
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
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repartir raciones (barón Artos, formación)](../commands/artos-formation-supply.md)
- [Curar](../commands/monastic-knight-heal.md)
- [Exorcizar demonios](../commands/exorcism.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Use [Heal](../commands/monastic-knight-heal.md) between fights to patch up the army; leave it idle out of reach of the enemy and it heals itself.
- Ride with your army against Pagans: its presence makes enemy succubus spells fail.
- Charge archers and engines in a [Wedge](../commands/formation.md) for a triple first blow.
