---
title: Kaserne
order: 10
translation-of: 7d6ac3918cf0
---

# Kaserne

<!-- gen:icon -->
![Kaserne](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 50 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 200 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The barracks trains foot soldiers: archers and spearmen from the start, then pikemen, men at arms, Imperial archers and gunners as you research them. It also unlocks the Armoury, the Training Dummy, the Watch Tower and the Fort.

## Was es bewirkt <!-- #what-it-does -->

- **Trains** foot soldiers, one after another from its queue (see the list below).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new recruits start training at once.

## Verteidigung <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bogenschütze](../units/archer.md), [Speerkämpfer](../units/spearman.md), [Waffenknecht](../units/pikeman.md), [Imperialer Bogenschütze](../units/celestial-archer.md), [Imperialer Pikenier](../units/man-at-arms.md), [Musketier](../units/gunner.md), [Musketier mit Bajonett](../units/gunner-bayonet.md)
- **Der Bau schaltet frei:** [Waffenkammer](armoury-stone.md), [Fort](fort-wood.md), [Übungspuppe](training-dummy.md), [Wachturm](watch-tower.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Build it early; a few archers and spearmen deter the first raids.
- Put it where your archers fight from: it refills their arrows.
- Two or three Training Dummies next to it give every recruit some experience.
