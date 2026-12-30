---
title: Lancer un rocher
order: 10
translation-of: c1683aa55b26
---

# Lancer un rocher

<!-- gen:icon -->
![Lancer un rocher](game:interface/icons/SIC_Missile_Attack.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

La [bête fomorienne](../units/rock-thrower.md) lance un rocher qui agit comme une pierre de trébuchet : il fracasse les bâtiments et blesse les unités proches du point de chute. Cliquez sur le bouton puis sur une cible, ou faites un clic droit sur elle.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi. Au-dessous de 15 m, le curseur indique « trop près » et l'ordre est refusé.
- **Portée :** de 15 m à environ 95 m (champ de vision × 7,9 m), un peu plus depuis une hauteur. Si la cible est plus loin, la bête s'en approche d'abord.
- **Cadence :** un rocher toutes les 3 s environ, avec un écart aléatoire allant jusqu'à 20 %.
- **Dégâts :** 35 à l'unité touchée, moins son armure ; au moins 1. Les bâtiments perdent 50 points de solidité par coup. Lancer de plus haut ajoute 5 % par mètre de dénivelé, jusqu'au double.
- **Zone :** un rocher qui touche une unité à terre, ou le sol, blesse toutes les unités à moins de 8 m pour un dixième des dégâts, moins leur armure : les vôtres et celles de vos alliés aussi. S'il touche un bâtiment, il blesse de même les unités qui le construisent ou le réparent.
- **Visée :** aucun tirage au sort ne décide si le coup touche. La dispersion augmente avec la distance, jusqu'à environ 8 m de part et d'autre à portée maximale, et se réduit jusqu'à 2 m avec l'[expérience](../mechanics/experience.md). Un tir sur un bâtiment n'est pas dispersé. En chemin, le projectile traverse vos propres unités et celles de vos alliés.
- **Munitions :** 30 par rocher sur une barre de 100 (3 rochers). Elle se remplit toute seule : 2 points toutes les 2 s environ, et 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md) ou d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)).
- **Ne pas tirer :** une bête fomorienne qui vient d'être créée a cette consigne : elle ne lance que si vous le lui ordonnez, jusqu'à ce que vous cliquiez sur [Tirer à volonté](fire-at-will.md). Donner cet ordre désactive [Ne pas tirer](hold-fire.md). Une fois qu'elle attaque une cible que vous lui avez désignée, « Ne pas tirer » ne l'arrête pas.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Bête fomorienne](../units/rock-thrower.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

