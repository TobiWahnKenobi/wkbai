---
title: Ver de mort
order: 10
translation-of: 17a0e17d8cab
---

# Ver de mort

<!-- gen:icon -->
![Ver de mort](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 nourriture, 50 or |
| Consommation de nourriture | 2 |
| Points de vie | 500 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 70 toutes les 5 s, portée 60 m |
| Dégâts aux bâtiments | 60 par projectile |
| Vitesse | 3,5 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le ver de mort est la machine de guerre païenne du [cercle de pierres](../buildings/henge.md) : 500 points de vie et trois attaques à distance, une pierre qui frappe à 70 (60 aux bâtiments), un nuage de poison et une flaque de bave. Il coûte 400 nourriture et 50 or. Il est lent (vitesse 3,5), a une armure de 5 à l'avant et presque rien à l'arrière, et ne tire pas tant que vous ne le lui ordonnez pas.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cercle de pierres](../buildings/henge.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Ver de mort](../upgrades/infernal-engine.md) ou construire : [Université](../buildings/university.md) ou construire : [L'Homme d'osier](../buildings/wickerman.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Cracher un calcul biliaire](../commands/spit-projectile.md)
- [Cracher de la bile empoisonnée](../commands/poison-bile.md)
- [Projeter de la bave](../commands/squirt-ichor.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Monter à bord](../commands/board-vessel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

Les trois attaques portent à 60 m et puisent dans une barre de charge de 60 points, vide au départ, qui se remplit d'elle-même d'environ 1 point par seconde.

- **[Cracher un calcul biliaire](../commands/spit-projectile.md) :** 2 points de charge par tir. 70 points de dégâts et 60 aux bâtiments, moins l'armure. Chaque unité à moins de 8 m de l'impact, les vôtres comprises, en subit un dixième.
- **[Cracher de la bile empoisonnée](../commands/poison-bile.md) :** 30 points de charge. Chaque unité à moins de 15 m du point de chute, quel que soit son camp, perd 10 points de vie toutes les 3 s, 8 fois (jusqu'à 80 en 24 s environ).
- **[Projeter de la bave](../commands/squirt-ichor.md) :** 50 points de charge. Une flaque de 15 m où tout le monde perd 2 points de vie par seconde et se traîne (vitesse 1) pendant environ 31 s.
- **Démoniaque :** la flamme sacrée lui inflige le double de dégâts et l'ordre [Exorciser les démons](../commands/exorcism.md) agit sur lui.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Tout, à distance.** 70 par pierre : 58 contre un chevalier, 55 contre un [piquier impérial](man-at-arms.md).
- **Paquets de troupes.** La bile et la bave touchent des formations entières, à travers les armures, et la bave les retient sur place pour vos autres armes.
- **Bâtiments** : 60 points de dégâts aux bâtiments par pierre.

## Faible contre <!-- #weak-against -->

- **Cavalerie et troupes rapides.** Toute la cavalerie est jugée très efficace contre lui ; un chevalier lui inflige 24 par coup de face et 28 de dos.
- **Archers et mousquetaires** : il n'est pas protégé contre les flèches, une flèche inflige donc 10 et une balle 15.
- **Vos propres troupes sur le passage** : la bile et la bave blessent vos unités autant que celles de l'ennemi.

## Conseils <!-- #tips -->

- Gardez-le derrière votre ligne et ordonnez-lui de tirer ; il attend vos ordres.
- Couvrez une formation de bave, puis bombardez-la de pierres pendant qu'elle se traîne.
- Tenez vos propres troupes à l'écart de la bile et de la bave.
