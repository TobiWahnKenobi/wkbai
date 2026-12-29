---
title: Tour du mur crénelé
order: 10
translation-of: 5b070c719b1c
---

# Tour du mur crénelé

<!-- gen:facts -->
```facts
blueprint: Technological Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| Solidité (état du bâtiment) | 700 |
| Attaque à distance | 15 par flèche |
| Champ de vision | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Une tour du mur crénelé est une section de mur crénelé surélevée en tour ([Transformer le mur en tour du mur crénelé](../upgrades/upgrade-to-technological-tower.md)) : solidité 700, et les troupes postées à l'intérieur tirent depuis la tour.

## Effet <!-- #what-it-does -->

- **Garnison :** 5 de vos unités y tiennent, à pied ou à cheval, paysans compris (mais ni engins de siège ni charrettes). Sélectionnez-les et faites un clic droit sur le bâtiment ([Mettre en garnison](../commands/garrison.md)).
- **Tir :** elle ne tire que si quelqu'un se trouve à l'intérieur. Toutes les 5 secondes environ, chaque archer présent décoche une flèche. Les autres troupes s'y abritent sans tirer, jusqu'à la recherche [Arbalète](../upgrades/crossbow.md) de la cathédrale : dès lors, tous les occupants tirent.
- **Portée et dégâts :** la portée est égale au champ de vision (19, soit environ 95 m, un peu plus depuis une hauteur). Elle ne vise que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 15 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Ordres :** [Attaquer (fort)](../commands/fort-attack.md) désigne une cible à portée ; [Ne pas tirer](../commands/hold-fire.md) fait cesser le tir, [Tirer à volonté](../commands/fire-at-will.md) le reprend.
- **Sortie :** [Faire sortir la garnison](../commands/ungarrison.md) fait sortir tout le monde, en cercle à 10 m autour du bâtiment. Quand il reste moins de 10 % de la solidité, tous les occupants sortent indemnes.
- **Issue d'un mur :** une tour est une section de mur surélevée par une recherche lancée sur cette section. Elle barre le passage comme le mur qui l'entoure.

## Défense <!-- #defence -->

- **Solidité :** 700.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** ininflammable. Les flèches enflammées n'y mettent pas le feu ; en revanche, un espion incendiaire, le feu grégeois ou la foudre peuvent encore l'embraser.
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Provient de :** [Transformer le mur en tour du mur crénelé](../upgrades/upgrade-to-technological-tower.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Attaquer (fort)](../commands/fort-attack.md)
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Une tour vide ne tire pas : placez cinq archers dans chacune.
- Élevez des tours aux angles et près des portes, là où les assaillants se massent.
