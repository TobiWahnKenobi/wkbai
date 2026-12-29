---
title: Banque
order: 10
translation-of: 485136cd4ac9
---

# Banque

<!-- gen:icon -->
![Banque](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois |
| Durée de construction | 60 s |
| Solidité (état du bâtiment) | 300 |
| Coût de réparation | 600 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La banque est un bâtiment économique tardif, côté Renaissance. Elle coûte 600 bois, nécessite un observatoire et n'est plus proposée dès que vous vous engagez sur une voie pure (statue de l'Archange ou Homme d'osier).

## Effet <!-- #what-it-does -->

- **Les boutiques rapportent plus d'or.** Un boutiquier qui passe à moins de 60 m tire de son commerce 1,5 fois plus d'or ([l'or](../mechanics/resources.md#gold)). Sélectionnez la banque pour voir ce rayon de 60 m.
- Seule, elle ne sert à rien : il lui faut des boutiques alentour.

## Défense <!-- #defence -->

- **Solidité :** 300.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 7,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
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
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Elle est fragile (solidité 300) : construisez-la à l'intérieur de vos murs.
- Placez-la au centre d'un cercle de boutiques.
