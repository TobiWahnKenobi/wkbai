---
title: Temple de la Lune
order: 10
translation-of: ca7867bc2683
---

# Temple de la Lune

<!-- gen:icon -->
![Temple de la Lune](game:interface/icons/buildings/blackmass.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Black Mass
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 800 bois, 200 or |
| Durée de construction | 80 s |
| Solidité (état du bâtiment) | 1000 |
| Coût de réparation | 800 bois, 200 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le temple de la Lune forme les archidruides et permet de rechercher [Invoquer les Fomoires](../upgrades/sacrifice-for-the-formorians.md), l'[armée fantôme](../upgrades/ghost-army.md) et le [charme de folie](../upgrades/charm-of-madness.md). Il transforme votre donjon en château païen et débloque la salle des guerriers, l'arcanum et l'Homme d'osier.

## Effet <!-- #what-it-does -->

- **Forme** des archidruides ; permet de rechercher les Fomoires, l'armée fantôme et le charme de folie (voir la liste ci-dessous).
- **Charge.** Il accumule de la puissance, 2 toutes les 1,9 secondes, jusqu'à 300 (environ 5 minutes en partant de zéro). Le [charme de folie](../commands/charm-of-madness.md) consomme les 300.
- **Sacrifices :** pendant qu'un sacrifice est en cours ici, sélectionnez des paysans et faites un clic droit sur le bâtiment ([Sacrifice à l'Homme d'osier](../commands/wickerman-sacrifice.md)). Chaque paysan brûlé raccourcit l'attente de 10 secondes. [Invoquer les Fomoires](../upgrades/sacrifice-for-the-formorians.md) prend 300 secondes.
- **Château païen :** une fois terminé, il transforme votre donjon en château païen.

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
- construire : [Bosquet sacré](temple.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Archidruide](../units/arch-druid.md)
- **Recherches ici :** [Invoquer les Fomoires](../upgrades/sacrifice-for-the-formorians.md), [Armée fantôme](../upgrades/ghost-army.md), [Charme de folie](../upgrades/charm-of-madness.md)
- **Sa construction débloque :** [Galéasse](../units/bombard-boat.md), [Arcanum](arcanum.md), [Salle des guerriers](hall-of-warriors.md), [Université](university.md), [L'Homme d'osier](wickerman.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Charme de folie](../commands/charm-of-madness.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Une fois recherché, le [charme de folie](../commands/charm-of-madness.md) se lance depuis le bâtiment lui-même.
