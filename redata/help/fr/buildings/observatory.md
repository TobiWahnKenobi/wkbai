---
title: Observatoire
order: 10
translation-of: 6ec4afb247fb
---

# Observatoire

<!-- gen:icon -->
![Observatoire](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 300 or |
| Durée de construction | 140 s |
| Solidité (état du bâtiment) | 1000 |
| Coût de réparation | 300 bois, 300 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The observatory looks far and plans big works: it researches the [Trebuchet](../upgrades/trebuchet.md) and the [Telescope](../upgrades/telescope.md), and it can build observation points that reveal distant land. It turns your Keep into the Renaissance Castle and unlocks many late buildings and units.

## Effet <!-- #what-it-does -->

- **Research:** the [Trebuchet](../upgrades/trebuchet.md) and the [Telescope](../upgrades/telescope.md).
- **Observation points:** its charge fills by 2 every 1.9 seconds, up to 100 (about 95 seconds). When it is full, its observation point button lets you pick any spot on the map: you see about 40 m around it for about 20 seconds, the view shrinking. The charge then starts again. It can't do this while it researches.
- **Renaissance Castle:** finishing it turns your Keep into the Renaissance Castle.

## Défense <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Scierie](sawmill.md) ou construire : [L'Homme d'osier](wickerman.md) ou construire : [Moulin à vent](windmill.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Trébuchet](../upgrades/trebuchet.md), [Longue-vue](../upgrades/telescope.md)
- **Sa construction débloque :** [Béhémoth](../units/behemoth.md), [Charrette explosive](../units/explosive-cart.md), [Démon araignée](../units/horde-spewer.md), [Inquisiteur](../units/inquisitor.md), [Arcanum](arcanum.md), [Banque](bank.md), [Statue de l'Archange](michael-statue.md), [Scriptorium](scriptorium.md), [Université](university.md), [L'Homme d'osier](wickerman.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Construire](../commands/build.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Look into the enemy town before you attack: an [observation point](observation-point.md) shows what is there.
- With an Observatory, the Bank, University, Scriptorium (with a Cathedral) and Arcanum (with a Temple of the Moon) open up.
