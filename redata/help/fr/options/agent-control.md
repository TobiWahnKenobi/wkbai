---
title: Contrôle par agent
order: 70
translation-of: cfb1105b2d2f
---

# Contrôle par agent <!-- #agent-control -->

Permet à un programme de cet ordinateur, comme un assistant IA ou un script de test, de jouer à wkbai comme vous le faites : il déplace le curseur, clique et appuie sur des touches, et le jeu en fait des ordres exactement comme avec les vôtres. Il ne donne jamais d'ordres au jeu d'une autre façon. Désactivé par défaut.

Quand le contrôle par agent est activé, tout le monde le voit : « [AGENT] » après le nom du joueur dans le salon, une ligne sous le salon et sous la barre supérieure du jeu qui nomme ceux qui l'ont activé, un message dans la discussion quand on l'active ou le désactive et, sur votre propre écran, une bannière ainsi que le curseur dessiné avec une étiquette « AGENT ». Un hôte peut refuser ces joueurs (voir [Agents joueurs](../ui/frontend/multiplayer/host.md#agent-players)).

![La page Contrôle par agent](shot:options-agent)

## Contrôle par agent <!-- #agent-control -->

L'intitulé exact est « Contrôle par agent (un programme de cet ordinateur joue à votre place) ». Activé : wkbai attend un programme de cet ordinateur sur le port indiqué plus bas. Désactivé (par défaut) : rien ne peut se connecter. S'applique quand vous cliquez sur OK.

Tant que le programme a la main, votre souris et votre clavier sont sans effet dans la fenêtre du jeu, à l'exception de **Ctrl+Alt+F12** ([`agentTakeOver`](help:key/agentTakeOver)), qui vous rend la main ; appuyez de nouveau pour la redonner au programme.

## Son port <!-- #its-port -->

L'intitulé exact est « Son port (127.0.0.1 seulement) » : le port réseau auquel le programme se connecte, de 1024 à 65535. Vide : 7790. Seuls les programmes de ce même ordinateur peuvent se connecter.

## Limite humaine : actions par minute <!-- #human-limit-actions-per-minute -->

L'intitulé exact est « Limite humaine : actions par minute (vide : aucune) » : au plus ce nombre d'actions par minute (jusqu'à 2 000), pour que le programme ne puisse pas jouer plus vite qu'un être humain. Une action, c'est un bouton de la souris ou une touche (autre que Ctrl, Maj et Alt) que l'on enfonce. Vide : aucune limite.

## Modifier une carte <!-- #changing-a-map -->

Là où la triche fonctionne (l'éditeur de cartes, les parties solo en mode triche, les lancements de test), un programme peut aussi modifier la carte par le contrôle par agent : élever, abaisser, aplanir et lisser le sol ou tracer une rampe, peindre le sol, ajouter et supprimer des lacs, placer, supprimer et déplacer des objets, vérifier la carte, déplacer la caméra, annuler, rétablir et enregistrer. Chaque modification est une étape d'annulation de l'[éditeur de cartes](../ui/editor/index.md#undo-and-redo) : Ctrl+Z l'annule donc aussi. Dans une partie normale, rien de tout cela ne fonctionne.

## Limite humaine : temps de réaction <!-- #human-limit-reaction-delay -->

L'intitulé exact est « Limite humaine : temps de réaction en ms (vide : aucune) » : tout ce que le programme demande ne commence qu'après ce nombre de millisecondes (jusqu'à 5 000), car un être humain a besoin de temps pour réagir. Vide : aucun délai.

> wkbai : le contrôle par agent est propre à wkbai, pour tester le jeu et pour des joueurs IA qui jouent franc jeu.
