---
title: Ferme ordinaire
order: 10
translation-of: 4dd7492659b8
---

# Ferme ordinaire

<!-- gen:icon -->
![Ferme ordinaire](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 bois |
| Durée de construction | 15 s |
| Solidité (état du bâtiment) | 100 |
| Coût de réparation | 50 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

C'est de la ferme que vient votre nourriture. Des paysans cultivent ses champs ; chaque soldat consomme de la nourriture : le nombre de paysans aux champs détermine donc la taille de l'armée que vous pouvez entretenir. Une terre fertile donne plus, une terre aride moins.

## Effet <!-- #what-it-does -->

- **Un seul cultivateur.** Un seul paysan à la fois travaille dans une ferme ; un deuxième se rend à la ferme libre la plus proche.
- **Le sol décide.** Sur un sol fertile, elle devient une ferme fertile (1,5 nourriture par coup de houe), sur un sol aride une ferme aride (0,5) ([les fermes et le sol](../mechanics/resources.md#farms-and-the-ground)).
- **Ravitaillement.** Chaque paysan aux champs couvre 4 de la consommation de votre armée, davantage après les recherches agricoles ([ravitaillement](../mechanics/population-and-food.md#the-food-support)).
- **Moulins.** Un [moulin à vent](windmill.md) à moins de 40 m du chemin de retour du paysan double sa charge. Sélectionnez une ferme pour voir le rayon d'action de vos moulins à vent.
- **Les flèches passent au-dessus** : elle n'arrête pas les projectiles.

## Défense <!-- #defence -->

- **Solidité :** 100. Des champs se brûlent facilement et se remplacent tout aussi facilement.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 20 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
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
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Surveillez votre consommation de nourriture : une nouvelle unité qui la ferait passer dans le rouge est refusée ou déclenche un avertissement.
- Grâce aux recherches agricoles de la maison des guildes ([Charrue lourde](../upgrades/heavy-plough.md), [Harnais de cheval](../upgrades/horse-harness.md), [Rotation des cultures](../upgrades/crop-rotation.md)), chaque paysan aux champs nourrit plus de monde.
