---
title: Scriptorium
order: 10
translation-of: 4a6a1ec14114
---

# Scriptorium

<!-- gen:icon -->
![Scriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 madera, 200 oro |
| Tiempo de construcción | 80 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 400 madera, 200 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The scriptorium researches [Greek Fire](../upgrades/greek-fire.md), [Gunpowder](../upgrades/celestial-gunpowder.md), [Witch Hunt](../upgrades/malleus-maleficarum.md) and the bayonet. It needs a Cathedral and an Observatory, and it turns your Castle into a Palace.

## Efecto <!-- #what-it-does -->

- **Research:** Greek Fire, Gunpowder, Witch Hunt and the bayonet (see the list below).
- **Palace:** finishing it turns your Castle into a Palace: Imperial if your Castle is Imperial, else Renaissance ([the five paths](../mechanics/alignment.md#the-five-paths)).

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](observatory.md)
- construir: [Catedral](cathedral-stone.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Fuego griego](../upgrades/greek-fire.md), [Pólvora](../upgrades/celestial-gunpowder.md), [Caza de brujas](../upgrades/malleus-maleficarum.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Greek Fire](../upgrades/greek-fire.md) makes your trebuchets set buildings alight.
