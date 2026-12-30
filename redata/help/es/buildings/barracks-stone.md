---
title: Cuartel
order: 10
translation-of: 7d6ac3918cf0
---

# Cuartel

<!-- gen:icon -->
![Cuartel](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 50 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 200 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The barracks trains foot soldiers: archers and spearmen from the start, then pikemen, men at arms, Imperial archers and gunners as you research them. It also unlocks the Armoury, the Training Dummy, the Watch Tower and the Fort.

## Efecto <!-- #what-it-does -->

- **Trains** foot soldiers, one after another from its queue (see the list below).
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new recruits start training at once.

## Defensa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Arquero](../units/archer.md), [Lancero](../units/spearman.md), [Hombre de armas](../units/pikeman.md), [Arquero imperial](../units/celestial-archer.md), [Piquero imperial](../units/man-at-arms.md), [Mosquetero](../units/gunner.md), [Mosquetero con bayoneta](../units/gunner-bayonet.md)
- **Construirlo desbloquea:** [Armería](armoury-stone.md), [Fuerte](fort-wood.md), [Muñeco de entrenamiento](training-dummy.md), [Torre de vigilancia](watch-tower.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Build it early; a few archers and spearmen deter the first raids.
- Put it where your archers fight from: it refills their arrows.
- Two or three Training Dummies next to it give every recruit some experience.
