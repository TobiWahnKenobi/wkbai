---
title: Salón de los guerreros
order: 10
translation-of: 0e8f0bcb3b1d
---

# Salón de los guerreros

<!-- gen:icon -->
![Salón de los guerreros](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 80 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 400 madera, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The Hall of Warriors trains the Pagan foot: spearwomen, archers and pikemen, and later the undead legion. It needs a Temple of the Moon and is not offered on the Imperial path.

## Efecto <!-- #what-it-does -->

- **Trains** the Pagan foot soldiers (see the list below).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new warriors start training at once.

## Defensa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Templo de la Luna](black-mass.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Guerrera del alba](../units/pagan-spearwoman.md), [Cazadora del alba](../units/pagan-archer.md), [Cazadora del sol](../units/pagan-archer-upgrade.md), [Guerrero del sol](../units/pagan-pikeman.md), [Legión de no muertos](../units/undead-legion.md)
- **Construirlo desbloquea:** [Cazadora del alba](../units/pagan-archer.md), [Guerrera del alba](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- It needs the Temple of the Moon: protect that too, it also makes your Castle.
