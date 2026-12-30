---
title: Chiesa
order: 10
translation-of: 154c2afb317b
---

# Chiesa

<!-- gen:icon -->
![Chiesa](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 250 legna |
| Tempo di costruzione | 40 s |
| Solidità (stato dell'edificio) | 500 |
| Costo di riparazione | 275 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The church is the first Imperial building: it trains priests and lets peasants and soldiers shelter inside. Building it sets you on the Imperial path: Pagan buildings and units are no longer offered.

## Effetto <!-- #what-it-does -->

- **Prayer.** On every seventh delivery a peasant rests; on the way back he visits a church of yours or an ally's within 50 m, prays, and from then on carries 12 instead of 10 ([church and maypole](../mechanics/peasants-and-work.md#church-and-maypole)). Selecting it shows the 50 m.
- **Piety.** Post one [Priest](../units/priest.md), [Bishop](../units/bishop.md) or [Inquisitor](../units/inquisitor.md) at it with [Pray](../commands/pray-at-church.md): peasants who pray there then carry 13, 14 or 15.
- **Shelter:** 20 places for your units. They don't shoot from it. Peasants run here when you ring the bell, if it is the nearest building with room.
- **Trains** priests.

## Difesa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Sacerdote](../units/priest.md)
- **Costruirlo sblocca:** [Monastero](monastery.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Far uscire il presidio](../commands/ungarrison.md)
- [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Trova: sacerdoti](../commands/priest-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Think before you build it: it closes the Pagan path for the rest of the game.
- Build it close to where your peasants work, so they pass it on their day of rest.
- A bishop praying there is worth two more goods per trip for every peasant who visits.
- Unlocks the Monastery.
