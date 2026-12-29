---
title: Fort
order: 10
translation-of: 10908c932ed4
---

# Fort

<!-- gen:icon -->
![Fort](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 700 bois, 70 or |
| Durée de construction | 40 s |
| Solidité (état du bâtiment) | 400 |
| Attaque à distance | 15 par flèche |
| Coût de réparation | 700 bois, 70 or |
| Champ de vision | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le fort est un point d'appui en bois pour dix hommes. Avec une garnison, il tire sur les ennemis alentour ; il réapprovisionne aussi vos archers en munitions. Il nécessite la recherche [Fort](../upgrades/fort-wood.md) de la maison des guildes et une caserne, et il peut être reconstruit en pierre sous la forme de la [forteresse sainte](fort-stone.md).

## Effet <!-- #what-it-does -->

- **Garnison :** 10 de vos unités y tiennent, à pied ou à cheval, paysans compris (mais ni engins de siège ni charrettes). Sélectionnez-les et faites un clic droit sur le bâtiment ([Mettre en garnison](../commands/garrison.md)).
- **Tir :** il ne tire que si quelqu'un se trouve à l'intérieur. Toutes les 5 secondes environ, chaque archer présent décoche une flèche et chaque mousquetaire tire une balle (25 points de dégâts). Les autres troupes s'y abritent sans tirer, jusqu'à la recherche [Arbalète](../upgrades/crossbow.md) de la cathédrale : dès lors, tous les occupants tirent.
- **Portée et dégâts :** la portée est égale au champ de vision (18, soit environ 90 m, un peu plus depuis une hauteur). Il ne vise que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 15 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Ordres :** [Attaquer (fort)](../commands/fort-attack.md) désigne une cible à portée ; [Ne pas tirer](../commands/hold-fire.md) fait cesser le tir, [Tirer à volonté](../commands/fire-at-will.md) le reprend.
- **Sortie :** [Faire sortir la garnison](../commands/ungarrison.md) fait sortir tout le monde, en cercle à 10 m autour du bâtiment ; [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md) ne fait sortir que ceux qui ne tirent pas. Quand il reste moins de 10 % de la solidité, tous les occupants sortent indemnes.
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).
- **Amélioration :** [Transformer en forteresse sainte](../upgrades/upgrade-to-stone-fort.md) après le [bouclier de Dieu](../upgrades/masonry.md) : 20 places, solidité 900.

## Défense <!-- #defence -->

- **Solidité :** 400.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 7,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** [Transformer la tour de guet en fort](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Fort (recherche)](../upgrades/fort-wood.md)
- construire : [Caserne](barracks-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Transformer en forteresse sainte](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Attaquer (fort)](../commands/fort-attack.md)
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Mettez-y en garnison des archers ou des mousquetaires : les autres troupes ne font que s'y abriter (jusqu'à la recherche Arbalète).
- Dix archers, ce sont dix flèches toutes les 5 secondes sur cinq cibles.
- Les archers et les engins de siège qui combattent à côté ne manquent jamais de munitions.
- [Transformer en forteresse sainte](../upgrades/upgrade-to-stone-fort.md) après le [bouclier de Dieu](../upgrades/masonry.md).
