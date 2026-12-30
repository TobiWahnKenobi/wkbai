---
title: Guerriero santo
order: 10
translation-of: 8a8197dd9685
---

# Guerriero santo

<!-- gen:icon -->
![Guerriero santo](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 20 oro |
| Consumo di cibo | 2 |
| Punti vita | 180 |
| Armatura | 12 (fronte 16, fianchi 9, retro 6) |
| Attacco corpo a corpo | 37 ogni 2,5 s |
| Velocità | 8,5 |
| Raggio visivo | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The Holy Warrior is a holy knight from the [Holy Chapter](../buildings/holy-chapter.md): 180 hit points, a 37-point blow every 2.5 seconds, speed 8.5 and good armour all round (16 at the front, 9 on the sides, 6 behind), for 100 food and 20 gold. It is heavy cavalry that also heals and fights demons.

## Abilità <!-- #abilities -->

- **[Heal](../commands/monastic-knight-heal.md):** costs 10 charge a second and heals one ally within 5 m by 15 hit points a second (25 after [Surgery](../upgrades/surgery.md)). A full charge bar (30) gives three ticks, 45 hit points. When the patient is whole it moves on to the nearest wounded ally within 30 m. Siege engines and other repairable units can't be healed this way.
- **Heals itself** when it stands idle, hurt and with no enemy within 30 m, as long as it has charge.
- **[Exorcise Demons](../commands/exorcism.md):** 20 damage to a demonic unit within 70 m, shared with the target's demonic comrades within 10 m. It costs 15 charge.
- **Holy protection:** enemy spells fail on your units within 50 m of a Holy Warrior (Charm, Possess, Berserker Rage). It can't be charmed itself.
- The charge bar refills by about 1 a second.

## Forte contro <!-- #strong-against -->

- **Archers and gunners**: 35 a blow to an [Archer](archer.md); 32 to a [Mangonel](mangonel.md).
- **Missiles**: arrows do little through armour 16 (an [Archer](archer.md) does 1, a [Huntress of the Dawn](pagan-archer.md) 4).
- **Pagan casters and demons** such as the [Succubus](succubus.md), which it hits hard and whose spells it blocks.

## Debole contro <!-- #weak-against -->

- **Formed pikes from the front**: a [Warrior of the Sun](pagan-pikeman.md) does 24 a blow, and a formed line makes it break off after one blow unless it is in a Wedge.
- **Monsters and giants**: a [Stone Elemental](stone-elemental-large.md) or the [Imperial War Elephant](war-elephant.md) outclass it.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Santo capitolo](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Santo capitolo](../buildings/holy-chapter.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](../buildings/maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Distribuire razioni (barone Artos, formazione)](../commands/artos-formation-supply.md)
- [Curare](../commands/monastic-knight-heal.md)
- [Esorcizzare i demoni](../commands/exorcism.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Use [Heal](../commands/monastic-knight-heal.md) between fights to patch up the army; leave it idle out of reach of the enemy and it heals itself.
- Ride with your army against Pagans: its presence makes enemy succubus spells fail.
- Charge archers and engines in a [Wedge](../commands/formation.md) for a triple first blow.
