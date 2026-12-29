---
title: Université
order: 10
translation-of: 0d1e66fdfd24
---

# Université

<!-- gen:icon -->
![Université](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 1000 bois, 400 or |
| Durée de construction | 200 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 1000 bois, 400 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'université est le centre de recherche de la Renaissance : bombarde, fusées de guerre, espionnage, baïonnette, moulin et scierie perfectionnés. Elle est chère (1000 bois, 400 or) et n'apparaît pas sur les voies pures.

## Effet <!-- #what-it-does -->

- **Recherches :** bombarde, fusées de guerre, espionnage, baïonnette, moulin et scierie perfectionnés (voir la liste ci-dessous).
- **Palais de la Renaissance :** une fois terminée, elle transforme votre château en palais de la Renaissance.

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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
- **Recherches ici :** [Moulin à vent perfectionné](../upgrades/advanced-windmill.md), [Scierie perfectionnée](../upgrades/advanced-sawmill.md), [Bombarde (recherche)](../upgrades/gunpowder.md), [Fusées de guerre](../upgrades/rocketry.md), [Espionnage](../upgrades/espionage.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
- **Sa construction débloque :** [Mousquetaire](../units/gunner.md), [Rotation des cultures](../upgrades/crop-rotation.md), [Cavalerie lourde : Barde de plates](../upgrades/heavy-cavalry-plate-barding.md), [Infanterie lourde : Armure de plates](../upgrades/heavy-infantry-plate-armour.md), [Infanterie lourde : Acier trempé](../upgrades/heavy-infantry-tempered-steel-blade.md), [Cavalerie légère : Armes perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md), [Cavalerie légère : Barde de plates](../upgrades/light-cavalry-plate-barding.md), [Infanterie légère : Armes perforantes](../upgrades/light-infantry-armour-piercing-weapon.md), [Infanterie légère : Armure annelée](../upgrades/light-infantry-ringmail-armour.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Sa construction débloque aussitôt les [mousquetaires](../units/gunner.md). Les bombardes et les galéasses demandent la recherche [Bombarde](../upgrades/gunpowder.md).
- Une fois terminée, elle transforme aussi votre château en palais de la Renaissance.
