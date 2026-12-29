---
title: Comptoir
order: 10
translation-of: a1f4debab25c
---

# Comptoir

<!-- gen:icon -->
![Comptoir](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 175 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 175 bois |
| Champ de vision | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le comptoir recrute des éclaireurs, des barbares et des barbares vandavars, et propose la recherche [Vision partagée](../upgrades/reconnaissance.md). Il voit loin (champ de vision 30).

## Effet <!-- #what-it-does -->

- **Commerce :** les [marchands](../units/merchant.md) chargent des marchandises dans un comptoir (1 toutes les 2 secondes, jusqu'à 10) et les portent à un village, à un entrepôt ou à une résidence. Chaque voyage rapporte de l'or : les marchandises × la distance ÷ 400, plus la distance ÷ 50, plus 50 si le comptoir appartient à un ennemi.
- **Tributs :** tant que vous en possédez un, vous pouvez envoyer de la nourriture, des matériaux ou de l'or aux autres joueurs ([tributs](../mechanics/diplomacy.md#tributes)).
- **Guet :** il voit loin (champ de vision 30, soit environ 150 m).
- **Recrute** des éclaireurs, des barbares et des barbares vandavars, et propose [Vision partagée](../upgrades/reconnaissance.md).

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 15 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Éclaireur](../units/scout.md), [Barbare](../units/barbarian.md), [Barbare vandavar](../units/vandavar.md)
- **Recherches ici :** [Vision partagée](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les éclaireurs](../commands/scout-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Un moyen peu coûteux d'envoyer tôt un éclaireur.
- Plus le comptoir est loin de l'endroit où les marchands livrent, plus chaque voyage rapporte : à 400 m, une charge complète vaut environ 18 or.
- Les barbares et les barbares vandavars nécessitent les bâtiments païens (arbre de mai, bosquet sacré).
