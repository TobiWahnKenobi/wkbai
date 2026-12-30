---
title: Observatorio
order: 10
translation-of: 45328e26ec7a
---

# Observatorio

<!-- gen:icon -->
![Observatorio](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 300 oro |
| Tiempo de construcción | 140 s |
| Solidez (estado del edificio) | 1000 |
| Coste de reparación | 300 madera, 300 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The observatory looks far and plans big works: it researches the [Trebuchet](../upgrades/trebuchet.md) and the [Telescope](../upgrades/telescope.md), and it can build observation points that reveal distant land. It turns your Keep into the Renaissance Castle and unlocks many late buildings and units.

## Efecto <!-- #what-it-does -->

- **Research:** the [Trebuchet](../upgrades/trebuchet.md) and the [Telescope](../upgrades/telescope.md).
- **Observation points:** its charge fills by 2 every 1.9 seconds, up to 100 (about 95 seconds). When it is full, its observation point button lets you pick any spot on the map: you see about 40 m around it for about 20 seconds, the view shrinking. The charge then starts again. It can't do this while it researches.
- **Renaissance Castle:** finishing it turns your Keep into the Renaissance Castle.

## Defensa <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aserradero](sawmill.md) o construir: [Molino de viento](windmill.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Trabuquete](../upgrades/trebuchet.md), [Catalejo](../upgrades/telescope.md)
- **Construirlo desbloquea:** [Carreta explosiva](../units/explosive-cart.md), [Arcanum](arcanum.md), [Banco](bank.md), [Scriptorium](scriptorium.md), [Universidad](university.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Construir](../commands/build.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Look into the enemy town before you attack: an [observation point](observation-point.md) shows what is there.
- With an Observatory, the Bank, University, Scriptorium (with a Cathedral) and Arcanum (with a Temple of the Moon) open up.
