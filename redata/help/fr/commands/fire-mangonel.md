---
title: Feu (mangonneau)
order: 10
translation-of: 3c852a4f5a34
---

# Feu (mangonneau)

## Rôle <!-- #role -->

Le tir du [mangonneau](../units/mangonel.md) et de la [caraque](../units/mangonel-boat.md) : un lourd boulet de pierre qui fracasse les bâtiments et blesse toutes les unités autour du point de chute. Faites un clic droit sur une unité ou un bâtiment de l'ennemi.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi. Le curseur indique « trop près » pour une cible à moins de 15 m, et l'ordre est refusé.
- **Portée :** 90 m pour le mangonneau, 150 m pour la caraque (champ de vision × 7,5 m), un peu plus depuis une hauteur ; au moins 15 m. Si la cible est plus loin, l'engin s'approche d'abord. Si la cible sort ensuite de portée, il s'arrête.
- **Cadence :** un tir toutes les 7 s environ (caraque 8 s), avec un écart aléatoire de 20 % au plus.
- **Dégâts :** mangonneau 30, caraque 35 à l'unité touchée, moins son armure ; au minimum 1. Les bâtiments perdent 40 points de solidité par coup (caraque 25). Un tir d'en haut ajoute 5 % par mètre de hauteur, jusqu'au double.
- **Zone :** quand le boulet touche une unité à terre, ou le sol, toutes les unités à moins de 8 m subissent un dixième des dégâts, moins leur propre armure. Cela vaut aussi pour vos unités et celles de vos alliés. S'il touche un bâtiment, ce dixième va aux unités qui le construisent ou le réparent. Un boulet qui tombe sur un champ endommage le champ.
- **Précision :** aucun tirage au sort ne décide si le coup porte. La dispersion augmente avec la distance, jusqu'à 8 m environ de part et d'autre à portée maximale, et descend jusqu'à 2 m avec l'[expérience](../mechanics/experience.md). Celle de la caraque est toujours d'au moins 5 m, même de près. Le tir d'un mangonneau sur un bateau n'est pas dispersé, pas plus qu'aucun tir sur un bâtiment. En chemin, le projectile traverse vos propres unités et celles de vos alliés.
- **Munitions :** le mangonneau dépense 20 par tir sur une barre de 75 (3 tirs). La barre remonte toute seule, de 2 points toutes les 2 s environ, et de 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md), d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)). Les tirs de la caraque ne coûtent rien.
- **Ne pas tirer :** un nouveau mangonneau commence avec « Ne pas tirer » : il ne tire que sur votre ordre, jusqu'à ce que vous cliquiez sur [Tirer à volonté](fire-at-will.md). Cet ordre-ci désactive [Ne pas tirer](hold-fire.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Caraque](../units/mangonel-boat.md), [Mangonneau](../units/mangonel.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

