---
title: Palissade
order: 10
translation-of: e7ef95f71f2a
---

# Palissade

<!-- gen:icon -->
![Palissade](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 30 bois |
| Durée de construction | 5 s |
| Solidité (état du bâtiment) | 100 |
| Coût de réparation | 30 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La palissade est le premier mur : une clôture de bois, bon marché (30 bois) et vite dressée, mais fragile (solidité 100). Après le [passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md), vous construisez des murs de pierre à la place.

## Effet <!-- #what-it-does -->

- **Grandit avec la ville.** Chaque nouveau bâtiment de la ville repousse la palissade autour de lui ([placer un bâtiment](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Barre le passage :** l'ennemi doit ouvrir une brèche ou entrer par une porte.
- **Se change en pierre** après le [passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md).

## Défense <!-- #defence -->

- **Solidité :** 100.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 30 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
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
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Tracez-en une ligne en faisant glisser la souris, bouton droit enfoncé ; écartez-vous de la ligne pour former un angle ([tracer un mur](../controls/building-placement.md#laying-a-wall)).
- Prévoyez une [porte](stockade-gatehouse-closed.md) dans la ligne pour que vos unités puissent passer.
- Elle brûle facilement : recherchez le mur de pierre avant que l'ennemi ne dispose de flèches enflammées.
