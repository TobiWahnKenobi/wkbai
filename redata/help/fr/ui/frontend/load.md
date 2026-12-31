---
title: Charger une partie
order: 30
translation-of: ba703abaa134
---

# Charger une partie <!-- #load-game -->

Ouvre une sauvegarde ou relit une partie enregistrée. On y accède depuis le [menu principal](main.md) et depuis le [menu en jeu](ingame-menu.md).

![Charger une partie, avec la liste des sauvegardes](shot:frontend-load)

## Les onglets <!-- #the-tabs -->

- **Escarmouche :** toutes les sauvegardes : les vôtres, et les scénarios livrés avec le jeu sous forme de sauvegardes (par exemple « Marjoria's Keep »).
- **Campagne** et **Multijoueur :** grisés pour l'instant. Les sauvegardes ne sont pas encore triées par mode : elles sont donc toutes sous Escarmouche.
- **Enregistrements :** les parties enregistrées, voir plus bas.

## La liste <!-- #the-list -->

Une ligne par sauvegarde, par nom. Un clic en sélectionne une ; un double clic la charge aussitôt. La molette fait défiler la liste ; s'il y a trop de parties pour l'écran, la barre de défilement de droite aussi.

## Enregistrements <!-- #replays -->

Les parties enregistrées avec **Enregistrer la partie**, dans l'[onglet « Paramètres »](skirmish/settings.md#record-game) du salon d'escarmouche, les plus récentes d'abord, sur quatre colonnes :

- **Nom :** le nom de l'enregistrement (au départ, la carte, la date et l'heure).
- **Carte :** la carte sur laquelle la partie s'est jouée.
- **Enregistré le :** la date.
- **Durée :** combien de temps la partie a duré.

Un enregistrement rejoue toute la partie dans le jeu lui-même, telle qu'elle s'est déroulée, sans brouillard de guerre. Pendant la lecture, vous pouvez le mettre en pause, changer sa vitesse et avancer d'un bond ; voir [regarder un enregistrement](help:ui/hud/replay).

![L'onglet « Enregistrements »](shot:frontend-load-replays)

## Charger <!-- #load -->

Charge la sauvegarde sélectionnée ou lance l'enregistrement sélectionné. Un double clic sur une ligne fait de même.

## Renommer <!-- #rename -->

Dans l'onglet « Enregistrements » seulement : donne un nouveau nom à l'enregistrement sélectionné. Une boîte s'ouvre avec le nom à changer ; **OK** (ou Entrée) garde le nouveau nom, **Annuler** (ou Échap) laisse l'ancien. Seul le nom affiché change, pas le dossier de l'enregistrement.

## Supprimer <!-- #delete -->

Supprime la sauvegarde sélectionnée après confirmation. Seules les sauvegardes que vous avez faites peuvent être supprimées ; celles du jeu et ses niveaux ne peuvent pas l'être, et le bouton reste alors grisé. Les fichiers annexes de la sauvegarde disparaissent avec elle.

## Commencer en pause <!-- #start-paused -->

Le réglage à droite de Retour, désactivé au départ. Activé : une sauvegarde ou un enregistrement attend une fois chargé. Une sauvegarde montre la météo, le vent et la marée qu'elle avait, et reprend quand vous appuyez sur la touche de pause (P). Un enregistrement démarre avec sa propre [touche de pause](../../controls/keys.md#replays) (P aussi, au départ) ou le bouton de lecture ; un bond en avant le fait avancer et le laisse en pause. C'est le même réglage que dans le salon d'escarmouche : voir [Commencer en pause](skirmish/settings.md#start-paused).

## Retour <!-- #back -->

Revient à l'écran d'où vous venez. Échap fait de même.

## Conseils <!-- #tips -->

- Vos sauvegardes sont dans votre dossier personnel, `%APPDATA%\wkbai\saved\Save_Games`, jamais dans le dossier du jeu.
- Une partie multijoueur sauvegardée se reprend depuis [Multijoueur > Charger une partie](multiplayer/index.md#load-game), et non d'ici, pour que les autres joueurs puissent retrouver leur place.

> wkbai : les enregistrements sont propres à wkbai. Les sauvegardes sont écrites dans le format texte du jeu d'origine.
