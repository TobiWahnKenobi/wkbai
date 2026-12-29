---
title: Befestigter Turm
order: 10
translation-of: d2e8583d5591
---

# Befestigter Turm

<!-- gen:facts -->
```facts
blueprint: Unaligned Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| Festigkeit (Zustand des Gebäudes) | 400 |
| Fernkampfangriff | 15 per arrow |
| Sichtweite | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

A Fortified Tower is a section of a Fortified Wall raised into a tower ([Upgrade to Fortified Tower](../upgrades/upgrade-to-unaligned-tower.md)). Troops garrisoned inside shoot from it.

## Was es bewirkt <!-- #what-it-does -->

- **Garrison:** 5 of your units fit inside, foot or horse, peasants too (not siege engines or carts). Select them and right-click it ([Garrison](../commands/garrison.md)).
- **Shooting:** it shoots only while someone is inside. About every 5 seconds each archer inside looses an arrow. Other troops shelter but don't shoot, until the Cathedral's [Crossbow](../upgrades/crossbow.md) research: from then on everyone inside shoots.
- **Range and damage:** its range is its sight (19, about 95 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 15 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Orders:** [Attack (Fort)](../commands/fort-attack.md) picks a target in range; [Hold Fire](../commands/hold-fire.md) stops it shooting, [Fire at Will](../commands/fire-at-will.md) starts it again.
- **Leaving:** [Ungarrison](../commands/ungarrison.md) lets everyone out into a ring 10 m around it. When it falls below 10% of its strength, everyone inside runs out unhurt.
- **Made from a wall:** a tower is a wall section raised by research at that section. It blocks like the wall around it.

## Verteidigung <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Entsteht aus:** [Mauer zum befestigten Turm ausbauen](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Angreifen (Fort)](../commands/fort-attack.md)
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- An empty tower doesn't shoot: put five archers in each.
- Raise towers at corners and next to gates, where attackers bunch up.
