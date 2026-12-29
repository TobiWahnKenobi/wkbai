---
title: Entrepôt
order: 10
translation-of: b28e9ca4b5de
---

# Entrepôt

<!-- gen:icon -->
![Entrepôt](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 800 |
| Coût de réparation | 150 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'entrepôt stocke les marchandises et fournit marchands et chariots de ravitaillement. Il nécessite une maison des guildes.

## Effet <!-- #what-it-does -->

- **Dépôt :** paysans et charrettes livrent ici, directement dans vos réserves, comme au manoir. Un entrepôt près d'un chantier éloigné épargne de longs trajets.
- **Fournit** marchands et chariots de ravitaillement.
- **Pertes :** si un ennemi le détruit, il s'empare d'une part de vos réserves, comme pour un manoir ([sacs et pertes](../mechanics/resources.md#sacks-and-losses)).

## Défense <!-- #defence -->

- **Solidité :** 800.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Maison des guildes](guildhall-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Marchand](../units/merchant.md), [Chariot de ravitaillement](../units/supply-wagon.md)
- **Recherches ici :** [Logistique](../upgrades/logistics.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Les chariots de ravitaillement venus d'ici nourrissent et approvisionnent une armée en campagne.
- Recherchez ici la [logistique](../upgrades/logistics.md).
- Les marchands qui reviennent d'un comptoir peuvent livrer ici.
