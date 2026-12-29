---
title: Maison des guildes
order: 10
translation-of: f769ea00f5da
---

# Maison des guildes

<!-- gen:icon -->
![Maison des guildes](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La maison des guildes est le lieu où la ville apprend ses métiers. On y recherche les améliorations agricoles, les forts en bois, les flèches enflammées et les améliorations des murs, et elle débloque la forge, l'entrepôt, le moulin à vent et la scierie.

## Effet <!-- #what-it-does -->

- **Recherches :** agriculture (plus de ravitaillement par paysan aux champs), fort, flèches enflammées et les trois améliorations des murs (voir la liste ci-dessous).
- **Débloque** la forge, l'entrepôt, le moulin à vent et la scierie.

## Défense <!-- #defence -->

- **Solidité :** 600.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 2,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Harnais de cheval](../upgrades/horse-harness.md), [Charrue lourde](../upgrades/heavy-plough.md), [Rotation des cultures](../upgrades/crop-rotation.md), [Fort (recherche)](../upgrades/fort-wood.md), [Flèches enflammées](../upgrades/flaming-arrow.md), [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md), [Passage au rempart](../upgrades/technological-wall-to-celestial-wall.md)
- **Sa construction débloque :** [Forge](blacksmith.md), [Scierie](sawmill.md), [Entrepôt](warehouse-stone.md), [Moulin à vent](windmill.md), [Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Construisez-la tôt : presque tous les bâtiments économiques suivants en dépendent.
- Les recherches sur les murs se font dans l'ordre : d'abord le [passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md), puis le [passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md), enfin le [passage au rempart](../upgrades/technological-wall-to-celestial-wall.md).
