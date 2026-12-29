---
title: Armurerie
order: 10
translation-of: 48c1c23307fa
---

# Armurerie

<!-- gen:icon -->
![Armurerie](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 50 or |
| Durée de construction | 70 s |
| Solidité (état du bâtiment) | 800 |
| Coût de réparation | 300 bois, 50 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'armurerie forme des sapeurs et fabrique des engins de siège (mangonneaux, bombardes, charrettes explosives) ; sur la voie impériale, elle fournit aussi des éléphants de guerre. Elle nécessite une caserne.

## Effet <!-- #what-it-does -->

- **Forme** des sapeurs et fabrique des engins de siège (voir la liste ci-dessous).
- **Recherche :** [Mine explosive](../upgrades/explosive-mine.md), qui permet aux sapeurs d'enterrer des [mines explosives](explosive-mine.md).
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).

## Défense <!-- #defence -->

- **Solidité :** 800.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Caserne](barracks-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Sapeur](../units/sapper.md), [Mangonneau](../units/mangonel.md), [Bombarde](../units/bombard.md), [Éléphant de guerre impérial](../units/war-elephant.md), [Charrette explosive](../units/explosive-cart.md)
- **Recherches ici :** [Mine explosive](../upgrades/explosive-mine.md)
- **Sa construction débloque :** [Caraque](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les sapeurs](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Formez ici des sapeurs : ils construisent sur le terrain béliers, tours de siège et trébuchets.
- Les engins de siège garés à côté refont le plein de munitions.
- Recherchez ici la [mine explosive](../upgrades/explosive-mine.md).
