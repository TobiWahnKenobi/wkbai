---
title: Caserne
order: 10
translation-of: d4eb925cfa12
---

# Caserne

<!-- gen:icon -->
![Caserne](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 50 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 200 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La caserne forme les fantassins : archers et lanciers dès le début, puis hommes d'armes, piquiers impériaux, archers impériaux et mousquetaires au fil de vos recherches. Elle débloque aussi l'armurerie, le mannequin d'entraînement, la tour de guet et le fort.

## Effet <!-- #what-it-does -->

- **Forme** des fantassins, l'un après l'autre selon sa file d'attente (voir la liste ci-dessous).
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).
- **Point de ralliement :** placez-le sur un [mannequin d'entraînement](training-dummy.md) et les nouvelles recrues commenceront aussitôt à s'entraîner.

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
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Archer](../units/archer.md), [Lancier](../units/spearman.md), [Homme d'armes](../units/pikeman.md), [Archer impérial](../units/celestial-archer.md), [Piquier impérial](../units/man-at-arms.md), [Mousquetaire](../units/gunner.md), [Mousquetaire à baïonnette](../units/gunner-bayonet.md)
- **Sa construction débloque :** [Armurerie](armoury-stone.md), [Fort](fort-wood.md), [Mannequin d'entraînement](training-dummy.md), [Tour de guet](watch-tower.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Construisez-la tôt : quelques archers et lanciers découragent les premiers raids.
- Placez-la là où vos archers combattent : elle les réapprovisionne en flèches.
- Avec deux ou trois mannequins d'entraînement à côté, chaque recrue acquiert un peu d'expérience.
