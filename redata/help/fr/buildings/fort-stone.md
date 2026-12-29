---
title: Forteresse sainte
order: 10
translation-of: efe8843ca555
---

# Forteresse sainte

<!-- gen:icon -->
![Forteresse sainte](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 1000 bois, 150 or |
| Durée de construction | 60 s |
| Solidité (état du bâtiment) | 900 |
| Attaque à distance | 20 par flèche |
| Coût de réparation | 1000 bois, 150 or |
| Champ de vision | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La forteresse sainte est le plus solide des points d'appui isolés : solidité 900, de la place pour 20 hommes et la plus longue portée de tous les bâtiments (champ de vision 23). Elle nécessite le [bouclier de Dieu](../upgrades/masonry.md) et n'est pas proposée sur la voie païenne.

## Effet <!-- #what-it-does -->

- **Garnison :** 20 de vos unités y tiennent, à pied ou à cheval, paysans compris (mais ni engins de siège ni charrettes). Sélectionnez-les et faites un clic droit sur le bâtiment ([Mettre en garnison](../commands/garrison.md)).
- **Tir :** elle ne tire que si quelqu'un se trouve à l'intérieur. Toutes les 5 secondes environ, chaque archer présent décoche une flèche et chaque mousquetaire tire une balle (30 points de dégâts). Les autres troupes s'y abritent sans tirer, jusqu'à la recherche [Arbalète](../upgrades/crossbow.md) de la cathédrale : dès lors, tous les occupants tirent.
- **Portée et dégâts :** la portée est égale au champ de vision (23, soit environ 115 m, un peu plus depuis une hauteur). Elle ne vise que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 20 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Ordres :** [Attaquer (fort)](../commands/fort-attack.md) désigne une cible à portée ; [Ne pas tirer](../commands/hold-fire.md) fait cesser le tir, [Tirer à volonté](../commands/fire-at-will.md) le reprend.
- **Sortie :** [Faire sortir la garnison](../commands/ungarrison.md) fait sortir tout le monde, en cercle à 10 m autour du bâtiment ; [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md) ne fait sortir que ceux qui ne tirent pas. Quand il reste moins de 10 % de la solidité, tous les occupants sortent indemnes.
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).

## Défense <!-- #defence -->

- **Solidité :** 900.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 1 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** [Transformer en forteresse sainte](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Bouclier de Dieu](../upgrades/masonry.md)
- [Fort (recherche)](../upgrades/fort-wood.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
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

- Remplissez-la d'archers ou de mousquetaires : vingt tireurs, ce sont vingt tirs toutes les 5 secondes.
- Avec la recherche [Arbalète](../upgrades/crossbow.md), tous les occupants tirent, et pas seulement les archers.
- Construisez-la là où vos armées se rassemblent : elle les réapprovisionne en munitions.
