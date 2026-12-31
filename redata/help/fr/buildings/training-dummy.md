---
title: Mannequin d'entraînement
order: 10
translation-of: d9a2412df57e
---

# Mannequin d'entraînement

<!-- gen:icon -->
![Mannequin d'entraînement](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 50 |
| Coût de réparation | 50 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le mannequin d'entraînement permet aux soldats de s'exercer sans combattre : les unités que vous envoyez [s'entraîner](../commands/train.md) dessus le frappent et gagnent lentement de l'[expérience](../mechanics/experience.md). Il nécessite une caserne et ne coûte que 50 bois.

## Effet <!-- #what-it-does -->

- **Quatre à la fois.** Un mannequin offre quatre places, deux devant et deux derrière. Une cinquième unité envoyée là continue jusqu'au mannequin le plus proche ayant une place libre dans un rayon de 350 m, le vôtre ou celui d'un allié ; s'il n'y en a pas, elle attend près de celui sur lequel vous avez cliqué.
- **Combien.** Chaque coup rapporte 0,0025 d'expérience. L'entraînement s'arrête à la **moitié** du maximum de l'unité : 0,375 pour les troupes simples du début (150 coups), 0,5 pour la plupart des autres (200 coups). L'unité s'arrête alors d'elle-même et annonce que son entraînement est terminé.
- **Qui.** La plupart des soldats, à pied et à cheval : archers, lanciers, hommes d'armes, chevaliers, cavaliers, mousquetaires, éclaireurs, mercenaires, troupes païennes. Les paysans, la milice, les religieux et les engins de siège ne peuvent pas s'entraîner.
- **Le bouton « S'entraîner »** apparaît chez vos soldats dès que vous possédez un mannequin. Une formation envoyée à l'entraînement se disperse et ses membres s'entraînent un par un.
- **Dès la sortie.** Placez le point de ralliement d'un bâtiment sur un mannequin : les nouvelles recrues s'entraînent dès qu'elles sortent.
- **Ce que cela apporte.** L'expérience ajoute sa part à chaque coup porté au corps à corps (à 0,5, moitié plus) et rapproche les tirs de leur cible ([expérience](../mechanics/experience.md#what-it-does)).

## Défense <!-- #defence -->

- **Solidité :** 50.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 15 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md), [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Caserne](barracks-stone.md)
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

- Construisez-en deux ou trois à côté de la caserne et placez le point de ralliement de la caserne sur l'un d'eux.
- Entraînez aussi la cavalerie : chevaliers et cavaliers y gagnent autant que les fantassins.
- Le mannequin ne mène une unité qu'à mi-chemin ; le reste de son expérience doit venir du combat.
- Le mannequin d'un allié sert aussi à vos troupes.
