---
title: Bâtiments et construction
order: 50
translation-of: 59bd1e56ecc8
---

# Bâtiments et construction <!-- #buildings-and-construction -->

## Placer un bâtiment <!-- #placing-a-building -->

Choisissez un bâtiment dans le menu Bâtiments militaires, Bâtiments d'allégeance ou Bâtiments économiques de la barre du haut (ou avec les boutons de construction d'un paysan) et déplacez-le au-dessus du sol. Ses cases sont vertes là où il peut se dresser et rouges là où il ne le peut pas ; un cadre rouge sous le curseur dit pourquoi. `[` et `]` (les deux touches à droite du P) le font tourner d'un quart de tour avant de le placer.

- **Le coût est payé quand vous placez les fondations.** Un bâtiment dont le bouton est gris attend des ressources ; un bouton fantôme indique le bâtiment ou la recherche qui manque encore ([allégeance](alignment.md), [formation et recherche](upgrades-and-research.md)).
- **Les bâtiments urbains** (caserne, église, boutiques et autres) doivent se rattacher à votre **ville** : leur contour doit empiéter sur la surface de la ville ou sur ses murs. La ville commence avec le terrain de votre manoir et grandit avec chaque bâtiment urbain : une longue rue de bâtiments peut donc mener loin du manoir.
- **Les murs poussent tout seuls.** Chaque nouveau bâtiment urbain repousse la palissade de la ville autour de lui ; les anciens pans restés à l'intérieur disparaissent. Construire par-dessus une porte est refusé.
- **Une porte se place dans un mur.** Pointez-la sur une portion droite de votre propre mur : elle s'aligne sur lui et remplace les pans qui se trouvent dessous ([placer des bâtiments](../controls/building-placement.md#a-gatehouse-in-a-wall)).
- **Un [village](../buildings/village-wood.md)** fonde sa propre colonie : il doit être à l'écart de toute ville.
- **Les fermes et autres bâtiments de campagne** se dressent hors des murs ; une ville ne peut pas s'étendre autour de l'un d'eux.
- Le sol sous un nouveau bâtiment est aplani.

## La construction <!-- #building-it -->

- Les paysans qui ont reçu l'ordre [Construire](../commands/build.md) élèvent les fondations pas à pas. Chaque coup ajoute une part fixe de sa solidité : deux bâtisseurs finissent donc deux fois plus vite.
- La charpente monte au fil du travail ; à pleine solidité, elle devient le bâtiment terminé, qui peut alors remplir son rôle.
- Certains bâtiments n'en débloquent d'autres qu'une fois terminés ; d'autres dès que leurs fondations sont posées ([allégeance](alignment.md)).

## Solidité, dégâts et réparation <!-- #strength-damage-and-repair -->

La santé d'un bâtiment est sa **solidité** (la barre au-dessus de lui, et son panneau).

- **Son aspect :** au-dessus de 75 % il est intact, au-dessus de 33 % endommagé, en dessous délabré.
- **Qui peut l'abîmer :** les soldats ordinaires l'égratignent à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](siege.md)).
- **[Réparer](../commands/repair.md) :** les paysans réparent un cran par seconde. Réparer un bâtiment de zéro jusqu'au bout coûte **la moitié de son prix** ; chaque cran en coûte sa part. S'il manque des ressources, ils attendent et réessaient toutes les 3 secondes.
- **Détruit :** à 0, un bâtiment s'effondre en une ruine qui n'appartient à personne.
- **Démolir le vôtre :** un bâtiment que vous supprimez rend la moitié de son prix de réparation, en proportion de la solidité qu'il lui restait ; des fondations rendent ce qui a été payé pour elles.

## Incendie <!-- #fire -->

- Les flèches enflammées, le feu grégeois, les fusées, les espions incendiaires et la foudre mettent le feu aux bâtiments.
- Un bâtiment en feu perd régulièrement de la solidité, et l'incendie grandit. Il peut gagner d'autres bâtiments dans un rayon de 25 m. Les murs ne brûlent pas.
- Un incendie ne s'éteint pas tout seul : il consume le bâtiment si des paysans ne l'éteignent pas. Mieux un bâtiment est protégé contre le feu, moins une flèche enflammée l'embrase souvent.
- **Avec les saisons de wkbai**, la pluie éteint d'elle-même les bâtiments en feu (environ 2,5 minutes de pluie, une minute de forte pluie), et la neige sur un toit rend l'incendie moins violent et lui fait moins souvent gagner ce bâtiment ([pluie et neige sur les bâtiments en feu](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- Les paysans qui ont reçu l'ordre [Éteindre le feu](../commands/extinguish.md) l'éteignent. La minicarte signale les bâtiments en feu par un cercle orange.

## Garnisons <!-- #garrisons -->

Les unités peuvent se [mettre en garnison](../commands/garrison.md) dans certains bâtiments. Les unités de tir font feu depuis l'intérieur. Dans le manoir et ses étapes suivantes (donjon, château, palais), seuls entrent les paysans, par l'ordre [Refuge](../commands/ring-bell.md), et le baron Artos ; vos soldats vont dans les forts, les tours et les églises. La page de chaque bâtiment dit qui peut y entrer et comment il tire.

| Bâtiment | Places |
|---|---|
| Manoir, donjon, château, palais | 50 |
| Église | 20 |
| Forteresse sainte | 20 |
| Fort en bois | 10 |
| Tour de guet, tours | 5 |

- Un fort ne tire que si quelqu'un est à l'intérieur.
- Quand un bâtiment tombe sous **10 %** de sa solidité, ou qu'il est détruit, tous ses occupants sortent en courant à 10 à 20 m de là. Personne ne meurt avec lui.

## Capture <!-- #capture -->

Dans le jeu tel qu'il est livré, seuls les drapeaux du mode Valhalla peuvent être capturés : amenez une unité à côté de l'un d'eux (à moins de 5 m) avec [Capturer](../commands/capture.md) ([victoire et défaite](victory-conditions.md#valhalla-mode)). Sinon, les bâtiments ne changent de mains que par les scripts d'un niveau de campagne.

![Une ville qui grandit : un nouveau bâtiment placé au bout d'une rue, la palissade qui s'étend](shot:mech-city-placement)

> **wkbai.** La règle des villes de l'original est suivie à la lettre : un coin situé dans la ville compte double. wkbai affiche la raison du refus dans le cadre rouge de l'original. Dans la météo de wkbai, la foudre ne fait qu'égratigner un bâtiment (6 % de sa solidité), mais elle y met le feu.
