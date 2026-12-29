---
title: Feu (trébuchet)
order: 10
translation-of: 0cc9e143478d
---

# Feu (trébuchet)

## Rôle <!-- #role -->

Le tir du [trébuchet](../units/trebuchet.md) : la pierre qui porte le plus loin et frappe le plus fort de tout le jeu, faite pour abattre les murs et les bâtiments. Faites un clic droit sur une cible à portée. Le trébuchet doit être en batterie : replié pour le transport, il ne peut pas tirer, et en batterie, il ne peut pas bouger.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi. Le curseur indique « trop près » à moins de 20 m et montre une flèche barrée au-delà de la portée ; dans les deux cas, il ne se passe rien.
- **Portée :** de 20 m à 160 m (champ de vision × 13,3 m), un peu plus depuis une hauteur.
- **Cadence :** un tir toutes les 12 s environ, avec un écart aléatoire de 20 % au plus.
- **Dégâts :** 75 à l'unité touchée, moins son armure ; au minimum 1. Les bâtiments perdent 65 points de solidité par coup. Un tir d'en haut ajoute 5 % par mètre de hauteur, jusqu'au double.
- **Zone :** une pierre qui touche une unité à terre, ou le sol, blesse toutes les unités à moins de 8 m d'un dixième des dégâts, moins leur armure : les vôtres et celles de vos alliés aussi. Si elle touche un bâtiment, elle blesse de la même façon les unités qui le construisent ou le réparent. Une pierre qui tombe sur un champ endommage le champ.
- **Précision :** aucun tirage au sort ne décide si le coup porte. La dispersion augmente avec la distance, jusqu'à 8 m environ de part et d'autre à portée maximale, et descend jusqu'à 2 m avec l'[expérience](../mechanics/experience.md). Un tir sur un bateau ou un bâtiment n'est pas dispersé. En chemin, le projectile traverse vos propres unités et celles de vos alliés.
- **Munitions :** 35 par tir sur une barre de 150 (4 tirs). La barre remonte toute seule, de 2 points toutes les 2 s environ, et de 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md), d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)).
- **Avec le [feu grégeois](../upgrades/greek-fire.md) :** chaque tir est un projectile de feu grégeois et coûte 75. Il inflige ses dégâts normaux à ce qu'il touche (sans l'explosion sur 8 m). Il met le feu à tous les bâtiments à moins de 10 m et éclate en 7 morceaux enflammés qui retombent de 10 à 20 m autour. Chaque morceau met le feu à ce qu'il touche et lui prend de 10 à 40 points de vie et 15 points de solidité. Un morceau qui tombe sur le sol y brûle pendant 10 s et enflamme le champ qui se trouve dessous.
- **Avec les [projectiles explosifs](../upgrades/grapeshot.md) (et sans feu grégeois) :** chaque tir est un obus à mitraille et coûte 75. En plus du coup lui-même, toutes les unités et tous les bâtiments à moins de 30 m, les vôtres compris, perdent de 10 à 40 points de vie et 15 points de solidité, sans déduction pour l'armure. Il se disperse deux fois plus qu'une pierre.
- **Ne pas tirer :** un nouveau trébuchet commence avec « Ne pas tirer » : il ne tire que sur votre ordre, jusqu'à ce que vous cliquiez sur [Tirer à volonté](fire-at-will.md). Cet ordre-ci désactive [Ne pas tirer](hold-fire.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Trébuchet](../units/trebuchet.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

