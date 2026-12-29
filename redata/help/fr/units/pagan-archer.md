---
title: Chasseresse de l'aube
order: 10
translation-of: a76e89f0e750
---

# Chasseresse de l'aube

<!-- gen:icon -->
![Chasseresse de l'aube](game:interface/icons/characters/pagan_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pagan Archer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 bois |
| Consommation de nourriture | 1 |
| Points de vie | 60 |
| Armure | 6 (avant 3, côtés 1, arrière 0) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Attaque à distance | 20 toutes les 4 s, portée 70 m |
| Vitesse | 5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La chasseresse de l'aube est l'archère païenne : une flèche à 20 toutes les 4 secondes, jusqu'à 70 m, et 60 points de vie, pour 100 nourriture et 50 bois à la [salle des guerriers](../buildings/hall-of-warriors.md). C'est une infanterie légère presque sans armure (3 à l'avant, 1 sur les côtés, aucune à l'arrière).

## Capacités <!-- #abilities -->

- **[Tirer une flèche](../commands/fire-arrow.md) :** 10 flèches avec une barre de charge pleine, qui remonte d'environ 1 par seconde. Sans vue dégagée, elle tire en cloche par-dessus l'obstacle, avec moins de précision.
- **[Harceler](../commands/skirmish-mode.md) :** elle recule devant l'infanterie lourde, la cavalerie lourde ou une bête de siège combattante de l'ennemi à moins de 35 m environ, tout en tirant (mais pas en formation, ni quand votre infanterie lourde se trouve juste devant elle). [Tenir la position](../commands/hold-ground.md) désactive ce comportement.

## Fort contre <!-- #strong-against -->

- **Les troupes légères** : 18 par tir contre un [archer](archer.md), 19 contre un paysan.
- **La cavalerie, de flanc ou de dos** : un [chevalier](knight.md) subit 15 de côté et 19 dans le dos (8 de face).
- **Les lanciers** : 12 par tir contre l'avant d'un [lancier](spearman.md).

## Faible contre <!-- #weak-against -->

- **La cavalerie lourde qui parvient jusqu'à elle** : l'infanterie légère compte parmi les meilleures cibles de la cavalerie lourde ; un [chevalier](knight.md) lui inflige 26 par coup et la tue en trois.
- **Les unités à l'épreuve des flèches** : les engins de siège, les prêtres, l'[Archange](michael.md) et les géants ne subissent qu'un quart des dégâts d'une flèche, que leur armure absorbe en général entièrement.
- **Les fortes armures, de face** : 2 par tir contre un [guerrier du soleil](pagan-pikeman.md), 1 contre la [légion des morts-vivants](undead-legion.md).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Salle des guerriers](../buildings/hall-of-warriors.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Salle des guerriers](../buildings/hall-of-warriors.md) ou construire : [L'Homme d'osier](../buildings/wickerman.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Tirer une flèche](../commands/fire-arrow.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Placez-la derrière une ligne de guerrières ou de piquiers et laissez l'ordre Harceler la faire reculer.
- Tirez depuis les hauteurs : chaque mètre au-dessus de la cible ajoute 5 % de dégâts.
- La construction de l'[Homme d'osier](../buildings/wickerman.md) transforme toutes vos chasseresses de l'aube en [chasseresses du soleil](pagan-archer-upgrade.md), plus fortes.
