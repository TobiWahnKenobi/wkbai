---
title: Banque
order: 10
translation-of: ba6c8b35d958
---

# Banque

<!-- gen:icon -->
![Banque](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois |
| Durée de construction | 60 s |
| Solidité (état du bâtiment) | 300 |
| Coût de réparation | 600 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The bank is a late economy building of the Renaissance side. It costs 600 wood, needs an Observatory and is not offered once you take a pure path (Statue of the Archangel or Wickerman).

## Effet <!-- #what-it-does -->

- **More gold from shops.** A shopkeeper who passes it within 60 m gets 1.5 times the gold for his trade ([gold](../mechanics/resources.md#gold)). Selecting it shows the 60 m.
- It does nothing on its own: it needs shops around it.

## Défense <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](observatory.md)
- Pas sur les voies pures : le bouton disparaît dès que vous construisez l'un de ces bâtiments : [Statue de l'Archange](michael-statue.md) ou [L'Homme d'osier](wickerman.md).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- It is weak (strength 300): build it inside your walls.
- Put it in the middle of a ring of shops.
