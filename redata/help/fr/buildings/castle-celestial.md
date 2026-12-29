---
title: Château impérial
order: 10
translation-of: 0106a9ea8a34
---

# Château impérial

<!-- gen:facts -->
```facts
blueprint: Castle_Celestial
```

<!-- facts:static -->
| | |
|---|---|
| Solidité (état du bâtiment) | 2000 |
| Attaque à distance | 15 par flèche |
| Coût de réparation | 750 bois, 150 or |
| Champ de vision | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le château impérial est le troisième niveau de votre manoir. Le donjon se transforme de lui-même en château quand vous terminez une cathédrale. Sa solidité est de 2000 et il ouvre le troisième palier de recherches à la forge ; avec un château, vous pouvez aussi construire un autre manoir.

## Effet <!-- #what-it-does -->

- **Ses propres archers :** quatre archers vivent à l'intérieur. Toutes les 5 secondes environ, chacun décoche une flèche. Leur portée est égale au champ de vision du bâtiment (10, soit environ 50 m, un peu plus depuis une hauteur). Ils ne visent que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 15 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Abri pour les paysans :** 50 places. [Refuge (sonner la cloche)](../commands/ring-bell.md) envoie chaque paysan dans le plus proche de vos bâtiments où il reste de la place, dans un rayon de 200 m ; [Refuge (rappeler les paysans)](../commands/recall-peasants.md) les renvoie au travail qu'ils avaient quitté. Vous ne pouvez pas y faire entrer de soldats (seul Artos le peut). Après la recherche [Arbalète](../upgrades/crossbow.md), tous les occupants tirent aussi, y compris les paysans venus s'abriter.
- **Entrepose les marchandises :** paysans et charrettes livrent ici, directement dans vos réserves. Si un ennemi détruit le bâtiment, il s'empare d'une part de vos réserves ([sacs et pertes](../mechanics/resources.md#sacks-and-losses)).
- **Milice :** [Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md) arme tous les paysans d'un coup ; [Renvoyer toute la milice aux champs](../commands/demob-all-militia.md) les remet au travail.
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).
- **Avant la chute :** quand il reste moins de 10 % de la solidité, tous les occupants sortent indemnes.

## Défense <!-- #defence -->

- **Solidité :** 2000.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 0,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Provient de :** construire : [Cathédrale](cathedral-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Paysan](../units/peasant.md), [Charrette](../units/cart.md)
- **Sa construction débloque :** [Manoir](manor.md)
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

- En cas de raid, mettez vos paysans à l'abri avec [Refuge (sonner la cloche)](../commands/ring-bell.md).
- Un deuxième [manoir](manor.md) ailleurs vous donne un autre endroit où former des paysans et entreposer des marchandises ; il répartit aussi vos réserves : la perte d'une résidence vous coûte alors moins cher.
