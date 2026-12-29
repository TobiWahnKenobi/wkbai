---
title: Cathédrale
order: 10
translation-of: 58eb5ab73fc2
---

# Cathédrale

<!-- gen:icon -->
![Cathédrale](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois, 150 or |
| Durée de construction | 200 s |
| Solidité (état du bâtiment) | 1000 |
| Coût de réparation | 600 bois, 150 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The cathedral trains bishops and inquisitors and researches [Shield of God](../upgrades/masonry.md), [Surgery](../upgrades/surgery.md), the [Crusade](../upgrades/crusade.md) and the [Crossbow](../upgrades/crossbow.md). It turns your Keep into the Imperial Castle.

## Effet <!-- #what-it-does -->

- **Piety.** After the Crusade every Cathedral gathers piety: 1.4 every 1.9 seconds (about 44 a minute), up to 400 each; 1200 each once you build the [Statue of the Archangel](michael-statue.md).
- **Acts of God.** [Bishops](../units/bishop.md) spend the piety of all your cathedrals together: [Inflict Vision](../commands/inflict-vision.md) 100, [Inflict Plague](../commands/inflict-plague.md) 300, [Inflict Blindness](../commands/inflict-blindness.md) 400, [Inflict Lightning](../commands/inflict-lightning.md) 700, [Inflict Earthquake](../commands/inflict-earthquake.md) 900.
- **Imperial Castle:** finishing it turns your Keep into the Imperial Castle.

## Défense <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** fireproof. Flaming arrows don't set it alight; a spy's arson, Greek fire and lightning still can.
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Monastère](monastery.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Évêque](../units/bishop.md), [Inquisiteur](../units/inquisitor.md)
- **Recherches ici :** [Bouclier de Dieu](../upgrades/masonry.md), [Chirurgie](../upgrades/surgery.md), [Croisade](../upgrades/crusade.md), [Arbalète](../upgrades/crossbow.md)
- **Sa construction débloque :** [Évêque](../units/bishop.md), [Galéasse](../units/bombard-boat.md), [Scriptorium](scriptorium.md), [Université](university.md), [Passage au rempart](../upgrades/technological-wall-to-celestial-wall.md), [Passage au saint chapitre](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les évêques](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- The Crusade opens the Statue of the Archangel and the first acts of God.
- One Cathedral holds 400 piety: build more to save up for the great acts.
- The [Crossbow](../upgrades/crossbow.md) makes everyone in your forts and towers shoot.
