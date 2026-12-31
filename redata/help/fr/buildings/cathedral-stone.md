---
title: Cathédrale
order: 10
translation-of: f969fdbe079a
---

# Cathédrale

<!-- gen:icon -->
![Cathédrale](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois, 150 or |
| Durée de construction | 200 s |
| Solidité (état du bâtiment) | 1000 |
| Coût de réparation | 600 bois, 150 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La cathédrale forme évêques et inquisiteurs et permet de rechercher le [bouclier de Dieu](../upgrades/masonry.md), la [chirurgie](../upgrades/surgery.md), la [croisade](../upgrades/crusade.md) et l'[arbalète](../upgrades/crossbow.md). Elle transforme votre donjon en château impérial.

## Effet <!-- #what-it-does -->

- **Piété.** Après la [croisade](../upgrades/crusade.md), chaque cathédrale accumule de la piété : 1,4 toutes les 1,9 secondes (environ 44 par minute). Avant la croisade, elle n'en gagne pas d'elle-même, mais des religieux [en prière](../commands/pray-for-righteousness.md) peuvent la remplir jusqu'à 100. Elle en contient 400 après la croisade, 1000 après la [chasse aux sorcières](../upgrades/malleus-maleficarum.md) et 1200 une fois la [statue de l'Archange](michael-statue.md) construite.
- **Actes de Dieu.** Les [évêques](../units/bishop.md) dépensent la piété de toutes vos cathédrales réunies : [Visions](../commands/inflict-vision.md) 100, [Répandre la peste](../commands/inflict-plague.md) 300, [Frapper de cécité](../commands/inflict-blindness.md) 400, [Déclencher un tremblement de terre](../commands/inflict-earthquake.md) 900 (après la chasse aux sorcières), [Lancer la foudre](../commands/inflict-lightning.md) 700 (avec la statue). La [page de l'évêque](../units/bishop.md) les présente tous.
- **Château impérial :** une fois terminée, elle transforme votre donjon en château impérial.

## Défense <!-- #defence -->

- **Solidité :** 1000.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** ininflammable. Les flèches enflammées n'y mettent pas le feu ; en revanche, un espion incendiaire, le feu grégeois ou la foudre peuvent encore l'embraser.
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Monastère](monastery.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Évêque](../units/bishop.md), [Inquisiteur](../units/inquisitor.md)
- **Recherches ici :** [Bouclier de Dieu](../upgrades/masonry.md), [Chirurgie](../upgrades/surgery.md), [Croisade](../upgrades/crusade.md), [Arbalète](../upgrades/crossbow.md)
- **Sa construction débloque :** [Évêque](../units/bishop.md), [Scriptorium](scriptorium.md), [Passage au rempart](../upgrades/technological-wall-to-celestial-wall.md), [Passage au saint chapitre](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les évêques](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- La croisade ouvre l'accès à la statue de l'Archange et aux premiers actes de Dieu.
- Une cathédrale contient 400 points de piété : construisez-en plusieurs pour pouvoir économiser en vue des grands actes.
- Avec l'[arbalète](../upgrades/crossbow.md), tous les occupants de vos forts et de vos tours tirent.
