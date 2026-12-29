---
title: Scriptorium
order: 10
translation-of: 51a43299e7da
---

# Scriptorium

<!-- gen:icon -->
![Scriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 bois, 200 or |
| Durée de construction | 80 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 400 bois, 200 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le scriptorium permet de rechercher le [feu grégeois](../upgrades/greek-fire.md), la [poudre à canon](../upgrades/celestial-gunpowder.md), la [chasse aux sorcières](../upgrades/malleus-maleficarum.md) et la baïonnette. Il nécessite une cathédrale et un observatoire, et il transforme votre château en palais.

## Effet <!-- #what-it-does -->

- **Recherches :** feu grégeois, poudre à canon, chasse aux sorcières et baïonnette (voir la liste ci-dessous).
- **Palais :** une fois terminé, il transforme votre château en palais : impérial si votre château est impérial, sinon de la Renaissance ([les cinq voies](../mechanics/alignment.md#the-five-paths)).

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
- construire : [Observatoire](observatory.md)
- construire : [Cathédrale](cathedral-stone.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Feu grégeois](../upgrades/greek-fire.md), [Poudre à canon](../upgrades/celestial-gunpowder.md), [Chasse aux sorcières](../upgrades/malleus-maleficarum.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Avec le [feu grégeois](../upgrades/greek-fire.md), vos trébuchets incendient les bâtiments.
