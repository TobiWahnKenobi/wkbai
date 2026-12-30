---
title: Caserma
order: 10
translation-of: 7d6ac3918cf0
---

# Caserma

<!-- gen:icon -->
![Caserma](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 50 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 200 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The barracks trains foot soldiers: archers and spearmen from the start, then pikemen, men at arms, Imperial archers and gunners as you research them. It also unlocks the Armoury, the Training Dummy, the Watch Tower and the Fort.

## Effetto <!-- #what-it-does -->

- **Trains** foot soldiers, one after another from its queue (see the list below).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new recruits start training at once.

## Difesa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Arciere](../units/archer.md), [Lanciere](../units/spearman.md), [Armigero](../units/pikeman.md), [Arciere imperiale](../units/celestial-archer.md), [Picchiere imperiale](../units/man-at-arms.md), [Moschettiere](../units/gunner.md), [Moschettiere con baionetta](../units/gunner-bayonet.md)
- **Costruirlo sblocca:** [Armeria](armoury-stone.md), [Forte](fort-wood.md), [Fantoccio da addestramento](training-dummy.md), [Torre di guardia](watch-tower.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Build it early; a few archers and spearmen deter the first raids.
- Put it where your archers fight from: it refills their arrows.
- Two or three Training Dummies next to it give every recruit some experience.
