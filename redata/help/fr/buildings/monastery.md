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

Le monastère forme les moines, permet de rechercher la [chevalerie](../upgrades/chivalry.md) (hommes d'armes et chevaliers) et peut devenir un saint chapitre. Il transforme votre manoir en donjon impérial.

## Effet <!-- #what-it-does -->

- **Son propre moine.** Chaque monastère a son moine, qui soigne vos blessés et ceux de vos alliés dans un rayon de 50 m. Quand des ennemis approchent à moins de 50 m, il rentre et la cloche sonne ; il ressort une fois qu'ils sont partis. Sélectionnez le monastère pour voir ce rayon de 50 m.
- **Forme** des moines ; permet de rechercher la [chevalerie](../upgrades/chivalry.md).
- **Donjon impérial :** une fois terminé, il transforme votre manoir en donjon impérial.
- **Saint chapitre :** le [passage au saint chapitre](../upgrades/upgrade-holy-chapter.md) en fait un [saint chapitre](holy-chapter.md).

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 2,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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

- Recherchez tôt la chevalerie si vous voulez des hommes d'armes et des chevaliers.
- Construisez-le là où votre armée se replie : les troupes blessées à proximité sont soignées.
- Débloque la cathédrale.
