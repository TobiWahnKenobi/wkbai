---
title: Fattoria normale
order: 10
translation-of: 571f821205cc
---

# Fattoria normale

<!-- gen:icon -->
![Fattoria normale](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 legna |
| Tempo di costruzione | 15 s |
| Solidità (stato dell'edificio) | 100 |
| Costo di riparazione | 50 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The farm is where your food comes from. Peasants work its fields; every soldier eats food, so the number of farmers decides how big an army you can keep. Fertile land gives more, barren land less.

## Effetto <!-- #what-it-does -->

- **One farmer.** Only one peasant works a farm at a time; a second goes to the nearest free farm.
- **The ground decides.** Placed on fertile ground it becomes a Fertile Farm (1.5 food a turn of the hoe), on barren ground a Barren Farm (0.5) ([farms and the ground](../mechanics/resources.md#farms-and-the-ground)).
- **Food support.** Each working farmer feeds 4 of your army's upkeep, more after the farming research ([food support](../mechanics/population-and-food.md#the-food-support)).
- **Mills.** A [Windmill](windmill.md) within 40 m of the farmer's way home doubles his load. Selecting a farm shows your windmills' reach.
- **Arrows pass over it**: it doesn't stop missiles.

## Difesa <!-- #defence -->

- **Strength:** 100. Fields are easy to burn and easy to replace.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 20% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Watch your food upkeep: a new unit that would put food in the red is refused or warned about.
- The Guildhall's farming research ([Heavy Plough](../upgrades/heavy-plough.md), [Horse Harness](../upgrades/horse-harness.md), [Crop Rotation](../upgrades/crop-rotation.md)) makes each farmer feed more.
