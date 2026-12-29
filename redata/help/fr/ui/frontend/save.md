---
title: Sauvegarder sous
order: 35
translation-of: 930477d27d97
---

# Sauvegarder sous <!-- #save-game-as -->

Sauvegarde la partie en cours sous un nom. L'écran s'ouvre depuis le [menu en jeu](ingame-menu.md) (Échap) avec **Sauvegarder sous**, ou avec **Sauvegarder** la première fois que vous sauvegardez une partie.

![La fenêtre Sauvegarder sous](shot:frontend-save)

## La liste des sauvegardes <!-- #the-list-of-saves -->

Vos sauvegardes jusqu'ici. Un clic sur l'une d'elles inscrit son nom en bas, pour que vous puissiez l'écraser. Un double clic l'écrase directement (après confirmation).

## Nom du fichier <!-- #filename -->

Le nom de la sauvegarde. Le champ contient au départ le dernier nom sous lequel cette partie a été sauvegardée. Les caractères interdits dans un nom de fichier (`\ / : * ? " < > |`) sont ignorés, et un nom fait uniquement de points n'est pas accepté.

## Sauvegarder <!-- #save -->

Sauvegarde la partie. Si une sauvegarde de ce nom existe déjà, le jeu demande s'il faut l'écraser. Entrée dans le champ du nom fait de même. Une fois la sauvegarde écrite, « Partie sauvegardée » apparaît et vous revenez au menu en jeu ; si elle ne peut pas être écrite, un message le dit. Chaque sauvegarde est d'abord écrite à côté de son emplacement, entièrement transférée sur le disque, et mise en place seulement quand elle est complète : si le jeu s'arrête en chemin, si le courant est coupé ou si l'ancienne sauvegarde ne peut pas être remplacée (un fichier en lecture seule, par exemple), l'ancienne reste telle qu'elle était. Les restes d'une sauvegarde interrompue sont effacés.

## Retour <!-- #back -->

Revient au menu en jeu sans sauvegarder.

## Conseils <!-- #tips -->

- **Sauvegarder**, dans le menu en jeu, écrase directement la dernière sauvegarde utilisée, sans passer par cette fenêtre.
- On peut sauvegarder en solo et en tant qu'hôte d'une partie multijoueur. L'invité d'un autre joueur ne peut pas sauvegarder ; les boutons sont grisés.

> wkbai : les sauvegardes sont écrites au format du jeu d'origine et ressemblent donc aux siennes. Quelques éléments que l'original conserve ne sont pas encore sauvegardés : après le chargement, l'IA reprend son plan depuis le début.
