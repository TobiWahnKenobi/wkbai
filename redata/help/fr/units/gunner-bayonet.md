---
title: Mousquetaire à baïonnette
order: 10
translation-of: a1362943de18
---

# Mousquetaire à baïonnette

<!-- gen:icon -->
![Mousquetaire à baïonnette](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 15 or |
| Consommation de nourriture | 1 |
| Points de vie | 80 |
| Armure | 6 (avant 10, côtés 5, arrière 2) |
| Attaque au corps à corps | 35 toutes les 3 s |
| Dégâts aux bâtiments | 1 par projectile |
| Vitesse | 4,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Après la recherche [Baïonnette](../upgrades/upgrade-to-bayonet.md) (au [scriptorium](../buildings/scriptorium.md) ou à l'[université](../buildings/university.md), 180 s), chaque [mousquetaire](gunner.md) devient un mousquetaire à baïonnette. Il tire comme un mousquetaire, mais a 80 points de vie au lieu de 50 et une armure de 5 à l'avant. Baïonnette au canon, il devient de l'infanterie lourde : il ne peut plus tirer, mais combat au corps à corps avec un coup à 35 toutes les 3 secondes et une armure de 10 à l'avant.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
- **Provient de :** [Mousquetaire](gunner.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Mettre en garnison](../commands/garrison.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [Retirer la baïonnette](../commands/convert-to-gunner.md)
- [S'entraîner](../commands/train.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Feu (balle)](../commands/fire-bullet.md)
- [Mettre la baïonnette](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Mousquet (sans baïonnette) :** [Feu (balle)](../commands/fire-bullet.md), 20 points de dégâts environ toutes les 4 s, portée 70 m, 16 tirs, ligne de tir dégagée nécessaire. Les balles ignorent la protection contre les flèches.
- **[Mettre la baïonnette](../commands/convert-to-bayonet.md) :** il fixe la baïonnette. Il combat dès lors comme infanterie lourde et ne peut plus tirer.
- **[Retirer la baïonnette](../commands/convert-to-gunner.md) :** il ôte la baïonnette pour tirer de nouveau.
- Chaque changement dure autant que l'animation de rechargement du soldat.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Cavalerie lourde, baïonnette au canon.** 23 par coup contre l'avant d'un chevalier, qui ne lui rend que 19. Le jeu le juge efficace contre la cavalerie lourde, et celle qui l'attaque de face quand il est en formation décroche.
- **Engins de siège et clergé, au mousquet**, comme le simple mousquetaire : 15 par balle là où les flèches ne font rien.

## Faible contre <!-- #weak-against -->

- **Projectiles, baïonnette au canon.** Il ne peut plus riposter ; le jeu juge les archers et les archers à cheval efficaces contre lui.
- **Cavalerie légère** : les lanceurs de javelot et les archers à cheval gardent leurs distances.
- **Véritable infanterie lourde dans une longue mêlée** : un [homme d'armes](pikeman.md) lui inflige 25 par coup.

## Conseils <!-- #tips -->

- Tirez pendant que l'ennemi approche, et mettez la baïonnette quand la cavalerie arrive au lieu de laisser piétiner vos mousquetaires.
- Retirez la baïonnette une fois la cavalerie partie : les balles d'un mousquetaire valent mieux que sa lame.
