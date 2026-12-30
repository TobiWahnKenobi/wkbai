---
title: Victoire et défaite
order: 190
translation-of: a5177036a651
---

# Victoire et défaite <!-- #victory-and-defeat -->

## Mode standard <!-- #standard-mode -->

- **Vous perdez** quand votre dernier manoir, donjon, château ou palais est détruit. Tout ce que vous possédez encore tombe alors aussi : vos unités disparaissent et vos bâtiments s'effondrent. Vous perdez également s'il ne vous reste plus rien du tout.
- **Vous gagnez** quand vous êtes le dernier joueur debout, ou quand tous ceux qui restent sont vos alliés : les alliés gagnent ensemble.
- Un message avertit les joueurs qui perdent ; vous pouvez rester et regarder la suite de la partie sans brouillard ([brouillard de guerre](fog-of-war.md#settings)), ou partir.

### Pièce du roi <!-- #king-piece -->

Avec **Pièce du roi** activé dans le salon, chaque joueur reçoit aussi un **roi**, qui se tient devant le manoir au début. Il a l'apparence du seigneur de son camp et change avec votre [allégeance](alignment.md).

- **Vous perdez** quand votre roi est tué, ou quand la résidence où il s'est installé est détruite. Il change de siège en entrant dans une autre de vos résidences.
- Protégez-le : mettez-le en garnison, faites-le garder, ne l'envoyez pas à la guerre.

## Mode Valhalla <!-- #valhalla-mode -->

Une bataille sans économie : des armées achetées avant la partie se disputent des drapeaux.

- **L'armée :** dans l'onglet *Composition des armées* du salon, chaque joueur dépense des **points de ressources** (2500 par défaut) pour des compagnies de son allégeance ([Composition des armées](help:ui/frontend/skirmish/army)). Au début, tout disparaît sauf votre manoir ; vos compagnies se rassemblent autour de lui et se forment en colonne.
- **La nourriture :** vous commencez avec *Nourriture du mode Valhalla* (20 000 par défaut) pour l'entretien de votre armée ; il n'y a pas de fermes pour en produire davantage.
- **Les vies :** quand *Vies par unité* est réglé, un soldat tombé revient en renfort aux points de rassemblement de votre manoir tant qu'il lui reste des vies. *Illimitées* (par défaut) ramène tout le monde.
- **Les drapeaux :** la carte a des drapeaux à capturer (4 par défaut). Prenez-en un avec [Capturer](../commands/capture.md) en amenant une unité à côté. Chaque drapeau que vous tenez ajoute chaque seconde ses points de victoire à votre score.
- **Vous gagnez** en atteignant la **Limite de points de victoire** (10 000 par défaut), ou en étant la dernière armée debout (avec vos alliés).

Les règles des drapeaux sont les scripts « King of the Hill » (Roi de la colline) des données du jeu.

> **wkbai.** Le script livré avec le jeu annonçait la défaite au joueur qui atteignait la limite de points de victoire, et la victoire au perdant. Le correctif de wkbai donne la victoire au bon joueur.

## La campagne <!-- #the-campaign -->

Chaque province de la [campagne Kingmaker](campaign.md) a ses propres objectifs, donnés au début et dans les objectifs de mission (O). Une victoire conquiert la province ; une défaite vous ramène au menu principal sans rien vous rapporter.

![Le message de victoire après la chute du dernier manoir ennemi](shot:mech-victory-message)
