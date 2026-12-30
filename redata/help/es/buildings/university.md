---
title: Universidad
order: 10
translation-of: 0d1e66fdfd24
---

# Universidad

<!-- gen:icon -->
![Universidad](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 1000 madera, 400 oro |
| Tiempo de construcción | 200 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 1000 madera, 400 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The university is the Renaissance centre of research: bombards, rocketry, espionage, the bayonet and the advanced mills. It is expensive (1000 wood, 400 gold) and is hidden on the pure paths.

## Efecto <!-- #what-it-does -->

- **Research:** the Bombard Upgrade, rocketry, espionage, the bayonet and the advanced mills (see the list below).
- **Renaissance Palace:** finishing it turns your Castle into the Renaissance Palace.

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](observatory.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](michael-statue.md) o [El Hombre de mimbre](wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Molino de viento avanzado](../upgrades/advanced-windmill.md), [Aserradero avanzado](../upgrades/advanced-sawmill.md), [Bombarda (investigación)](../upgrades/gunpowder.md), [Cohetes de guerra](../upgrades/rocketry.md), [Espionaje](../upgrades/espionage.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
- **Construirlo desbloquea:** [Mosquetero](../units/gunner.md), [Rotación de cultivos](../upgrades/crop-rotation.md), [Caballería pesada: Barda de placas](../upgrades/heavy-cavalry-plate-barding.md), [Infantería pesada: Armadura de placas](../upgrades/heavy-infantry-plate-armour.md), [Infantería pesada: Acero templado](../upgrades/heavy-infantry-tempered-steel-blade.md), [Caballería ligera: Armas perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md), [Caballería ligera: Barda de placas](../upgrades/light-cavalry-plate-barding.md), [Infantería ligera: Armas perforantes](../upgrades/light-infantry-armour-piercing-weapon.md), [Infantería ligera: Armadura de anillas](../upgrades/light-infantry-ringmail-armour.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Building it unlocks [gunners](../units/gunner.md) at once. Bombards and Galleasses need the [Bombard Upgrade](../upgrades/gunpowder.md).
- Finishing it also turns your Castle into the Renaissance Palace.
