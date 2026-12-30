---
title: Puesto comercial
order: 10
translation-of: a1f4debab25c
---

# Puesto comercial

<!-- gen:icon -->
![Puesto comercial](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 175 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 175 madera |
| Campo de visión | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The trading post hires scouts, barbarians and Vandavar Barbarian raiders, and offers the [Shared Vision](../upgrades/reconnaissance.md) research. It sees far (sight 30).

## Efecto <!-- #what-it-does -->

- **Trade:** [Merchants](../units/merchant.md) load goods at a Trading Post (1 every 2 seconds, up to 10) and carry them to a Village, Warehouse or Manor-type building. Each trip brings gold: the goods × the distance ÷ 400, plus the distance ÷ 50, plus 50 if the post is an enemy's.
- **Tributes:** while you own one, you can send food, materials or gold to other players ([tributes](../mechanics/diplomacy.md#tributes)).
- **Lookout:** it sees far (sight 30, about 150 m).
- **Hires** scouts, barbarians and Vandavar Barbarian raiders, and offers [Shared Vision](../upgrades/reconnaissance.md).

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 15% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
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
- **Entrena:** [Explorador](../units/scout.md), [Bárbaro](../units/barbarian.md), [Bárbaro vandavar](../units/vandavar.md)
- **Investigaciones aquí:** [Visión compartida](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar exploradores](../commands/scout-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- A cheap way to get a scout out early.
- The further the post from where the merchants deliver, the more each trip is worth: 400 m makes a full load worth about 18 gold.
- Barbarians and Vandavar Barbarian raiders need the Pagan buildings (Maypole, Sacred Grove).
