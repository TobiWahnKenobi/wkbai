---
title: Observatoire
order: 10
translation-of: 6ec4afb247fb
---

# Observatoire

<!-- gen:icon -->
![Observatoire](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 300 or |
| Durée de construction | 140 s |
| Solidité (état du bâtiment) | 1000 |
| Coût de réparation | 300 bois, 300 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'observatoire voit loin et prépare de grands ouvrages : il permet de rechercher le [trébuchet](../upgrades/trebuchet.md) et la [longue-vue](../upgrades/telescope.md), et il peut placer des postes d'observation qui révèlent des terres lointaines. Il transforme votre donjon en château de la Renaissance et débloque de nombreux bâtiments et unités tardifs.

## Effet <!-- #what-it-does -->

- **Recherches :** le [trébuchet](../upgrades/trebuchet.md) et la [longue-vue](../upgrades/telescope.md).
- **Postes d'observation :** sa charge augmente de 2 toutes les 1,9 secondes, jusqu'à 100 (environ 95 secondes). Quand elle est complète, le bouton du poste d'observation vous laisse choisir n'importe quel endroit de la carte : vous voyez environ 40 m alentour pendant environ 20 secondes, dans un cercle qui se resserre. La charge repart ensuite de zéro. C'est impossible pendant une recherche.
- **Château de la Renaissance :** une fois terminé, il transforme votre donjon en château de la Renaissance.

## Défense <!-- #defence -->

- **Solidité :** 1000.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Scierie](sawmill.md) ou construire : [L'Homme d'osier](wickerman.md) ou construire : [Moulin à vent](windmill.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Trébuchet](../upgrades/trebuchet.md), [Longue-vue](../upgrades/telescope.md)
- **Sa construction débloque :** [Béhémoth](../units/behemoth.md), [Charrette explosive](../units/explosive-cart.md), [Démon araignée](../units/horde-spewer.md), [Inquisiteur](../units/inquisitor.md), [Arcanum](arcanum.md), [Banque](bank.md), [Statue de l'Archange](michael-statue.md), [Scriptorium](scriptorium.md), [Université](university.md), [L'Homme d'osier](wickerman.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Construire](../commands/build.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Jetez un œil dans la ville ennemie avant d'attaquer : un [poste d'observation](observation-point.md) montre ce qui s'y trouve.
- Avec un observatoire, la banque, l'université, le scriptorium (avec une cathédrale) et l'arcanum (avec un temple de la Lune) deviennent accessibles.
