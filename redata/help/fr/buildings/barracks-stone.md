---
title: Caserne
order: 10
translation-of: 7d6ac3918cf0
---

# Caserne

<!-- gen:icon -->
![Caserne](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 50 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 200 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The barracks trains foot soldiers: archers and spearmen from the start, then pikemen, men at arms, Imperial archers and gunners as you research them. It also unlocks the Armoury, the Training Dummy, the Watch Tower and the Fort.

## Effet <!-- #what-it-does -->

- **Trains** foot soldiers, one after another from its queue (see the list below).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new recruits start training at once.

## Défense <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Archer](../units/archer.md), [Lancier](../units/spearman.md), [Homme d'armes](../units/pikeman.md), [Archer impérial](../units/celestial-archer.md), [Piquier impérial](../units/man-at-arms.md), [Mousquetaire](../units/gunner.md), [Mousquetaire à baïonnette](../units/gunner-bayonet.md)
- **Sa construction débloque :** [Armurerie](armoury-stone.md), [Fort](fort-wood.md), [Mannequin d'entraînement](training-dummy.md), [Tour de guet](watch-tower.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Build it early; a few archers and spearmen deter the first raids.
- Put it where your archers fight from: it refills their arrows.
- Two or three Training Dummies next to it give every recruit some experience.
