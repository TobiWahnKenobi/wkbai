---
title: Manoir
order: 10
translation-of: 1499f6046693
---

# Manoir

<!-- gen:icon -->
![Manoir](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 750 bois, 150 or |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Attaque à distance | 15 par flèche |
| Coût de réparation | 750 bois, 150 or |
| Champ de vision | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le manoir est le cœur de votre ville. Il fournit paysans et charrettes, entrepose les marchandises, tire sur les assaillants, et c'est là que commencent la plupart des parties. À mesure que vous construisez les bâtiments d'une voie, il évolue : en donjon, puis en château, puis en palais, chaque fois plus solide.

## Effet <!-- #what-it-does -->

- **Ses propres archers :** quatre archers vivent à l'intérieur. Toutes les 5 secondes environ, chacun décoche une flèche. Leur portée est égale au champ de vision du bâtiment (10, soit environ 50 m, un peu plus depuis une hauteur). Ils ne visent que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 15 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Abri pour les paysans :** 50 places. [Refuge (sonner la cloche)](../commands/ring-bell.md) envoie chaque paysan dans le plus proche de vos bâtiments où il reste de la place, dans un rayon de 200 m ; [Refuge (rappeler les paysans)](../commands/recall-peasants.md) les renvoie au travail qu'ils avaient quitté. Vous ne pouvez pas y faire entrer de soldats (seul Artos le peut). Après la recherche [Arbalète](../upgrades/crossbow.md), tous les occupants tirent aussi, y compris les paysans venus s'abriter.
- **Entrepose les marchandises :** paysans et charrettes livrent ici, directement dans vos réserves. Si un ennemi détruit le bâtiment, il s'empare d'une part de vos réserves ([sacs et pertes](../mechanics/resources.md#sacks-and-losses)).
- **Milice :** [Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md) arme tous les paysans d'un coup ; [Renvoyer toute la milice aux champs](../commands/demob-all-militia.md) les remet au travail.

## Défense <!-- #defence -->

- **Solidité :** 600.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Château impérial](castle-celestial.md) ou construire : [Château païen](castle-pagan.md) ou construire : [Château de la Renaissance](castle-tech.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Paysan](../units/peasant.md), [Charrette](../units/cart.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Attaquer (fort)](../commands/fort-attack.md)
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Refuge (sonner la cloche)](../commands/ring-bell.md)
- [Refuge (rappeler les paysans)](../commands/recall-peasants.md)
- [Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md)
- [Renvoyer toute la milice aux champs](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Faites-lui former des paysans pendant presque tout le début de partie.
- Sonnez la cloche ([Refuge (sonner la cloche)](../commands/ring-bell.md)) à l'arrivée des pillards : les paysans se cachent et reprennent le travail quand vous les rappelez.
- Il tire sans garnison, mais quatre flèches à la fois seulement : contre une véritable attaque, il lui faut des soldats autour de lui.
- [Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md) arme toute la ville d'un coup ; [Renvoyer toute la milice aux champs](../commands/demob-all-militia.md) remet tout le monde au travail.
- Pour un deuxième manoir, il faut d'abord un château.
