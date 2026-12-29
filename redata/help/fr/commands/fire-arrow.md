---
title: Tirer une flèche
order: 10
translation-of: 7bd7a1209c4b
---

# Tirer une flèche

## Rôle <!-- #role -->

Le tir des archers. Sélectionnez des [archers](../units/archer.md), des chasseresses, des [archers impériaux](../units/celestial-archer.md) ou des [chasseresses à cheval](../units/pagan-mounted-bowoman.md) et faites un clic droit sur un ennemi. Ils tirent aussi d'eux-mêmes sur les ennemis qu'ils voient, sauf si vous leur avez ordonné de [ne pas tirer](hold-fire.md).

## Fonctionnement <!-- #how-it-works -->

- **Cible :** toute unité, tout bâtiment ou toute formation de l'ennemi. Le curseur est une flèche. Une fois la recherche [Flèches enflammées](../upgrades/flaming-arrow.md) terminée, il montre une flèche en feu au-dessus des bâtiments, des bateaux, des [charrettes explosives](../units/explosive-cart.md) et des [élémentaires de bois](../units/wood-elemental.md) de l'ennemi, et vos archers leur tirent des flèches enflammées (voir plus bas).
- **Portée :** le champ de vision de l'archer × 5 m : 70 m pour l'archer et les deux chasseresses, 75 m pour la chasseresse à cheval, 125 m pour l'archer impérial. Une position élevée augmente la portée (d'environ 0,6 m par mètre au-dessus du point le plus bas de la carte). Si la cible est plus loin, l'archer s'approche d'abord à portée. Avec [Tenir la position](hold-ground.md) ou en formation, il renonce.
- **Cadence :** une flèche par animation de tir. Il faut environ 3,2 s à l'archer, 4 s aux chasseresses et à la chasseresse à cheval et 6 s à l'archer impérial, avec chaque fois un écart aléatoire de 20 % au plus.
- **Dégâts :** archer 15, chasseresse de l'aube 20, chasseresse du soleil 24, archer impérial 20, chasseresse à cheval 18. L'armure de la cible du côté touché (avant, flancs ou arrière) en est retranchée ; il en passe toujours au moins 1. Un tir d'en haut ajoute 5 % par mètre de hauteur, jusqu'au double. Le bonus d'attaque d'une formation les multiplie.
- **Cibles à l'épreuve des flèches :** la plupart des engins de siège et des charrettes, les bateaux, les prêtres, les élémentaires, Abaddon et l'Archange ne subissent qu'un quart des dégâts d'une flèche. Un bâtiment n'en perd que 0,1 par flèche.
- **Précision :** aucun tirage au sort ne décide si le coup porte. Une flèche touche ce qu'elle rencontre sur sa trajectoire. La dispersion augmente avec la distance : jusqu'à 3 m environ de part et d'autre à portée maximale pour un archer novice, moins avec l'[expérience](../mechanics/experience.md). Si rien ne le sépare de la cible, le tir est tendu. Par-dessus un mur ou une crête, l'archer tire en cloche : la flèche monte haut, vole lentement et se disperse trois fois plus.
- **Qui est touché :** les flèches traversent vos unités et celles de vos alliés, ainsi que les arbres et les champs. Les autres unités, et tout bâtiment sur leur chemin, les arrêtent.
- **Munitions :** chaque flèche coûte 15 sur la barre de munitions : 100 pour l'archer (6 flèches), 150 pour les autres (10 flèches). Au-dessous de 15, l'archer cesse de tirer. La barre remonte toute seule, de 2 points toutes les 2 s environ, et de 10 toutes les 5 s à moins de 25 m d'un [chariot de ravitaillement](../units/supply-wagon.md), d'une caserne, d'une armurerie, d'un fort, d'une tour de guet, d'un donjon, d'un château ou d'un palais (50 m avec la [logistique](../upgrades/logistics.md)).
- **Flèches enflammées :** chacune coûte 30 munitions. Un bâtiment touché prend feu, sauf s'il est protégé contre le feu. Une unité touchée subit les dégâts de l'archer, davantage si elle brûle facilement, sans déduction pour l'armure.
- Cet ordre désactive aussi [Ne pas tirer](hold-fire.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Archer impérial](../units/celestial-archer.md), [Archer](../units/archer.md), [Chasseresse de l'aube](../units/pagan-archer.md), [Chasseresse du soleil](../units/pagan-archer-upgrade.md), [Chasseresse à cheval](../units/pagan-mounted-bowoman.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

