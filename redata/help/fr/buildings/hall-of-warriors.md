---
title: Salle des guerriers
order: 10
translation-of: 0e8f0bcb3b1d
---

# Salle des guerriers

<!-- gen:icon -->
![Salle des guerriers](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 50 or |
| Durée de construction | 80 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 400 bois, 50 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Hall of Warriors trains the Pagan foot: spearwomen, archers and pikemen, and later the undead legion. It needs a Temple of the Moon and is not offered on the Imperial path.

## Effet <!-- #what-it-does -->

- **Trains** the Pagan foot soldiers (see the list below).
- **Rally point:** set it on a [Training Dummy](training-dummy.md) and new warriors start training at once.

## Défense <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Temple de la Lune](black-mass.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Guerrière de l'aube](../units/pagan-spearwoman.md), [Chasseresse de l'aube](../units/pagan-archer.md), [Chasseresse du soleil](../units/pagan-archer-upgrade.md), [Guerrier du soleil](../units/pagan-pikeman.md), [Légion des morts-vivants](../units/undead-legion.md)
- **Sa construction débloque :** [Chasseresse de l'aube](../units/pagan-archer.md), [Guerrière de l'aube](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- It needs the Temple of the Moon: protect that too, it also makes your Castle.
