---
title: Sauvegardes et enregistrements
order: 220
translation-of: 5dcc459c965d
---

# Sauvegardes et enregistrements <!-- #saves-and-replays -->

## Sauvegarder <!-- #saving -->

- **Sauvegarder** et **Sauvegarder sous** se trouvent dans le menu en jeu (Échap). Les sauvegardes vont dans votre propre dossier (`saved\Save_Games` sous `%APPDATA%\wkbai`), jamais dans le dossier du jeu.
- Une sauvegarde contient toute la partie : chaque unité et chaque bâtiment avec ses ordres (les patrouilles avec leurs points et le prochain à rejoindre, la cible de ralliement d'un bâtiment avec l'endroit où elle a été vue en dernier), les réserves et les recherches des joueurs, les relations, les offres et l'état de l'IA. Elle garde aussi les repères d'objectif sur la minicarte et, pour un joueur repris par un général IA, le type de joueur qu'il était avant : un humain qui reprend la place joue donc comme avant. Une partie chargée reprend là où elle en était : une formation qui se met en place ou qui marche continue, avec chaque membre à sa place et à son allure ; une unité au milieu d'une action qui ne peut pas être interrompue (un lance-fusées qu'on attelle, l'ascension d'une tour de siège, la mèche d'une charrette explosive) reçoit tout de même son ordre suivant ; une attaque contre un ennemi inaccessible est tout de même abandonnée ; les unités oisives déclenchent toujours les scripts qui les attendent, une recrue quitte toujours son mannequin, un travailleur à son arbre ou à son champ continue exactement comme il l'aurait fait, une unité garde sa taille (et ses flèches partent de la même hauteur), une flèche ou un tir en vol poursuit sa course, et une armée de l'IA qui a renoncé à poursuivre un ennemi en fuite le laisse encore tranquille pour le reste de ses 30 secondes ; les valeurs que les scripts du jeu gardent pour chaque joueur au sujet d'un autre sont conservées elles aussi. [La vision de nuit](day-night.md#night-sight) reste aussi courte qu'elle l'était, et une [révélation passagère](fog-of-war.md#brief-reveals) s'achève au moment prévu ; un général IA garde son caractère et ses réglages. Sauvegarder de nouveau une partie chargée écrit le même fichier. wkbai garde ses propres ajouts à côté du fichier de sauvegarde : les réglages de l'IA, la météo et la saison, les déguisements, l'histoire des unités et la chronologie. Avec la glace, les marées ou le courant des rivières activés, une partie chargée les a dès le premier instant, tout comme un invité qui rejoint une partie en cours, pour la première fois ou à nouveau.
- **Charger** (menu principal ou menu en jeu) ramène la caméra de chaque humain à sa position de départ.
- **Supprimer :** l'écran Charger une partie permet de supprimer vos propres sauvegardes ; celles du jeu ne peuvent pas l'être.
- **Multijoueur :** seul l'hôte sauvegarde, ainsi que chaque invité quand l'hôte quitte une partie en cours ([multijoueur](multiplayer.md#the-host)). Une sauvegarde garde les généraux IA avec lesquels la partie a été jouée.

wkbai écrit ses sauvegardes dans le format texte de l'original, et lit celles de l'original.

## Ce qu'une sauvegarde ne garde pas <!-- #not-kept-by-a-save -->

- Le plan en cours de l'IA repart de zéro après le chargement (ses villes, ses armées et ses ordres restent).
- Les fenêtres de texte du jeu ouvertes au moment de sauvegarder ne reviennent pas.
- Les unités et les bâtiments que les données du jeu ne connaissent pas (une sauvegarde d'une carte ou d'un mod faits pour d'autres données) sont ignorés, avec tout ce qu'ils contiennent ; le reste de la partie se charge.
- Une sauvegarde endommagée (une ligne manquante, un nombre hors limites) se charge quand même, sans ce qui ne peut pas être lu. Une sauvegarde tronquée au point d'avoir perdu ses données du jeu ou son niveau ne peut pas être jouée : wkbai vous le dit et se ferme.

## Enregistrements <!-- #recordings -->

> **wkbai.** Les enregistrements et leur lecture sont propres à wkbai.

- Activez **Enregistrer la partie** dans les paramètres du salon. En multijoueur, l'hôte enregistre aussi, de même que chaque invité dans une partie en lockstep. Un invité peut également enregistrer de lui-même les parties qu'il rejoint ([l'option](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- Un enregistrement n'est pas un film : il garde le départ et tous les ordres donnés, ce qui permet de rejouer la partie exactement comme elle s'est déroulée. Une partie de 25 minutes sans ordres humains prend quelques octets ; avec les vôtres, un peu plus.
- Comme la partie est rejouée, un enregistrement fait avec une autre version de wkbai peut s'écarter de la partie d'origine. C'est le cas des enregistrements de la version 0.9.2 ou antérieure avec des joueurs IA ou des tirs : l'IA joue désormais autrement, et les projectiles touchent les unités bien plus souvent.
- Les enregistrements se trouvent dans `saved\Recordings`, un dossier par partie.
- Si un enregistrement ne peut plus être écrit (disque plein, par exemple), il s'arrête au dernier morceau écrit en entier, et la partie continue ; le [journal](../troubleshooting.md#the-log) l'indique. La lecture va alors jusqu'à ce point. Un enregistrement qui ne peut même pas commencer ne laisse rien dans la liste.

## Regarder un enregistrement <!-- #watching-a-replay -->

Ouvrez **Charger une partie → Enregistrements** ([commandes de lecture](../ui/hud/replay-controls.md)). La liste montre le nom, la carte, la date et la durée de chaque enregistrement ; *Renommer* lui donne un nom de votre choix.

- Vous regardez à la place du joueur enregistré, **sans brouillard de guerre**, et ne pouvez pas donner d'ordres.
- **Commandes :** pause et lecture (P), vitesses de 0,5× à 16× (+ et − du pavé numérique) et un saut en avant. Un enregistrement ne peut pas revenir en arrière.
- **La barre de progression** marque les batailles (en rouge) et les nouvelles colonies (en blanc) de la partie ; cliquez sur un repère pour y sauter.
- **Les annonces** en haut : batailles et sièges, bâtiments terminés, détruits ou capturés, joueurs vaincus et unités formées, avec des repères sur la minicarte. **L** en ouvre la liste complète ; cliquez sur une entrée pour y déplacer la caméra.
- Un enregistrement endommagé se joue sans ce qui ne peut pas être lu (un ordre pour une unité absente est ignoré). S'il est totalement illisible, il est refusé avec un message « Erreur : … », et wkbai se ferme.

![Un enregistrement avec ses commandes, la barre de progression et l'annonce d'une bataille](shot:mech-replay-viewer)
