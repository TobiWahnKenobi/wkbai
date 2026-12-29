---
title: Porte de la palissade
order: 10
translation-of: ae471a0b742f
---

# Porte de la palissade

<!-- gen:icon -->
![Porte de la palissade](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The stockade gatehouse is the gate in a wooden stockade. Your units pass when it is open; close it to keep the enemy out.

## Effet <!-- #what-it-does -->

- **A door in the wall.** Open ([Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md)) your troops walk through; closed ([Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md)) it blocks the way like the wall.
- **It doesn't shoot** and holds no garrison. Raise the wall sections next to it into towers to cover it.

## Défense <!-- #defence -->

- **Strength:** 50. Weaker than the fence around it: it is the first thing attackers go for.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Ouvrir (porte de la palissade)](../commands/open-stockade-gatehouse.md)
- [Fermer (porte de la palissade)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Open (Stockade Gatehouse)](../commands/open-stockade-gatehouse.md) and [Close (Stockade Gatehouse)](../commands/close-stockade-gatehouse.md) switch it.
