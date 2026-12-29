---
title: Port
order: 10
translation-of: 854aa0e022ec
---

# Port

<!-- gen:icon -->
![Port](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 200 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le port construit des navires : des cogues pour transporter troupes et marchandises, et des navires de guerre (corsaires, brûlots, caraques, galéasses). Il peut aussi gérer des lignes de ravitaillement par mer ou par terre.

## Effet <!-- #what-it-does -->

- **Construit des navires** (voir la liste ci-dessous ; [navires](../mechanics/naval.md)).
- **Répare les navires :** un navire endommagé se remet en état dans un port ([Réparer (au port)](../commands/docking.md)).
- **Lignes de ravitaillement :** les cogues transportent les marchandises d'un port à l'autre, les charrettes par voie de terre ([lignes de ravitaillement](../mechanics/naval.md#supply-routes)).
- **Seulement sans généraux IA :** il n'est proposé que si aucune IA ne joue ([ports](../mechanics/naval.md#docks-only-without-ai-generals)).

## Défense <!-- #defence -->

- **Solidité :** 600.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Cogue](../units/cog.md), [Brûlot](../units/fire-boat.md), [Corsaire](../units/arrow-boat.md), [Galéasse](../units/bombard-boat.md), [Caraque](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Établir une ligne de ravitaillement par mer](../commands/set-up-oversea-supply-route.md)
- [Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md)
- [Annuler le ravitaillement](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Il n'est utile que sur les cartes avec de l'eau.
- Avec [Établir une ligne de ravitaillement par mer](../commands/set-up-oversea-supply-route.md), les cogues rapportent des marchandises de très loin.
