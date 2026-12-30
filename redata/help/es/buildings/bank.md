---
title: Banco
order: 10
translation-of: 485136cd4ac9
---

# Banco

<!-- gen:icon -->
![Banco](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera |
| Tiempo de construcción | 60 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 600 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The bank is a late economy building of the Renaissance side. It costs 600 wood, needs an Observatory and is not offered once you take a pure path (Statue of the Archangel or Wickerman).

## Efecto <!-- #what-it-does -->

- **More gold from shops.** A shopkeeper who passes it within 60 m gets 1.5 times the gold for his trade ([gold](../mechanics/resources.md#gold)). Selecting it shows the 60 m.
- It does nothing on its own: it needs shops around it.

## Defensa <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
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
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- It is weak (strength 300): build it inside your walls.
- Put it in the middle of a ring of shops.
