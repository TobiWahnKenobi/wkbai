---
title: Súcubo
order: 10
translation-of: 80f8b0ba334f
---

# Súcubo

<!-- gen:icon -->
![Súcubo](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 3,6 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The succubus is a Pagan temptress from the [Henge](../buildings/henge.md), for 100 food and 50 gold. She goes about disguised as a peasant woman, steals enemy soldiers, drives them into a frenzy and turns peasants into heretics. She has 100 hit points and a 15-point blow, and doesn't show on the minimap.

## Habilidades <!-- #abilities -->

- **Charge:** her spells use a charge bar of 60, which refills by about 1 a second. Every spell has a range of 50 m and takes effect 4 seconds after she casts it.
- **[Charm](../commands/charm.md)** (45 charge): an enemy soldier becomes yours for good. Most troops can be charmed, knights included; holy units, clergy, the Archangel, elementals, succubi and the Undead Legion can't.
- **[Berserker Rage](../commands/make-baresark.md)** (60 charge): up to four soldiers near her, those closest to the target first, go berserk for 50 seconds. They leave their owner's control and attack every unit around them, friend or foe, with a quarter more hit points, damage and attack speed but a quarter less armour. Then they go back to their owner. Soldiers of any side can be caught, so keep your own troops away. Peasants can't be driven berserk.
- **[Possess](../commands/possess.md)** (needs a full bar): an enemy peasant becomes yours, disguised as a peasant. It can [spread heresy](../commands/become-heretic.md): enemy peasants within 50 m stop work and kneel around it until a priest burns it.
- **[Desecrate](../commands/desecrate.md):** standing at an enemy [Cathedral](../buildings/cathedral-stone.md), she drains the charge it builds up for Acts of God.
- **Disguise:** an enemy [Priest](priest.md), Bishop, Inquisitor, High Priestess, Arch Druid or spy that sees her unmasks her; she disguises herself again when none of them can see her.
- **Spells fail** on targets within 50 m of their own side's holy units or temple buildings (priests, monks, Holy Warriors, Arch Druids, Churches, Cathedrals, Monasteries and the like). The charge is spent all the same.

## Fuerte contra <!-- #strong-against -->

- **Expensive enemy soldiers**, which she charms one at a time from 50 m.
- **Massed enemy troops** that a Berserker Rage turns on each other.
- **The enemy economy**, through possessed peasants and heresy.

## Débil contra <!-- #weak-against -->

- **Clergy**, which unmask her and make her spells fail; an exorcism does 100 to her, a whole succubus.
- **Any soldier that reaches her**: she has 100 hit points and armour 5.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Profanar](../commands/desecrate.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Furia berserker](../commands/make-baresark.md)
- [Poseer](../commands/possess.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Hechizar](../commands/charm.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Charm](../commands/charm.md) the enemy's best units, away from his priests and churches.
- Cast [Berserker Rage](../commands/make-baresark.md) into the middle of an enemy army, with your own men out of the way.
- Possess peasants at the edge of the enemy town and set them preaching.
- To stop a succubus, keep a priest with your army: she can't hide from him and her spells fail near him.
