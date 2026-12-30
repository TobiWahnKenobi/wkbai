---
title: Sala dei guerrieri
order: 10
translation-of: 0e8f0bcb3b1d
---

# Sala dei guerrieri

<!-- gen:icon -->
![Sala dei guerrieri](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 50 oro |
| Tempo di costruzione | 80 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 400 legna, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The Hall of Warriors trains the Pagan foot: spearwomen, archers and pikemen, and later the undead legion. It needs a Temple of the Moon and is not offered on the Imperial path.

## Effetto <!-- #what-it-does -->

- **Trains** the Pagan foot soldiers (see the list below).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new warriors start training at once.

## Difesa <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Tempio della Luna](black-mass.md)
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Guerriera dell'alba](../units/pagan-spearwoman.md), [Cacciatrice dell'alba](../units/pagan-archer.md), [Cacciatrice del sole](../units/pagan-archer-upgrade.md), [Guerriero del sole](../units/pagan-pikeman.md), [Legione di non morti](../units/undead-legion.md)
- **Costruirlo sblocca:** [Cacciatrice dell'alba](../units/pagan-archer.md), [Guerriera dell'alba](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- It needs the Temple of the Moon: protect that too, it also makes your Castle.
