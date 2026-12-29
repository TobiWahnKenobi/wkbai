---
title: Bank
order: 10
translation-of: ba6c8b35d958
---

# Bank

<!-- gen:icon -->
![Bank](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 600 Holz |
| Bauzeit | 60 s |
| Festigkeit (Zustand des Gebäudes) | 300 |
| Reparaturkosten | 600 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The bank is a late economy building of the Renaissance side. It costs 600 wood, needs an Observatory and is not offered once you take a pure path (Statue of the Archangel or Wickerman).

## Was es bewirkt <!-- #what-it-does -->

- **More gold from shops.** A shopkeeper who passes it within 60 m gets 1.5 times the gold for his trade ([gold](../mechanics/resources.md#gold)). Selecting it shows the 60 m.
- It does nothing on its own: it needs shops around it.

## Verteidigung <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Observatorium](observatory.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](michael-statue.md) oder [Der Weidenmann](wickerman.md).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- It is weak (strength 300): build it inside your walls.
- Put it in the middle of a ring of shops.
