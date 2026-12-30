---
title: Scierie
order: 10
translation-of: ab7a6f89d118
---

# Scierie

<!-- gen:icon -->
![Scierie](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 25 or |
| Durée de construction | 50 s |
| Solidité (état du bâtiment) | 400 |
| Coût de réparation | 300 bois, 25 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La scierie améliore votre production de bois et, comme le moulin à vent, transforme votre manoir en donjon de la Renaissance.

## Effet <!-- #what-it-does -->

- **Double le bois.** Un bûcheron qui passe à moins de 40 m en allant livrer double sa charge ; ×2,5 après la recherche [Scierie perfectionnée](../upgrades/advanced-sawmill.md). Sélectionnez la scierie pour voir ce rayon de 40 m. Le travailleur fait d'abord le détour par la scierie, ce qui prend du temps : au total, la récolte augmente donc d'environ un quart (avec une scierie à 30 m du dépôt).
- **Donjon de la Renaissance :** le premier moulin à vent ou la première scierie que vous terminez transforme votre manoir en donjon de la Renaissance.
- Le paysan qui la construit va aussitôt abattre l'arbre le plus proche.

## Défense <!-- #defence -->

- **Solidité :** 400.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 15 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Maison des guildes](guildhall-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Sa construction débloque :** [Observatoire](observatory.md), [Fort (recherche)](../upgrades/fort-wood.md), [Cavalerie lourde : Barde de mailles](../upgrades/heavy-cavalry-mail-barding.md), [Infanterie lourde : Cotte de mailles](../upgrades/heavy-infantry-chainmail.md), [Infanterie lourde : Acier corroyé](../upgrades/heavy-infantry-pattern-welded-blade.md), [Harnais de cheval](../upgrades/horse-harness.md), [Cavalerie légère : Barde de mailles](../upgrades/light-cavalry-mail-barding.md), [Cavalerie légère : Armes à pointe d'acier](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infanterie légère : Armure de cuir bouilli](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Pour aller plus loin, recherchez la [scierie perfectionnée](../upgrades/advanced-sawmill.md) à l'université.
- Construisez-la entre le bois et l'endroit où les bûcherons livrent.
