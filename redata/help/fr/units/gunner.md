---
title: Mousquetaire
order: 10
translation-of: 45b44ca213fc
---

# Mousquetaire

<!-- gen:icon -->
![Mousquetaire](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 15 or |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 6 (avant 2, côtés 1, arrière 0) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Attaque à distance | 20 toutes les 4,2 s, portée 70 m |
| Dégâts aux bâtiments | 1 par projectile |
| Vitesse | 5,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le mousquetaire tire au mousquet : 20 points de dégâts environ toutes les 4 secondes, jusqu'à 70 m. Il coûte 100 nourriture et 15 or à la [caserne](../buildings/barracks-stone.md) et nécessite [Bombarde (recherche)](../upgrades/gunpowder.md), [Poudre à canon](../upgrades/celestial-gunpowder.md) ou une [université](../buildings/university.md). Il n'est plus proposé une fois que vous suivez une voie pure (statue de l'Archange ou Homme d'osier). Il a 50 points de vie et une armure de 2 à l'avant.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (recherche)](../upgrades/gunpowder.md) ou [Poudre à canon](../upgrades/celestial-gunpowder.md) ou construire : [Université](../buildings/university.md)
- Pas sur les voies pures : le bouton disparaît dès que vous construisez l'un de ces bâtiments : [Statue de l'Archange](../buildings/michael-statue.md) ou [L'Homme d'osier](../buildings/wickerman.md).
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
- [Feu (balle)](../commands/fire-bullet.md)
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

## Capacités <!-- #abilities -->

- **[Feu (balle)](../commands/fire-bullet.md) :** 20 points de dégâts, un tir toutes les 3,4–5 s, portée 70 m. Il lui faut une ligne de tir dégagée : il ne tire pas par-dessus les murs ou les collines.
- **Les balles ignorent la protection contre les flèches.** Les engins de siège, le clergé et les monstres qui se rient des flèches subissent tous les dégâts des balles.
- **Munitions :** 16 tirs. Les munitions reviennent d'elles-mêmes d'environ 1 point par seconde, et plus vite à moins de 25 m d'un [chariot de ravitaillement](supply-wagon.md) (50 m après [Logistique](../upgrades/logistics.md)).
- **[Harceler](../commands/skirmish-mode.md) :** il recule pour rester à 40 m des ennemis qui approchent.
- **[Prendre la charrette](../commands/take-cart.md).**
- La recherche [Baïonnette](../upgrades/upgrade-to-bayonet.md) fait de chaque mousquetaire un [mousquetaire à baïonnette](gunner-bayonet.md).

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Engins de siège et clergé.** 15 par balle à un mangonneau, à une bombarde ou à un évêque, là où une flèche ne fait rien.
- **Troupes légères** : 18 à un archer, 19 à un paysan ou à un lanceur de javelot.
- **Armures, mieux que les flèches** : 8 contre l'avant d'un chevalier ou d'un [homme d'armes](pikeman.md), contre 3 pour une flèche.

## Faible contre <!-- #weak-against -->

- **Archers** : le jeu juge les archers plus efficaces contre les mousquetaires que l'inverse, et les archers peuvent tirer par-dessus un abri alors qu'il faut au mousquetaire une vue dégagée.
- **Cavalerie lourde.** Un chevalier lui inflige 27 par coup : deux coups suffisent. La cavalerie lourde est jugée efficace contre toutes les troupes de tir.
- **Les armures les plus lourdes** : 2 à un [guerrier du soleil](pagan-pikeman.md), 1 à un [béhémoth](behemoth.md) ou à [Abaddon](abaddon.md).

## Conseils <!-- #tips -->

- Les mousquetaires sont fragiles (50 points de vie) : gardez-les derrière une ligne.
- Employez-les contre ce que les flèches ne peuvent pas blesser : engins, clergé et monstres protégés contre les flèches.
- Donnez-leur un terrain dégagé ; derrière une haie ou une crête, ils ne tirent pas.
