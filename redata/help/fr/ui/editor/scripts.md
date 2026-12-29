---
title: Scripts
order: 70
translation-of: 1b8c1e8feba3
---

# Scripts <!-- #scripts -->

Le mode **Scripts** relie la carte aux scripts d'une mission. Une carte d'escarmouche n'en a pas besoin.

Un niveau n'a pas de déclencheurs à lui. Il nomme un **fichier de données du jeu**, et c'est ce fichier qui contient les déclencheurs de la mission. Ceux-ci trouvent les objets du niveau par des **alias** : des listes d'objets nommées, que les données du jeu déclarent et que le niveau remplit.

L'éditeur n'écrit pas de déclencheurs. Vous les écrivez dans le fichier de données du jeu, en dehors du jeu.

## Fichier de données du jeu <!-- #game-set-file -->

Le fichier avec lequel le niveau est enregistré. Pour en changer, tapez le nouveau fichier et cliquez sur **Utiliser pour le niveau enregistré**. Les données du jeu en cours ne changent pas tout de suite : les nouvelles sont chargées la prochaine fois que le niveau enregistré est chargé.

## Alias <!-- #aliases -->

« Alias (31 déclarés par les données du jeu) » : tous les alias que déclarent les données du jeu, chacun avec son nombre d'objets. **Filtre des alias** raccourcit la liste. Cliquez sur un alias pour le choisir ; la ligne en dessous dit combien d'objets il contient et combien sont sélectionnés.

Sélectionnez d'abord les objets, avec l'outil **Sélectionner, déplacer, tourner** du mode [Objets](objects.md#select-move-turn) ou en cliquant dessus sur la carte.

## Ajouter la sélection et Retirer la sélection <!-- #add-the-selection-and-take-the-selection-out -->

Mettent les objets sélectionnés dans l'alias choisi, ou les en retirent.

## Sélectionner ses objets <!-- #select-its-objects -->

Fait des objets de l'alias la sélection, pour que vous les voyiez.

## Vider <!-- #empty-it -->

Retire tous les objets de l'alias choisi.

Les modifications d'alias peuvent être annulées et sont enregistrées avec la carte.
