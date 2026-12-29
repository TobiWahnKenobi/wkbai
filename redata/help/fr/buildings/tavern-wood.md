---
title: Taverne
order: 10
translation-of: e369d7f7075f
---

# Taverne

<!-- gen:icon -->
![Taverne](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 200 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La taverne recrute des mercenaires (contre de l'or seulement, sans consommation de nourriture) et des espions. Elle nécessite une boutique.

## Effet <!-- #what-it-does -->

- **Recrute** des mercenaires et des espions (voir la liste ci-dessous). Les mercenaires ne consomment pas de nourriture.
- **Diplomatie :** tant que vous possédez une taverne, la fenêtre « Diplomatie mondiale » vous est ouverte : les relations de chacun avec tous les autres ([diplomatie](../mechanics/diplomacy.md#the-windows)).

## Défense <!-- #defence -->

- **Solidité :** 200.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 15 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Boutique](shop-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Mercenaire](../units/mercenary.md), [Espion](../units/spy.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les espions](../commands/spy-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Engagez des mercenaires quand vos fermes ne peuvent plus nourrir de soldats supplémentaires.
