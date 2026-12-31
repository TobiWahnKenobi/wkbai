---
title: Commandes de lecture
order: 100
translation-of: 457ac40b6cd2
---

# Commandes de lecture <!-- #replay-controls -->

![Les commandes de lecture sous la barre supérieure](shot:hud-replay-controls)

Une partie enregistrée se rejoue dans l'écran de jeu normal, avec une barre de commandes au milieu, sous la barre supérieure. Vous pouvez déplacer la caméra, sélectionner des unités pour les examiner et ouvrir les [statistiques et la chronologie](chronicle.md), qui montrent tous les joueurs. Vous ne pouvez pas donner d'ordres : il n'y a pas de boutons d'ordres. Chargez un enregistrement avec **Charger une partie > Enregistrements** (voir [Charger une partie](help:ui/frontend/load)).

## Les commandes <!-- #the-controls -->

De gauche à droite :

- **Lecture / pause** (**P**). Lance aussi un enregistrement [commencé en pause](../frontend/load.md#start-paused).
- **Les vitesses** 0,5x, 1x, 2x, 4x, 8x et 16x ; celle en cours est éclairée. **Pavé num. +** et **Pavé num. −** les font défiler.
- **« >> 1:00 »** avance d'une minute.
- **Journal** ouvre le [journal des événements](#the-event-log) (**L**).
- **Le temps écoulé / la durée totale**, par exemple « 12:40 / 25:03 ».

En dessous, une ligne dit ce qui se passe : « En pause », « Avance rapide jusqu'à 15:00… », « La fin de l'enregistrement », ou « Vitesse 16x (réelle : 6,2x) » quand l'ordinateur ne peut pas aller si vite.

## La barre <!-- #the-bar -->

Sous les boutons, une barre se remplit au fil de la lecture. Des traits y marquent les événements : **rouges** pour les combats, **blancs** pour les colonies et les joueurs. Passez la souris sur un trait pour lire l'événement ; cliquez dessus pour voir le lieu.

## Avancer <!-- #jumping-ahead -->

Cliquez sur la barre **au-delà** de la partie déjà lue pour aller à ce moment, ou appuyez sur « >> 1:00 ». La partie se déroule jusque-là aussi vite que possible sous vos yeux, et le point visé apparaît plus clair sur la barre. Un enregistrement ne peut pas revenir en arrière.

## Le journal des événements <!-- #the-event-log -->

![Le journal des événements de l'enregistrement, tous les filtres activés](shot:hud-replay-log)

**L** ou **Journal** ouvre une fenêtre qui énumère tous les événements annoncés jusque-là, du plus récent au plus ancien, avec leur heure et leur icône. Les boutons du haut les filtrent : **Combats**, **Colonies**, **Bâtiments**, **Unités**. Cliquez sur une ligne pour voir le lieu.

Les lignes sont dans la [langue](help:option/language) que vous avez choisie. Si vous changez de langue, les lignes déjà présentes restent telles quelles ; les nouvelles suivent votre choix.

## Événements <!-- #events -->

Au fil de la lecture, chaque événement est annoncé sur une ligne en haut de l'écran (qui s'efface au bout de 6 secondes) et marqué un moment sur la minicarte :

- les batailles (épées croisées ; un bateau pour une bataille navale), les sièges, les raids et, à la fin d'une bataille, les pertes de chacun ;
- les colonies fondées, les bâtiments terminés, détruits ou capturés ;
- les unités formées (additionnées par joueur toutes les 15 secondes de jeu) ;
- les joueurs vaincus (une croix rouge) ;
- les héros qui se révèlent et ceux qui tombent.

> wkbai : les enregistrements et leur lecture sont propres à wkbai. « Enregistrer la partie », dans les paramètres du salon, active l'enregistrement.
