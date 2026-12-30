---
title: Círculo de piedras
order: 10
translation-of: 9362dd3c3945
---

# Círculo de piedras

<!-- gen:icon -->
![Círculo de piedras](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 madera |
| Tiempo de construcción | 40 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 375 madera, 75 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The henge is the Pagan place of power, built by a high priestess. It brings forth the gibbering horde, succubi, horde spewers, rock throwers, infernal engines and the behemoth.

## Efecto <!-- #what-it-does -->

- **Built by** a [High Priestess](../units/high-priestess.md) only.
- **Brings forth** the Pagan creatures (see the list below).

## Defensa <!-- #defence -->

- **Strength:** 300. Weak: hide it behind your town.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Suma sacerdotisa](../units/high-priestess.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Arboleda sagrada](temple.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Horda aullante](../units/gibbering-horde.md), [Súcubo](../units/succubus.md), [Demonio araña](../units/horde-spewer.md), [Bestia fomoriana](../units/rock-thrower.md), [Gusano de la muerte](../units/infernal-engine.md), [Behemot](../units/behemoth.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar súcubos](../commands/succubi-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Train a high priestess at the Sacred Grove first: only she can build it.
