---
title: Textures
order: 20
translation-of: 432ee4d9daa5
---

# Textures <!-- #textures -->

Le mode **Textures** peint les images du sol. La carte est une grille de cases carrées de 5 m de côté, et chaque case montre une texture : de l'herbe, de la terre, de la roche, du sable, de la neige, un lit de rivière, ou une transition entre deux d'entre eux.

Choisissez un groupe et une texture, puis maintenez le bouton gauche sur le sol et déplacez la souris. Chaque case dont le centre se trouve sous le pinceau reçoit la texture.

## Groupe <!-- #group -->

Les textures de la carte sont réparties en groupes, énumérés par leur nom.

- **Matériaux :** un seul type de sol, comme `GRASS1`, `SAND1`, `SNOW3` ou `MOUNTAIN1`.
- **Transitions :** deux matériaux qui se rejoignent, comme `CLIFF1-SAND1` ou `GRASS1-SNOW4`. Peignez-les le long de la limite entre deux matériaux, pour que l'un se fonde dans l'autre au lieu de s'arrêter sur une arête carrée.

Ces groupes sont ceux du jeu de textures de la carte ; ils peuvent donc différer d'une carte à l'autre.

## La liste des textures <!-- #the-texture-list -->

Les textures du groupe choisi, chacune avec son numéro, puis son fichier image et, entre parenthèses, sa place dans cette image. Cliquez sur l'une d'elles pour peindre avec. Les textures d'un matériau sont des variantes du même sol ; les mélanger cache les répétitions.

## Rayon (m) <!-- #radius-m -->

La taille du pinceau : de 2,5 à 60 mètres. À 2,5 m, il peint une seule case.

## Rotation aléatoire <!-- #random-turn -->

Donne à chaque case son propre nombre de quarts de tour. Une étendue d'une seule texture ressemble alors moins à un motif. Repeindre les mêmes cases conserve leurs rotations.

## Rotation <!-- #turn -->

Quand **Rotation aléatoire** est désactivé : le nombre de quarts de tour de chaque case peinte, de 0 à 3 (« 1 x 90 » est un quart de tour). Tournez les cases de transition jusqu'à ce que leurs bords s'accordent avec ceux de leurs voisines.

## Miroir x et Miroir z <!-- #flip-x-and-flip-z -->

Retournent les cases peintes de gauche à droite (**Miroir x**) ou de haut en bas (**Miroir z**). Avec les rotations, ils donnent toutes les positions possibles d'une case de transition.

## Le sol décide qui peut y marcher <!-- #the-ground-decides-who-can-walk-there -->

Chaque groupe de textures appartient à un type de terrain, et c'est lui qui décide qui peut s'y tenir. Les unités terrestres ne peuvent pas se tenir sur les sols **Coastline** (littoral), **Desert Mountain** (montagne désertique), **Desert Rock** (roche désertique), **Grass 'n' Water** (herbe et eau), **Mountains** (montagnes), **River Bed** (lit de rivière) ou **Water** (eau). Peindre, c'est donc aussi concevoir le niveau :

- une bande de sol de montagne est un mur qu'aucune armée ne peut franchir ;
- une ouverture laissée dans cette bande est un col, par lequel une armée doit passer.

Après avoir peint, lancez [Vérifier](saving.md#check) : l'éditeur vous dit si un joueur est inaccessible par voie de terre.

Le sol compte aussi pour les fermes : une ferme est fertile, ordinaire ou stérile selon le sol sur lequel elle est construite ([les ressources](../../mechanics/resources.md#farms-and-the-ground)).

> wkbai : l'éditeur peint ce que vous choisissez. Il ne vérifie pas que les cases voisines s'accordent ; regardez donc les limites de près.
