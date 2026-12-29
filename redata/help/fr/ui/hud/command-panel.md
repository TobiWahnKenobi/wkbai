---
title: Boutons d'ordres
order: 40
translation-of: 08a21e682363
---

# Boutons d'ordres <!-- #command-buttons -->

Ce que vous pouvez ordonner à la sélection apparaît sous forme de boutons carrés. Leur place dépend de ce qui est sélectionné :

| Sélection | Boutons |
|---|---|
| Des unités ou une formation | Leurs ordres, sur le [pourtour du panneau de sélection](#knuckle-buttons). |
| Une unité qui peut construire (un paysan) | En plus, le [menu de construction](#build-menu) en haut à gauche. |
| Un bâtiment | Ses [colonnes de formation et de recherche](#train-and-research) en haut à gauche, et ses autres ordres sur le pourtour. |
| Une formation | En plus, le [cadran de formation](#formation-buttons) rond dans la fenêtre du panneau. |

Les boutons sont toujours ceux du **premier** objet sélectionné. Si plusieurs unités sont sélectionnées, l'ordre d'un bouton va à toutes celles qui le connaissent.

Pendant la lecture d'un enregistrement, il n'y a pas de boutons d'ordres : on ne peut pas y donner d'ordres.

## L'aspect d'un bouton <!-- #how-a-button-looks -->

- **Normal :** l'ordre peut être donné.
- **Éclairé :** la souris est dessus ; **enfoncé** tant que vous maintenez le bouton de la souris.
- **Grisé :** l'ordre est impossible pour l'instant (trop peu d'or, mauvais moment, bâtiment manquant). L'infobulle dit pourquoi.
- **En attente :** l'ordre est possible, mais pas encore (un sort qui se recharge, par exemple) ; le bouton montre alors sa propre image d'attente.

L'infobulle reprend le conseil des données du jeu pour cet ordre : la première raison qui l'empêche, sinon un avertissement, sinon ce qu'il fait.

## Cliquer sur un bouton <!-- #clicking-a-button -->

| Clic | Ordres ordinaires | Former (dans un bâtiment) | Recherche |
|---|---|---|---|
| **Gauche** | Le donner tout de suite, en abandonnant ce que faisaient les unités | Former une unité de plus | La lancer (ou la mettre en file) |
| **Maj + gauche** | L'ajouter après leurs ordres actuels | Former **dix** unités de plus | – |
| **Ctrl + gauche** | L'exécuter d'abord, puis revenir aux ordres actuels | – | – |
| **Droit** | Le retirer : annuler cet ordre | Retirer une unité de la file | L'annuler |
| **Maj + droit** | – | Retirer **dix** unités | – |

Certains boutons ne donnent pas d'ordre immédiat :

- **Les boutons de construction** commencent [le placement du bâtiment](../../controls/building-placement.md).
- **Se mettre en formation** range les soldats sélectionnés dans une nouvelle [formation](../../controls/formations.md). Il en faut au moins 8.

Les sorts et les actes de Dieu ne se lancent que par leurs boutons : le clic droit ne les choisit jamais, si bien qu'un clic droit sur un ennemi avec un prêtre ne gaspillera pas un sort.

## Boutons du pourtour <!-- #knuckle-buttons -->

Les ordres de la sélection occupent les six « jointures » du pourtour du panneau, en bas à gauche : la première à gauche, puis par le haut et en descendant à droite. À partir du septième, les ordres se suivent sur une rangée à droite du sixième.

![Boutons d'ordres autour du panneau de sélection, un lancier sélectionné](shot:hud-knuckle-buttons)

## Menu de construction <!-- #build-menu -->

![Le menu de construction, onglet Bâtiments économiques](shot:hud-build-menu)

Une unité qui peut construire dispose d'un menu encadré en haut à gauche, sous la barre supérieure, avec trois onglets en haut :

- **Bâtiments militaires :** caserne, écurie, tours et autres ;
- **Bâtiments d'allégeance :** les bâtiments de votre foi (bâtiments urbains) ;
- **Bâtiments économiques :** maisons, fermes, stockage et commerce (l'onglet ouvert au départ).

Les bâtiments de l'onglet ouvert sont rangés sur deux colonnes. Cliquez sur l'un d'eux pour commencer à [le placer](../../controls/building-placement.md). L'onglet reste tel que vous l'avez laissé pour le bâtisseur suivant.

## Former et rechercher <!-- #train-and-research -->

![Une caserne forme des lanciers, avec sa file et sa barre de progression](shot:hud-train-queue)

Un bâtiment sélectionné affiche deux colonnes en haut à gauche :

- **à gauche : les unités qu'il forme** (les ordres « Spawn ») ;
- **à droite : ce qu'il recherche.**

Sur un bouton dont la file n'est pas vide :

- **le nombre** en bas à gauche indique combien d'unités attendent, y compris celle en cours ;
- **une barre rouge** en haut du bouton montre l'avancement de celle en cours.

Une unité commandée se place toujours à la fin de la file. Pour les coûts et les durées, voir [Formation et recherche](help:mechanic/training).

### L'ordre des nouvelles unités <!-- #new-units-order -->

Quand un bâtiment a un ordre pour les unités qu'il produit (un point de ralliement, ou « aller couper du bois là-bas »), l'image de cet ordre s'affiche dans le coin inférieur gauche de l'écran. Pour le donner, faites un clic droit sur le sol ou sur une cible, le bâtiment étant sélectionné : voir [Ordres](../../controls/orders.md#a-buildings-new-units).

## Boutons de formation <!-- #formation-buttons -->

![Le cadran de formation dans le panneau de sélection, une ligne sélectionnée](shot:hud-formation-buttons)

Quand une formation est sélectionnée, la fenêtre du [panneau de sélection](selection-panel.md) contient le cadran de formation, comme dans le jeu d'origine : un cadran rond divisé en quatre quartiers, dont chacun montre sa disposition en points.

| Quartier | Disposition |
|---|---|
| En haut à gauche | **Colonne** : des points sur une ligne verticale |
| En haut à droite | **Ligne** : des points sur une rangée horizontale |
| En bas à gauche | **Coin** : un triangle de points |
| En bas à droite | **Cercle** : un losange de points |

- Le quartier de la disposition actuelle est enfoncé (plus clair).
- Si vous passez la souris sur un quartier, il s'éclaire et donne le nom de sa disposition.
- Un quartier dont la disposition est impossible pour l'instant est gris ; l'infobulle dit pourquoi (une armée fantôme ne peut pas changer de disposition).
- Cliquez sur un quartier pour changer la disposition de la formation ; voir [Formations](../../controls/formations.md#the-four-shapes).

Les ordres de la formation (Dissoudre, Charger et les autres) restent sur les [boutons du pourtour](#knuckle-buttons).
