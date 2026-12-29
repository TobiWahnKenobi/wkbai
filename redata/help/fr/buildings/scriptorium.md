---
title: Scriptorium
order: 10
translation-of: 51a43299e7da
---

# Scriptorium

<!-- gen:icon -->
![Scriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 bois, 200 or |
| Durée de construction | 80 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 400 bois, 200 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The scriptorium researches [Greek Fire](../upgrades/greek-fire.md), [Gunpowder](../upgrades/celestial-gunpowder.md), [Witch Hunt](../upgrades/malleus-maleficarum.md) and the bayonet. It needs a Cathedral and an Observatory, and it turns your Castle into a Palace.

## Effet <!-- #what-it-does -->

- **Research:** Greek Fire, Gunpowder, Witch Hunt and the bayonet (see the list below).
- **Palace:** finishing it turns your Castle into a Palace: Imperial if your Castle is Imperial, else Renaissance ([the five paths](../mechanics/alignment.md#the-five-paths)).

## Défense <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](observatory.md)
- construire : [Cathédrale](cathedral-stone.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Feu grégeois](../upgrades/greek-fire.md), [Poudre à canon](../upgrades/celestial-gunpowder.md), [Chasse aux sorcières](../upgrades/malleus-maleficarum.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Greek Fire](../upgrades/greek-fire.md) makes your trebuchets set buildings alight.
