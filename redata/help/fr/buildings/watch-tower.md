---
title: Tour de guet
order: 10
translation-of: f804f876f2a9
---

# Tour de guet

<!-- gen:icon -->
![Tour de guet](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 bois |
| Durée de construction | 15 s |
| Solidité (état du bâtiment) | 150 |
| Attaque à distance | 18 par flèche |
| Coût de réparation | 400 bois |
| Champ de vision | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La tour de guet est un poste de guet isolé, en bois. Elle voit loin, vous signale les ennemis et, si des troupes l'occupent, leur tire dessus. Elle nécessite une caserne et peut être transformée en [fort](fort-wood.md).

## Effet <!-- #what-it-does -->

- **Garnison :** 5 de vos unités y tiennent, à pied ou à cheval, paysans compris (mais ni engins de siège ni charrettes). Sélectionnez-les et faites un clic droit sur le bâtiment ([Mettre en garnison](../commands/garrison.md)).
- **Tir :** elle ne tire que si quelqu'un se trouve à l'intérieur. Toutes les 5 secondes environ, chaque archer présent décoche une flèche et chaque mousquetaire tire une balle (28 points de dégâts). Les autres troupes s'y abritent sans tirer, jusqu'à la recherche [Arbalète](../upgrades/crossbow.md) de la cathédrale : dès lors, tous les occupants tirent.
- **Portée et dégâts :** la portée est égale au champ de vision (15, soit environ 75 m, un peu plus depuis une hauteur). Elle ne vise que les unités ennemies, jamais les bâtiments : les plus proches d'abord, à raison d'une cible pour deux tirs. Les flèches infligent 18 points de dégâts, davantage quand la cible se trouve plus bas (jusqu'au double), et les [armes de l'infanterie légère](../upgrades/light-infantry-iron-tipped-weapon.md) mises au point à la forge les rendent plus redoutables.
- **Ordres :** [Attaquer (fort)](../commands/fort-attack.md) désigne une cible à portée ; [Ne pas tirer](../commands/hold-fire.md) fait cesser le tir, [Tirer à volonté](../commands/fire-at-will.md) le reprend.
- **Sortie :** [Faire sortir la garnison](../commands/ungarrison.md) fait sortir tout le monde, en cercle à 10 m autour du bâtiment ; [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md) ne fait sortir que ceux qui ne tirent pas. Quand il reste moins de 10 % de la solidité, tous les occupants sortent indemnes.
- **Munitions :** vos archers, mousquetaires, engins de siège et autres troupes à munitions, ainsi que ceux de vos alliés, récupèrent 10 munitions toutes les 5 secondes environ tant qu'ils se trouvent à moins de 25 m ; à moins de 50 m après la recherche [Logistique](../upgrades/logistics.md).
- **Guet :** elle vous alerte quand elle repère des ennemis, comme un éclaireur.
- **Amélioration :** [Transformer la tour de guet en fort](../upgrades/upgrade-to-wooden-fort.md) en fait un [fort](fort-wood.md) (10 places, plus de solidité), une fois la recherche [Fort](../upgrades/fort-wood.md) faite à la maison des guildes.

## Défense <!-- #defence -->

- **Solidité :** 150. Fragile pour un point d'appui : quelques tirs d'engins de siège l'abattent.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 7,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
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
- **Recherches ici :** [Transformer la tour de guet en fort](../upgrades/upgrade-to-wooden-fort.md)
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

- Une tour de guet vide ne tire pas. Placez-y cinq archers.
- Postez-en une sur chaque accès à un village isolé : son alerte vous fait gagner du temps.
- Construisez-la sur une hauteur : elle voit et tire plus loin, et ses flèches frappent plus fort.
- [Transformer la tour de guet en fort](../upgrades/upgrade-to-wooden-fort.md) après la recherche du fort à la maison des guildes.
