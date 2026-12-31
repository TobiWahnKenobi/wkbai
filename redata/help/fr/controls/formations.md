---
title: Formations
order: 50
translation-of: def62aa13419
---

# Formations <!-- #formations -->

![Douze lanciers en Ligne, qui pivotent vers la direction tracée](shot:controls-formation-line)

Une formation est un bloc de soldats qui se déplacent et tournent comme un seul homme. Voir [Formations](help:mechanic/formations) pour savoir à quoi elles servent.

## Créer une formation <!-- #making-a-formation -->

1. Sélectionnez **8 soldats ou plus**.
2. Cliquez sur leur bouton **Se mettre en formation**.

Ils prennent leur place, tournés du côté où regardait la plupart d'entre eux. À moins de 8, il ne se passe rien.

## Les quatre formes <!-- #the-four-shapes -->

Quand une formation est sélectionnée, le [pavé de formation](../ui/hud/command-panel.md#formation-buttons), dans la fenêtre du panneau de sélection, change sa forme : Colonne en haut à gauche, Ligne en haut à droite, Coin en bas à gauche, Cercle en bas à droite.

| Forme | Disposition |
|---|---|
| **Ligne** | Large et peu profonde : deux rangs au moins, une douzaine de soldats de front. |
| **Colonne** | Étroite et profonde, pour la marche. |
| **Coin** | Un soldat devant, puis deux, trois, ... : une pointe qui ouvre la voie. |
| **Cercle** | Des anneaux autour d'un centre vide, tous tournés vers l'extérieur. |

## Sélectionner une formation <!-- #selecting-a-formation -->

- Placer le curseur sur un membre éclaire toute la formation ; un clic la sélectionne. Un clic sur un soldat isolé près d'une formation sélectionne les soldats du même type autour de lui, mais jamais les membres d'une formation.
- **Un clic droit à l'intérieur de votre propre formation sélectionnée** est un déplacement vers ce point, et non un ordre visant l'un de ses membres. Un ennemi sous le curseur est quand même attaqué.
- Un cadre tracé autour de ses membres sélectionne la formation, pas les soldats.
- **Espace** mène à son centre.
- Au-dessus du panneau, une ligne donne le nombre d'ennemis qu'elle a tués et ses héros.

## Se déplacer <!-- #moving -->

- **Clic droit** sur le sol : le milieu du premier rang s'arrête sur ce point.
- **Clic droit et glisser** : elle finit aussi tournée dans la direction que vous avez tracée, en pivotant pendant son arrivée ([S'orienter avec le bouton droit](orders.md#facing-with-a-right-drag)).
- Un **Cercle** ne peut pas se déplacer : pour le faire marcher, changez d'abord sa forme.
- Une formation marche aux trois quarts de l'allure de son membre le plus lent. Les rangs arrière passent là où est passé le premier : elle prend donc les virages en bloc.
- Si elle part dans une direction très différente, elle se reforme d'abord dans ce sens, puis se met en marche.

## Combattre <!-- #fighting -->

Un membre pris dans un combat quitte sa place ; les autres resserrent les rangs autour de lui. Un simple déplacement s'interrompt quand le combat commence. Quand plus aucun membre n'est parti se battre, tous reprennent leur place.

## Dissoudre <!-- #breaking-up -->

- **Halte (H)** sur une formation : elle se reforme là où elle se trouve.
- Une formation réduite à **moins de 8** membres se dissout.
- Son bouton **Dissoudre** la dissout aussitôt.
- **Se mettre en formation** avec une formation et des unités isolées sélectionnées : les membres de la formation rejoignent la nouvelle.
- **Entraînement :** une formation ou ses membres ne peuvent pas être envoyés s'entraîner à un [mannequin d'entraînement](../buildings/training-dummy.md). Un soldat qui s'entraîne s'arrête quand il rejoint une formation.

> wkbai : les places dans les formations sont celles de l'original ; la marche le long d'un même tracé et le pivotement sont une imitation fidèle, propre à wkbai, du comportement de l'original.
