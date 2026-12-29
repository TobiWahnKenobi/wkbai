---
title: Feu (bombarde)
order: 10
translation-of: f239a8f04051
---

# Feu (bombarde)

## Rôle <!-- #role -->

Le coup de canon de la [bombarde](../units/bombard.md) et de la [galéasse](../units/bombard-boat.md) : un boulet de fer contre les bâtiments et les troupes massées. Faites un clic droit sur une unité ou un bâtiment de l'ennemi.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi. Pour la bombarde, le curseur indique « trop près » à moins de 20 m et l'ordre est refusé.
- **Portée :** 150 m pour les deux (champ de vision × 12,5 m pour la bombarde, × 7,5 m pour la galéasse), un peu plus depuis une hauteur ; la bombarde a besoin d'au moins 20 m. Si la cible est plus loin, le canon s'approche d'abord à portée.
- **Cadence :** un coup toutes les 10 s environ, avec un écart aléatoire de 20 % au plus.
- **Dégâts :** bombarde 45, galéasse 50 à l'unité touchée, moins son armure ; au minimum 1. Les bâtiments perdent 50 points de solidité par coup (galéasse 35). Un tir d'en haut ajoute 5 % par mètre de hauteur, jusqu'au double.
- **Zone :** un boulet qui touche une unité à terre, ou le sol, blesse toutes les unités à moins de 8 m d'un dixième des dégâts, moins leur armure : les vôtres et celles de vos alliés aussi. S'il touche un bâtiment, il blesse de la même façon les unités qui le construisent ou le réparent.
- **Précision :** aucun tirage au sort ne décide si le coup porte. La dispersion augmente avec la distance, jusqu'à 8 m environ de part et d'autre à portée maximale, et descend jusqu'à 1 m avec l'[expérience](../mechanics/experience.md). Un tir sur un bâtiment n'est pas dispersé. En chemin, le projectile traverse vos propres unités et celles de vos alliés.
- **Munitions :** la bombarde dépense 45 par coup sur une barre de 150 (3 coups). La barre remonte toute seule, de 2 points toutes les 2 s environ, et de 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md), d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)). Les coups de la galéasse ne coûtent rien.
- **Ne pas tirer :** une nouvelle bombarde commence avec « Ne pas tirer » : elle ne tire que sur votre ordre, jusqu'à ce que vous cliquiez sur [Tirer à volonté](fire-at-will.md). Cet ordre-ci désactive [Ne pas tirer](hold-fire.md) ; un clic ultérieur sur « Ne pas tirer » met fin à l'attaque.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Bombarde](../units/bombard.md), [Galéasse](../units/bombard-boat.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

