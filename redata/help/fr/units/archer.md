---
title: Archer
order: 10
translation-of: ece76fd146b8
---

# Archer

<!-- gen:icon -->
![Archer](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture, 20 bois |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 6 (avant 2, côtés 1, arrière 0) |
| Attaque au corps à corps | 15 toutes les 1,5 s |
| Attaque à distance | 15 toutes les 3,2 s, portée 70 m |
| Vitesse | 5,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'archer est le soldat de tir de base : 60 nourriture et 20 bois à la [caserne](../buildings/barracks-stone.md), sans aucune recherche. Il décoche des flèches à 15 toutes les 3,2 secondes jusqu'à 70 m, mais n'a que 50 points de vie et une armure de 2 à l'avant, 0 à l'arrière.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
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
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Tirer une flèche](../commands/fire-arrow.md)
- [Manger des charognes](../commands/eat-carrion.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Tirer une flèche](../commands/fire-arrow.md) :** 15 points de dégâts, environ une flèche toutes les 3,2 s, portée 70 m. Quand il ne voit pas directement sa cible, il tire en cloche par-dessus les murs et les collines, avec moins de précision.
- **Munitions :** 6 flèches. Les munitions reviennent d'elles-mêmes d'environ 1 point par seconde, et plus vite à moins de 25 m d'un [chariot de ravitaillement](supply-wagon.md) (50 m après [Logistique](../upgrades/logistics.md)). Sans aide, une flèche met environ 14 s à revenir.
- **Flèches enflammées.** Après la recherche [Flèches enflammées](../upgrades/flaming-arrow.md) (à la [maison des guildes](../buildings/guildhall-stone.md)), les archers tirent d'eux-mêmes des flèches enflammées sur les bâtiments, les navires et les charrettes explosives. Une flèche enflammée compte pour deux flèches de munitions. Le bâtiment touché peut prendre feu, selon sa résistance au feu, et l'incendie gagne les bâtiments à moins de 25 m.
- **[Harceler](../commands/skirmish-mode.md) :** il recule pour rester à 30 m des ennemis qui approchent, tout en tirant.
- **[Prendre la charrette](../commands/take-cart.md)** et **[Manger des charognes](../commands/eat-carrion.md)** (un archer blessé peut manger du mouton).

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Troupes sans armure.** Une flèche inflige 14 à un paysan ou à un lanceur de javelot, 13 à un archer ou à un mousquetaire, 13 à une chasseresse à cheval.
- **Mousquetaires** : le jeu juge les archers plus efficaces contre les mousquetaires que l'inverse, et les archers peuvent tirer par-dessus un abri, ce que les mousquetaires ne peuvent pas faire.
- **Cavalerie de côté ou de dos** : 10 dans le flanc d'un chevalier, 14 dans son dos, contre 3 de face.

## Faible contre <!-- #weak-against -->

- **Armures de face.** De face, un chevalier subit 3, un [homme d'armes](pikeman.md) 3, un [piquier impérial](man-at-arms.md) 1.
- **Tout ce qui est protégé contre les flèches.** Les engins de siège, le clergé, les chariots de ravitaillement, les élémentaires, le béhémoth, Abaddon et l'Archange ne subissent que le quart des dégâts d'une flèche : contre l'avant d'un mangonneau, il n'en reste rien.
- **Cavalerie lourde.** Un chevalier tue un archer en deux coups (27 chacun) ; toute la cavalerie lourde est jugée efficace contre les archers.

## Conseils <!-- #tips -->

- Placez les archers derrière des lanciers ou des piquiers et faites-les tirer par-dessus la ligne.
- Visez les flancs et les arrières ; de face, les troupes en armure sentent à peine les flèches.
- Gardez un chariot de ravitaillement près d'eux dans les longs combats : 6 flèches partent vite.
- Contre les engins de siège, employez des mousquetaires ou des engins, pas des archers.
