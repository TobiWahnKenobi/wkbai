---
title: Arciere
order: 10
translation-of: 45c589690648
---

# Arciere

<!-- gen:icon -->
![Arciere](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 60 cibo, 20 legna |
| Consumo di cibo | 1 |
| Punti vita | 50 |
| Armatura | 6 (fronte 2, fianchi 1, retro 0) |
| Attacco corpo a corpo | 15 ogni 1,5 s |
| Attacco a distanza | 15 ogni 3,2 s, gittata 70 m |
| Velocità | 5,5 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The archer is the basic missile soldier: 60 food and 20 wood at the [Barracks](../buildings/barracks-stone.md), no research needed. It shoots 15-point arrows every 3.2 seconds out to 70 m, but has only 50 hit points and armour 2 at the front, 0 at the rear.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Caserma](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Scoccare una freccia](../commands/fire-arrow.md)
- [Mangiare carogne](../commands/eat-carrion.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fire Arrow](../commands/fire-arrow.md):** 15 damage, about one arrow every 3.2 s, range 70 m. When it cannot see its target directly it lobs the arrow over walls and hills, less accurately.
- **Ammunition:** 6 arrows. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One arrow takes about 14 s to come back on its own.
- **Flaming arrows.** After [Flaming Arrow](../upgrades/flaming-arrow.md) (at the [Guildhall](../buildings/guildhall-stone.md)), archers shoot burning arrows by themselves at buildings, ships and explosive carts. A burning arrow uses two arrows' worth of ammunition. A building it hits may catch fire, depending on its fire proofing, and fire spreads to buildings within 25 m.
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 30 m from approaching enemies, shooting as it goes.
- **[Take Cart](../commands/take-cart.md)** and **[Eat Carrion](../commands/eat-carrion.md)** (a hurt archer can eat mutton).

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Unarmoured troops.** An arrow does 14 to a peasant or a javelin rider, 13 to an archer or a gunner, 13 to a mounted huntress.
- **Gunners**: the game rates archers better against gunners than the other way round, and archers can shoot over cover, which gunners cannot.
- **Cavalry from the side or behind**: 10 into a knight's flank, 14 into its rear, against 3 at the front.

## Debole contro <!-- #weak-against -->

- **Armour from the front.** A knight's front takes 3, a [Man-at-Arms](pikeman.md) 3, an [Imperial Pikeman](man-at-arms.md) 1.
- **Anything with arrow armour.** Siege engines, clerics, supply wagons, elementals, the Behemoth, Abaddon and the Archangel take only a quarter of an arrow's damage: against a mangonel's front that is nothing.
- **Heavy cavalry.** A knight kills an archer in two blows (27 each); every kind of heavy cavalry is rated well against archers.

## Consigli <!-- #tips -->

- Put archers behind spearmen or pikemen and let them shoot over the line.
- Aim at flanks and rears; from the front, armoured troops barely notice arrows.
- Keep a Supply Wagon near them in long fights; 6 arrows run out fast.
- Use gunners or engines, not archers, against siege weapons.
