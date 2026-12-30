---
title: Onglet « Composition des armées »
order: 40
translation-of: 16b046b5b48f
---

# Onglet « Composition des armées » <!-- #army-enlistment-tab -->

En [mode Valhalla](settings.md#standard-mode-and-valhalla-mode), vous ne levez pas d'armée pendant la partie : vous l'enrôlez avant. Cet onglet apparaît quand le mode Valhalla est choisi. Dépensez vos points de ressources en compagnies ; au départ, elles se rassemblent autour de votre manoir. Commencer reste grisé tant que chaque joueur humain n'a pas enrôlé une armée.

![L'onglet « Composition des armées » avec quelques compagnies enrôlées](shot:frontend-skirmish-army)

## Allégeance <!-- #alignment -->

Les six boutons en haut à gauche : **Païen**, **Renaissance païenne**, **Renaissance**, **Renaissance impériale**, **Impérial** et **Allégeance aléatoire**. Chaque allégeance a ses propres compagnies. En changer retire de votre armée les compagnies auxquelles la nouvelle n'a pas droit.

**Allégeance aléatoire** tire au sort l'une des cinq au début de la partie, puis des compagnies de celle-ci au hasard tant qu'il reste des points. Vous n'enrôlez alors rien vous-même.

## Troupes <!-- #weapon-platforms -->

Les boutons sous les allégeances filtrent la liste des compagnies. Après « Troupes », ils portent : **toutes**, **infanterie lourde**, **infanterie légère**, **cavalerie lourde**, **cavalerie légère** et **divers** (les compagnies qui ne sont rien de tout cela).

## Points de ressources restants <!-- #resource-points-left -->

Ce qui vous reste des points de ressources fixés dans l'[onglet « Paramètres »](settings.md#resource-points). Le nombre devient rouge si l'armée coûte plus que ce que vous avez.

## Compagnies <!-- #companies -->

Les compagnies de votre allégeance et du type de troupes choisi, chacune avec son coût en points. Celles qui sont devenues trop chères pour vous sont grisées. Un clic affiche les détails d'une compagnie ; un double clic l'enrôle.

## Unités choisies <!-- #chosen-units -->

Les compagnies déjà dans votre armée, avec leur coût. Un double clic en renvoie une.

## Enrôler <!-- #enlist -->

Ajoute la compagnie sélectionnée à votre armée. Une même compagnie peut être enrôlée plusieurs fois. Grisé quand elle est trop chère pour vous.

## Renvoyer <!-- #disband -->

Retire la compagnie sélectionnée de votre armée et vous rend ses points.

## Les détails de la compagnie <!-- #the-companys-details -->

Le panneau de droite montre l'image, le nom, le type d'unité, le coût et la description de la compagnie sélectionnée.

## Sauvegarder et charger des armées <!-- #saving-and-loading-armies -->

Le panneau du bas garde des armées pour une autre partie :

- **Nom du fichier :** le nom sous lequel sauvegarder l'armée (40 caractères au plus).
- **Sauvegarder l'armée :** sauvegarde sous ce nom votre allégeance et vos compagnies.
- **La liste des armées sauvegardées :** un clic en sélectionne une ; un double clic la charge.
- **Charger l'armée :** remplace votre armée par celle qui est sélectionnée. Les compagnies qui n'existent plus sont laissées de côté.

Les armées sauvegardées sont dans votre dossier personnel (`%APPDATA%\wkbai\saved\Armies`).

## En multijoueur <!-- #in-multiplayer -->

Un invité ouvre le même panneau avec le bouton **Composition des armées** du [salon de l'invité](../multiplayer/guest.md#army-enlistment) ; l'hôte voit les points de chaque invité dans la liste des positions. Les généraux IA composent eux-mêmes leurs armées.

> wkbai : l'onglet reprend la composition des armées de l'original, avec ses allégeances, ses filtres et ses boutons.
