---
title: Placer des bâtiments
order: 60
translation-of: dbfdfb4d87b3
---

# Placer des bâtiments <!-- #placing-buildings -->

![Une caserne en cours de placement : l'emprise en vert, le cercle de portée](shot:controls-placement-valid)

## Pour commencer <!-- #starting -->

Sélectionnez un ou plusieurs paysans (ou d'autres bâtisseurs) et cliquez sur un bâtiment dans le [menu de construction](../ui/hud/command-panel.md#build-menu), en haut à gauche.

## L'aperçu <!-- #the-preview -->

Le bâtiment suit la souris sur le sol, calé sur les cases de 5 m de la carte, et s'affiche **tel qu'il sera une fois terminé** :

- **vert :** il peut se dresser là ;
- **rouge :** il ne peut pas ;
- **carrés au sol :** un par case occupée, vert ou rouge, pour que vous voyiez quelles cases gênent ;
- **cercles de portée :** certains bâtiments montrent jusqu'où s'étend leur action.

## Le tourner <!-- #turning-it -->

- **[** le tourne d'un quart de tour dans un sens, **]** dans l'autre.
- Ce sont les deux touches à droite du P, quel que soit le caractère qu'elles portent sur votre clavier (^ et $ sur un clavier français).
- Un nouveau choix commence sans rotation. Actions du clavier : [Tourner le bâtiment à placer](keys.md#selection-and-orders).

## Le poser <!-- #placing-it -->

- **Clic droit :** les fondations sont posées et les bâtisseurs sélectionnés vont le construire.
- **Maj + clic droit :** les bâtisseurs l'ajoutent à leur file, et vous continuez à placer : un nouveau clic droit en pose un autre du même type.
- **Ctrl + clic droit :** ils le construisent en premier, et vous continuez aussi à placer.
- **Clic gauche :** arrête le placement sans rien construire.

## Pourquoi il ne peut pas aller là <!-- #why-it-cant-go-there -->

![Un aperçu rouge avec le message « Construction impossible ici »](shot:controls-placement-refused)

Là où il est refusé, un cadre rouge sombre sous le curseur dit pourquoi, avec les mots du jeu :

- le terrain est occupé (un autre bâtiment, un arbre, une unité qui gêne) ;
- le terrain ne convient pas (de l'eau, par exemple) ou il est trop pentu ;
- il empiète sur un bâtiment voisin ;
- il doit être **rattaché à une ville** : les bâtiments urbains se placent à l'intérieur ou tout contre l'enceinte d'une ville, autour de votre manoir, donjon, château ou palais ;
- il doit être **à l'écart de toute ville** (un nouveau centre de village) ;
- un nouveau mur traverserait une porte fortifiée, ou un bâtiment rural se retrouverait dans l'enceinte.

## Fermes et sols fertiles <!-- #farms-and-fertile-soil -->

Pendant que vous placez une ferme, une infobulle évalue le sol au-dessous : aride, ordinaire ou fertile, avec sa fertilité en pourcentage (de 50 à 150 %). Voir [l'agriculture](help:mechanic/farming).

## Tracer un mur <!-- #laying-a-wall -->

Un mur (palissade, mur fortifié, mur crénelé, rempart) se trace en faisant glisser la souris :

- **Maintenez le bouton droit** à l'endroit où le mur commence, faites glisser jusqu'à celui où il doit finir, puis relâchez.
- **En ligne droite :** si vous suivez une rangée ou une colonne de cases, vous obtenez un seul tronçon droit.
- **Avec un angle :** écartez-vous de cette ligne et le mur tourne une fois, à angle droit. Le premier tronçon suit le plus grand côté de votre tracé, une pièce d'angle marque le tournant, et le second tronçon va jusqu'à la case sous le curseur.
- **L'aperçu** montre chaque élément du mur, l'angle compris, en vert ou en rouge. Un élément rouge n'est pas posé ; les autres le sont.
- **Les bâtisseurs** construisent les éléments dans l'ordre, du début à la fin en passant par l'angle. Maj et Ctrl fonctionnent comme pour tout bâtiment.

## Les murs autour d'une ville <!-- #walls-round-a-city -->

Quand un bâtiment urbain agrandit une ville, l'aperçu montre les poteaux à bannière du nouveau tronçon de palissade qui l'entourera, sur des cases vertes. Les anciens murs qui se retrouveraient à l'intérieur de la ville disparaissent de l'aperçu : ils seront démolis.

## Une porte dans un mur <!-- #a-gatehouse-in-a-wall -->

Une porte fortifiée se construit dans un mur, comme dans l'original :

- **Visez votre mur.** Amenez la porte sur un tronçon droit de votre propre mur. L'aperçu se cale sur l'élément de mur sous le curseur, même quand le point du sol visé se trouve une ou deux cases derrière, et oriente la porte dans le sens du mur.
- **Posez-la.** Les éléments de mur qu'elle recouvre disparaissent de l'aperçu ; une fois la porte posée, ils ne sont plus là, et les extrémités du mur touchent la porte.
- **Où elle ne peut pas aller :** sur l'angle d'un mur, sur une autre porte, en travers d'une suite de fondations de mur ou sur le mur d'un autre joueur.

> wkbai : l'aperçu, les carrés au sol, le message de refus et les quarts de tour reprennent l'original. Le tracé de mur qui tourne une fois à angle droit est propre à wkbai. Les règles des villes sont celles de l'original, tirées de son code.
