---
title: Monastère
order: 10
translation-of: f9a4b5e06b02
---

# Monastère

<!-- gen:icon -->
![Monastère](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 50 or |
| Durée de construction | 60 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 300 bois, 50 or |
| Champ de vision | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The monastery trains monks, researches [Chivalry](../upgrades/chivalry.md) (pikemen and knights) and can be raised into a Holy Chapter. It turns your Manor into the Imperial Keep.

## Effet <!-- #what-it-does -->

- **Its own monk.** A Monastery comes with a monk who heals your and your allies' wounded within 50 m of it. When enemies come within 50 m, he goes inside and the bell rings; he comes out again when they have gone. Selecting it shows the 50 m.
- **Trains** monks; researches [Chivalry](../upgrades/chivalry.md).
- **Imperial Keep:** finishing it turns your Manor into the Imperial Keep.
- **Holy Chapter:** [Holy Chapter Upgrade](../upgrades/upgrade-holy-chapter.md) raises it into a [Holy Chapter](holy-chapter.md).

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
- construire : [Église](church-stone.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Moine](../units/monk.md)
- **Recherches ici :** [Chevalerie](../upgrades/chivalry.md), [Passage au saint chapitre](../upgrades/upgrade-holy-chapter.md)
- **Sa construction débloque :** [Moine](../units/monk.md), [Cathédrale](cathedral-stone.md), [Fort (recherche)](../upgrades/fort-wood.md), [Cavalerie lourde : Barde de mailles](../upgrades/heavy-cavalry-mail-barding.md), [Infanterie lourde : Cotte de mailles](../upgrades/heavy-infantry-chainmail.md), [Infanterie lourde : Acier corroyé](../upgrades/heavy-infantry-pattern-welded-blade.md), [Cavalerie légère : Barde de mailles](../upgrades/light-cavalry-mail-barding.md), [Cavalerie légère : Armes à pointe d'acier](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infanterie légère : Armure de cuir bouilli](../upgrades/light-infantry-hardened-leather-armour.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md)
- **Une fois terminé, devient ou fait apparaître :** [Moine](../units/monk.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Research Chivalry early if you want pikemen and knights.
- Build it where your army falls back to: wounded troops near it are healed.
- Unlocks the Cathedral.
