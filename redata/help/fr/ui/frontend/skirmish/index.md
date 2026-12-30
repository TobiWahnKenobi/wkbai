---
title: Salon d'escarmouche
order: 50
translation-of: e59c020da9d3
---

# Salon d'escarmouche <!-- #skirmish-lobby -->

Préparez une partie contre des généraux IA sur n'importe quelle carte : qui joue à chaque position de départ, la carte et les règles et, ce qui est propre à wkbai, le jour et la nuit, les saisons, la météo et le vent. Cliquez ensuite sur Commencer.

Le même salon, complété d'une liste d'invités et d'une discussion, est le salon de l'hôte d'une [partie multijoueur](../multiplayer/host.md).

![Le salon d'escarmouche, onglet « Joueurs »](shot:frontend-skirmish-players)

## Les onglets <!-- #the-tabs -->

- **[Joueurs](players.md) :** les positions de départ : vous, des généraux IA ou personne, avec couleurs et équipes.
- **[Paramètres](settings.md) :** la carte, les ressources de départ, le mode de jeu et les options des règles.
- **[Saisons et météo](weather.md) :** le jour et la nuit, les saisons, la météo, le ciel et le courant des rivières.
- **[Vent et marées](wind.md) :** la direction et la force du vent, son influence sur la partie, et le flux et le reflux de la mer.
- **[Composition des armées](army.md) :** en mode Valhalla seulement : les compagnies avec lesquelles votre armée commence.

## Commencer <!-- #start -->

Lance la partie avec cette configuration. Le bouton est grisé tant que quelque chose empêche de commencer ; la raison s'affiche en rouge à côté.

## Pourquoi Commencer est grisé <!-- #why-start-is-grey -->

- **Aucune carte choisie :** choisissez-en une dans l'[onglet « Paramètres »](settings.md#the-map-list).
- **Des généraux IA sur une carte d'îles :** l'IA ne sait pas jouer sur « Trois îles » et « Quatre îles » ; donnez ses positions à des humains, videz-les ou choisissez une autre carte.
- **Deux joueurs de la même couleur :** chaque joueur doit avoir la sienne ; cliquez sur une couleur dans l'[onglet « Joueurs »](players.md#colour) pour la changer.
- **Valhalla sans armée :** en mode Valhalla, chaque joueur humain doit enrôler une armée dans l'[onglet « Composition des armées »](army.md).
- **Aucune position humaine :** il faut qu'une position soit la vôtre.
- En multijoueur aussi : un invité qui n'est pas prêt, ou une position tenue par un invité qui est parti.

## Questions au moment de commencer <!-- #questions-at-the-start -->

Certaines configurations sont permises, mais le jeu demande d'abord confirmation :

- **Un seul joueur :** commencer sans aucun adversaire.
- **Tout le monde dans la même équipe :** personne à combattre.
- **Trop d'invités** (multijoueur) : les invités sans position, au-delà du nombre de spectateurs autorisés, sont exclus au début de la partie.

## Retour <!-- #back -->

Revient au [menu principal](../main.md). Échap fait de même. Le salon garde sa configuration pour la prochaine fois que vous l'ouvrez, jusqu'à la fermeture de wkbai.

## Conseils <!-- #tips -->

- Le salon se souvient de la dernière carte choisie ; une nouvelle carte répartit de nouveau les positions (vous à la première, des généraux IA aléatoires aux autres).
- Survolez un général IA dans la liste pour lire son histoire avant de le choisir.

> wkbai : les vérifications avant le départ sont celles de l'original, dans le même ordre. Saisons et météo, l'IA Lua, l'IA des ministères, l'IA agressive et « Enregistrer la partie » sont propres à wkbai.
