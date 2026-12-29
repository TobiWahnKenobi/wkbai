---
title: Église
order: 10
translation-of: 154c2afb317b
---

# Église

<!-- gen:icon -->
![Église](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 250 bois |
| Durée de construction | 40 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 275 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'église est le premier bâtiment impérial : elle forme les prêtres et offre un abri aux paysans et aux soldats. La construire vous engage sur la voie impériale : les bâtiments et unités païens ne sont plus proposés.

## Effet <!-- #what-it-does -->

- **Prière.** Toutes les sept livraisons, le paysan se repose ; sur le chemin du retour, il se rend dans une église à moins de 50 m, la vôtre ou celle d'un allié, y prie et porte dès lors 12 au lieu de 10 ([église et arbre de mai](../mechanics/peasants-and-work.md#church-and-maypole)). Sélectionnez l'église pour voir ce rayon de 50 m.
- **Piété.** Postez-y un [prêtre](../units/priest.md), un [évêque](../units/bishop.md) ou un [inquisiteur](../units/inquisitor.md) avec l'ordre [Prier](../commands/pray-at-church.md) : les paysans qui viennent y prier portent alors 13, 14 ou 15.
- **Abri :** 20 places pour vos unités. Elles n'en tirent pas. Les paysans y courent quand vous sonnez la cloche, si c'est le bâtiment le plus proche où il reste de la place.
- **Forme** des prêtres.

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 7,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Prêtre](../units/priest.md)
- **Sa construction débloque :** [Monastère](monastery.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md)
- [Trouver les prêtres](../commands/priest-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Réfléchissez avant de la construire : elle vous ferme la voie païenne pour le reste de la partie.
- Construisez-la près du lieu de travail de vos paysans, pour qu'ils passent à côté leur jour de repos.
- Un évêque qui y prie, c'est deux marchandises de plus par trajet pour chaque paysan qui s'y rend.
- Débloque le monastère.
