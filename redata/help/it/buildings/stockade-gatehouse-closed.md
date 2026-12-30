---
title: Porta della palizzata
order: 10
translation-of: ae471a0b742f
---

# Porta della palizzata

<!-- gen:icon -->
![Porta della palizzata](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The stockade gatehouse is the gate in a wooden stockade. Your units pass when it is open; close it to keep the enemy out.

## Effetto <!-- #what-it-does -->

- **A door in the wall.** Open ([Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md)) your troops walk through; closed ([Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md)) it blocks the way like the wall.
- **It doesn't shoot** and holds no garrison. Raise the wall sections next to it into towers to cover it.

## Difesa <!-- #defence -->

- **Strength:** 50. Weaker than the fence around it: it is the first thing attackers go for.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Aprire (porta della palizzata)](../commands/open-stockade-gatehouse.md)
- [Chiudere (porta della palizzata)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md) and [Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md) switch it.
