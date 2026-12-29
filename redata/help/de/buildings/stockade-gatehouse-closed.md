---
title: Palisadentorhaus
order: 10
translation-of: ae471a0b742f
---

# Palisadentorhaus

<!-- gen:icon -->
![Palisadentorhaus](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 600 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The stockade gatehouse is the gate in a wooden stockade. Your units pass when it is open; close it to keep the enemy out.

## Was es bewirkt <!-- #what-it-does -->

- **A door in the wall.** Open ([Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md)) your troops walk through; closed ([Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md)) it blocks the way like the wall.
- **It doesn't shoot** and holds no garrison. Raise the wall sections next to it into towers to cover it.

## Verteidigung <!-- #defence -->

- **Strength:** 50. Weaker than the fence around it: it is the first thing attackers go for.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Öffnen (Palisadentorhaus)](../commands/open-stockade-gatehouse.md)
- [Schließen (Palisadentorhaus)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md) and [Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md) switch it.
