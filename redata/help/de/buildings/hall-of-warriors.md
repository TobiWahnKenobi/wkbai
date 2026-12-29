---
title: Halle der Krieger
order: 10
translation-of: 0e8f0bcb3b1d
---

# Halle der Krieger

<!-- gen:icon -->
![Halle der Krieger](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 50 Gold |
| Bauzeit | 80 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 400 Holz, 50 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Hall of Warriors trains the Pagan foot: spearwomen, archers and pikemen, and later the undead legion. It needs a Temple of the Moon and is not offered on the Imperial path.

## Was es bewirkt <!-- #what-it-does -->

- **Trains** the Pagan foot soldiers (see the list below).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new warriors start training at once.

## Verteidigung <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Mondtempel](black-mass.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Kriegerin der Morgenröte](../units/pagan-spearwoman.md), [Jägerin der Morgenröte](../units/pagan-archer.md), [Jägerin der Sonne](../units/pagan-archer-upgrade.md), [Krieger der Sonne](../units/pagan-pikeman.md), [Untote Legion](../units/undead-legion.md)
- **Der Bau schaltet frei:** [Jägerin der Morgenröte](../units/pagan-archer.md), [Kriegerin der Morgenröte](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- It needs the Temple of the Moon: protect that too, it also makes your Castle.
