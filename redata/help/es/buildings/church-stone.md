---
title: Iglesia
order: 10
translation-of: 154c2afb317b
---

# Iglesia

<!-- gen:icon -->
![Iglesia](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 250 madera |
| Tiempo de construcción | 40 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 275 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The church is the first Imperial building: it trains priests and lets peasants and soldiers shelter inside. Building it sets you on the Imperial path: Pagan buildings and units are no longer offered.

## Efecto <!-- #what-it-does -->

- **Prayer.** On every seventh delivery a peasant rests; on the way back he visits a church of yours or an ally's within 50 m, prays, and from then on carries 12 instead of 10 ([church and maypole](../mechanics/peasants-and-work.md#church-and-maypole)). Selecting it shows the 50 m.
- **Piety.** Post one [Priest](../units/priest.md), [Bishop](../units/bishop.md) or [Inquisitor](../units/inquisitor.md) at it with [Pray](../commands/pray-at-church.md): peasants who pray there then carry 13, 14 or 15.
- **Shelter:** 20 places for your units. They don't shoot from it. Peasants run here when you ring the bell, if it is the nearest building with room.
- **Trains** priests.

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Sacerdote](../units/priest.md)
- **Construirlo desbloquea:** [Monasterio](monastery.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Sacar la guarnición](../commands/ungarrison.md)
- [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md)
- [Localizar sacerdotes](../commands/priest-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Think before you build it: it closes the Pagan path for the rest of the game.
- Build it close to where your peasants work, so they pass it on their day of rest.
- A bishop praying there is worth two more goods per trip for every peasant who visits.
- Unlocks the Monastery.
