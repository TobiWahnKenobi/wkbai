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
| Costo | 20 oro |
| Punti vita | 120 |
| Armatura | 8 (fronte 10, fianchi 5, retro 2) |
| Attacco corpo a corpo | 25 ogni 3 s |
| Velocità | 3 |
| Raggio visivo | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The mercenary is paid in gold only (20 gold at the [Tavern](../buildings/tavern-wood.md)) and eats no food, which makes it useful when food is short. It is heavy infantry with 120 hit points, a 25-point blow every 3 seconds and armour 10 from the front, 5 on the sides and 2 from behind. It can also set buildings on fire.

## Abilità <!-- #abilities -->

- **[Arson Attack](../commands/arson.md):** the mercenary stands at an enemy building for 15 seconds and sets it alight. If it is interrupted, nothing burns. A fresh fire takes 5 structure at once and then keeps burning, growing stronger and spreading to buildings within 25 m until peasants put it out. A formation that is given the order breaks up and every member sets a fire.

## Forte contro <!-- #strong-against -->

- **Buildings**, through arson: fire does far more than its 0.1 structure damage a blow.
- **Light foot**: 23 a blow to an [Archer](archer.md) or [Gunner](gunner.md).

## Debole contro <!-- #weak-against -->

- **Regular heavy infantry.** It does 17 every 3 seconds to a [Spearman](spearman.md); the spearman does 20 every 2.5 seconds back.
- **Cavalry**: a [Knight](knight.md) does 19 a blow and the mercenary only 13 back.
- **The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md)**: idle mercenaries flee from them.
- It sees little (sight 3) and is slow (speed 3).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Taverna](../buildings/tavern-wood.md)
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
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Interrogare](../commands/interrogate.md)
- [Appiccare il fuoco](../commands/arson.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
- Use them to burn outlying enemy buildings while your army keeps the enemy busy.
- Pair them with faster units that spot for them.
