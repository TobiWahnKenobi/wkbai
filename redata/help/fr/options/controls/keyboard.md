---
title: Clavier
order: 10
translation-of: c5b413e9196b
---

# Clavier <!-- #keyboard -->

Toutes les actions du jeu au clavier, groupées sous des titres, avec deux touches chacune. Toutes les touches peuvent être changées, y compris pour des combinaisons avec Ctrl, Maj et Alt. Ce que fait chaque action est décrit dans [la liste des touches](help:controls/keys).

![Commandes > Clavier](shot:options-keyboard)

## Les groupes <!-- #the-groups -->

- **Caméra :** défiler, tourner la caméra, aller à la sélection.
- **Sélection et ordres :** sélectionner des bâtiments et des unités d'un type donné, donner des ordres comme halte, patrouiller, suivre et protéger, tourner un bâtiment pendant qu'on le place.
- **Groupes :** enregistrer et sélectionner les groupes 0 à 9.
- **Jeu :** le menu du jeu, les options, la discussion, la pause, la vitesse du jeu, les objectifs de la mission, la touche pour reprendre la main au contrôle par agent.
- **Fenêtres et outils :** masquer l'interface, les statistiques, la chronologie, les temps de rendu des images, l'éditeur de cartes.
- **Éditeur de cartes (F8) :** annuler, rétablir, déplacer et tourner des objets dans l'éditeur.
- **Enregistrements :** la pause, le journal, plus vite et moins vite pendant qu'on regarde un enregistrement.
- **Touches de triche (en mode triche seulement) :** affichées en gris ; elles ne fonctionnent que dans une escarmouche avec le [Mode triche](../../ui/frontend/skirmish/weather.md#cheat-mode) activé.

La molette fait défiler la liste ; « Faites défiler pour d'autres touches » s'affiche quand elles ne tiennent pas toutes à l'écran.

## Touche et Seconde touche <!-- #key-and-second-key -->

Les deux boutons de chaque ligne : la première et la seconde touche de l'action, ou « (aucune) ». L'une comme l'autre déclenche l'action.

## Changer une touche <!-- #changing-a-key -->

Cliquez sur le bouton d'une touche : il affiche « Appuyez sur une touche… ». Appuyez sur la touche, ou maintenez Ctrl, Maj ou Alt et appuyez sur la touche pour une combinaison. **Échap** met fin à l'attente et laisse la touche comme elle était.

## Effacer <!-- #clear -->

S'affiche tant qu'une touche est attendue : laisse cette place sans aucune touche.

## Par défaut <!-- #default -->

Rend à l'action ses deux touches d'origine. Grisé quand ce sont déjà celles par défaut.

## Quand une touche est déjà prise <!-- #when-a-key-is-already-used -->

Une touche dont une autre action se sert au même moment et au même endroit a un cadre rouge. Quand vous donnez une telle touche à une action, le jeu vous demande quoi faire :

- **Échanger :** l'autre action reçoit l'ancienne touche de celle-ci.
- **Effacer l'autre :** l'autre action perd la touche.
- **Annuler :** rien ne change.

Il n'y a conflit que là où les deux actions fonctionnent : les touches de l'éditeur de cartes et celles des enregistrements peuvent être les mêmes que celles du jeu, puisqu'elles servent à d'autres moments.

## Tout remettre par défaut <!-- #reset-all-to-defaults -->

Remet toutes les touches de toutes les actions par défaut, après confirmation.

## Conseils <!-- #tips -->

- Les changements sont gardés avec OK et défaits avec Annuler, comme tous les autres paramètres.
- Les touches sont enregistrées dans le fichier de paramètres sous `keyBindings`.

> wkbai : les touches de l'original ne peuvent pas être changées. Celles de wkbai reprennent par défaut les touches de l'original quand il en a une pour l'action (O pour les objectifs de la mission, par exemple), et toutes peuvent être changées.
