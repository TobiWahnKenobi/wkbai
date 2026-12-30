---
title: Feu (balle)
order: 10
translation-of: 1fbf67c3212c
---

# Feu (balle)

## Rôle <!-- #role -->

Le coup de feu du [mousquetaire](../units/gunner.md), du [mousquetaire à baïonnette](../units/gunner-bayonet.md) et du [dragon à cheval](../units/mounted-hand-gunner.md). Faites un clic droit sur un ennemi. Ils tirent aussi d'eux-mêmes sur les ennemis qu'ils voient, sauf si vous leur avez ordonné de [ne pas tirer](hold-fire.md).

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi.
- **Portée :** 70 m pour les mousquetaires, 75 m pour le dragon (champ de vision × 5 m), un peu plus depuis une hauteur. Si la cible est plus loin, le tireur s'approche d'abord à portée. Avec [Tenir la position](hold-ground.md) ou en formation, il renonce.
- **Ligne de tir :** les mousquetaires ne tirent jamais en cloche. Si un mur, un bâtiment ou une crête fait obstacle, le coup ne part pas (un signe montre que le tireur ne voit pas la cible) et aucune munition n'est dépensée.
- **Cadence :** environ un coup toutes les 4,2 s (dragon 4 s), avec un écart aléatoire de 20 % au plus.
- **Dégâts :** 20, moins l'armure de la cible du côté touché ; il en passe toujours au moins 1. +5 % par mètre de hauteur du tireur au-dessus de la cible, jusqu'au double. Une armure à l'épreuve des flèches n'aide pas contre les balles. Un bâtiment perd 1 par balle de mousquetaire, 0,1 par balle de dragon.
- **Précision :** aucun tirage au sort ne décide si le coup porte : la balle touche ce qu'elle rencontre sur sa trajectoire presque rectiligne, mais traverse vos propres unités et celles de vos alliés. Elle se disperse plus qu'une flèche, jusqu'à 5 m environ de part et d'autre à portée maximale, moins avec l'[expérience](../mechanics/experience.md).
- **Munitions :** 15 par coup sur une barre de 250 (16 coups ; dragon 200, 13 coups). La barre remonte toute seule, de 2 points toutes les 2 s environ, et de 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md), d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)).
- **Repli :** pendant qu'il tire, le mousquetaire vérifie toutes les 2 s si de l'infanterie lourde ou de la cavalerie lourde ennemie se trouve à moins de la moitié de sa portée. Si c'est le cas, il s'éloigne et passe de l'autre côté. Il reste sur place avec [Tenir la position](hold-ground.md), en formation, derrière une clôture de pieux, derrière votre propre infanterie lourde ou quand une falaise le sépare de l'ennemi (voir [Harceler](skirmish-mode.md)).
- Cet ordre désactive [Ne pas tirer](hold-fire.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Dragon à cheval](../units/mounted-hand-gunner.md), [Mousquetaire à baïonnette](../units/gunner-bayonet.md), [Mousquetaire](../units/gunner.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

