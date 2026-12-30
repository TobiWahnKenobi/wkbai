---
title: Torre di guardia
order: 10
translation-of: f804f876f2a9
---

# Torre di guardia

<!-- gen:icon -->
![Torre di guardia](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 400 legna |
| Tempo di costruzione | 15 s |
| Solidità (stato dell'edificio) | 150 |
| Attacco a distanza | 18 per freccia |
| Costo di riparazione | 400 legna |
| Raggio visivo | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The watch tower is a lone wooden lookout. It sees far, warns you of enemies and, with troops inside, shoots at them. It needs a Barracks and can be upgraded into a [Fort](fort-wood.md).

## Effetto <!-- #what-it-does -->

- **Garrison:** 5 of your units fit inside, foot or horse, peasants too (not siege engines or carts). Select them and right-click it ([Garrison](../commands/garrison.md)).
- **Shooting:** it shoots only while someone is inside. About every 5 seconds each archer inside looses an arrow and each gunner fires a bullet (28 damage). Other troops shelter but don't shoot, until the Cathedral's [Crossbow](../upgrades/crossbow.md) research: from then on everyone inside shoots.
- **Range and damage:** its range is its sight (15, about 75 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 18 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Orders:** [Attack (Fort)](../commands/fort-attack.md) picks a target in range; [Hold Fire](../commands/hold-fire.md) stops it shooting, [Fire at Will](../commands/fire-at-will.md) starts it again.
- **Leaving:** [Ungarrison](../commands/ungarrison.md) lets everyone out into a ring 10 m around it; [Ungarrison Hand to Hand Defenders](../commands/ungarrison-hand-to-hand-units.md) only those who don't shoot. When it falls below 10% of its strength, everyone inside runs out unhurt.
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Lookout:** it alerts you when it spots enemies, like a scout.
- **Upgrade:** [Upgrade Watch Tower to Fort](../upgrades/upgrade-to-wooden-fort.md) turns it into a [Fort](fort-wood.md) (10 places, more strength), once the Guildhall has the [Fort Upgrade](../upgrades/fort-wood.md).

## Difesa <!-- #defence -->

- **Strength:** 150. Weak for a strongpoint: a few siege shots bring it down.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Caserma](barracks-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Ricerche qui:** [Trasformare la torre di guardia in forte](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Attaccare (forte)](../commands/fort-attack.md)
- [Far uscire il presidio](../commands/ungarrison.md)
- [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- An empty watch tower doesn't shoot. Put five archers in it.
- Put one on each approach to an outlying Village: its warning buys time.
- Build it on high ground: it sees and shoots further, and its arrows hit harder.
- [Upgrade Watch Tower to Fort](../upgrades/upgrade-to-wooden-fort.md) after the Guildhall's fort research.
