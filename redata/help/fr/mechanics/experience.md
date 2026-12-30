---
title: Expérience
order: 80
translation-of: 9a70a898a59f
---

# Expérience <!-- #experience -->

Les unités s'améliorent en combattant. Chacune a une valeur d'**expérience** qui part de 0 et monte jusqu'au maximum de son type. Le panneau de sélection la montre sous la forme d'un arc de 16 segments autour du portrait de l'unité ([panneau de sélection](../ui/hud/selection-panel.md)).

## Comment on la gagne <!-- #how-it-is-gained -->

| Action | Expérience gagnée |
|---|---|
| un coup au corps à corps qui porte | 0,008 |
| une flèche ou un javelot tirés | 0,016 |
| une balle tirée | 0,008 |
| un tir d'engin de siège, une flèche enflammée, de la mitraille, une fusée | 0,02 |
| un coup donné à un [mannequin d'entraînement](../buildings/training-dummy.md) | 0,0025 |

Le **maximum** est de 0,75 pour les simples troupes du début (lanciers, archers, lanceurs de javelot, éclaireurs, mercenaires et autres), de 1 pour la plupart des autres, et de 1,15 pour quelques grandes unités et les héros. Les gains s'arrêtent au maximum.

## Effet <!-- #what-it-does -->

- **Au corps à corps :** l'expérience ajoute à chaque coup la part correspondante de l'attaque de l'unité. À 0,75, un coup fait 75 % de dégâts en plus avant l'armure ; à 1, le double.
- **À distance :** l'expérience rapproche les tirs de leur cible. À portée maximale, la dispersion d'un archer passe de 3 m à 2,25 m quand il est au sommet de son expérience ; celle d'un mangonneau ou d'un trébuchet diminue de moitié. Elle n'augmente pas les dégâts du projectile.
- **En formation,** chaque membre combat avec sa propre expérience ou la moyenne de la formation, selon la plus élevée des deux ([formations](formations.md)).

## Mannequin d'entraînement <!-- #training-dummy -->

Un [mannequin d'entraînement](../buildings/training-dummy.md) (dès que vous avez une caserne) permet aux soldats d'acquérir de l'expérience sans combattre :

- **Quatre à la fois.** Un mannequin a quatre places, deux devant et deux derrière. Une cinquième unité envoyée là va au mannequin le plus proche qui a une place libre dans un rayon de 350 m, ou attend.
- **À mi-chemin seulement.** L'entraînement s'arrête à la moitié de l'expérience maximale de l'unité ; le reste se gagne au combat.
- Utilisez [S'entraîner](../commands/train.md), ou placez le point de ralliement d'une caserne sur un mannequin pour que les nouvelles recrues s'entraînent aussitôt.

![L'arc d'expérience du panneau de sélection pour un chevalier aguerri](shot:mech-experience-arc)

> **wkbai.** wkbai compte aussi les ennemis tués et l'âge de chaque unité, lui donne un nom et fait des meilleurs combattants des héros : voir [histoire des unités et héros](unit-history.md). Cela ne change rien à leur façon de combattre.
