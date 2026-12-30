---
title: Fortezza santa
order: 10
translation-of: efe8843ca555
---

# Fortezza santa

<!-- gen:icon -->
![Fortezza santa](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 1000 legna, 150 oro |
| Tempo di costruzione | 60 s |
| Solidità (stato dell'edificio) | 900 |
| Attacco a distanza | 20 per freccia |
| Costo di riparazione | 1000 legna, 150 oro |
| Raggio visivo | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The Holy Fortress is the strongest lone strongpoint: strength 900, room for 20 men and the longest reach of any building (sight 23). It needs [Shield of God](../upgrades/masonry.md) and is not offered on the Pagan path.

## Effetto <!-- #what-it-does -->

- **Garrison:** 20 of your units fit inside, foot or horse, peasants too (not siege engines or carts). Select them and right-click it ([Garrison](../commands/garrison.md)).
- **Shooting:** it shoots only while someone is inside. About every 5 seconds each archer inside looses an arrow and each gunner fires a bullet (30 damage). Other troops shelter but don't shoot, until the Cathedral's [Crossbow](../upgrades/crossbow.md) research: from then on everyone inside shoots.
- **Range and damage:** its range is its sight (23, about 115 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 20 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Orders:** [Attack (Fort)](../commands/fort-attack.md) picks a target in range; [Hold Fire](../commands/hold-fire.md) stops it shooting, [Fire at Will](../commands/fire-at-will.md) starts it again.
- **Leaving:** [Ungarrison](../commands/ungarrison.md) lets everyone out into a ring 10 m around it; [Ungarrison Hand to Hand Defenders](../commands/ungarrison-hand-to-hand-units.md) only those who don't shoot. When it falls below 10% of its strength, everyone inside runs out unhurt.
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).

## Difesa <!-- #defence -->

- **Strength:** 900.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 1% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** [Potenziamento a fortezza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Scudo di Dio](../upgrades/masonry.md)
- [Forte (ricerca)](../upgrades/fort-wood.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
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

- Fill it with archers or gunners: twenty shooters loose twenty shots every 5 seconds.
- The [Crossbow](../upgrades/crossbow.md) research makes everyone inside shoot, not only archers.
- Build it where your armies gather: it refills their ammunition.
