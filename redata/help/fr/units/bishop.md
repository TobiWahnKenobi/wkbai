---
title: Évêque
order: 10
translation-of: 6d7cf7e31c67
---

# Évêque

<!-- gen:icon -->
![Évêque](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 50 or |
| Consommation de nourriture | 5 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'évêque est le plus haut membre du clergé impérial et vient de la [cathédrale](../buildings/cathedral-stone.md). Il appelle les actes de Dieu : visions, cécité, peste, hiver, foudre, colère du Ciel, tremblement de terre et l'étoile tombante Absinthe. Il a 100 points de vie, une armure de 5 à l'avant, un coup à 20 et une protection contre les flèches.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cathédrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Cathédrale](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Visions](../commands/inflict-vision.md)
- [Frapper de cécité](../commands/inflict-blindness.md)
- [Répandre la peste](../commands/inflict-plague.md)
- [Déchaîner le Fimbulvetr](../commands/inflict-fimblewinter.md)
- [Lancer la foudre](../commands/inflict-lightning.md)
- [Déchaîner la colère du Ciel](../commands/inflict-firestorm.md)
- [Déclencher un tremblement de terre](../commands/inflict-earthquake.md)
- [Faire tomber l'Absinthe](../commands/inflict-wormwood.md)
- [Halte](../commands/halt.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Prier](../commands/pray-at-church.md)
- [Prier pour la vertu](../commands/pray-for-righteousness.md)
- [Mettre en garnison](../commands/garrison.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Monter à bord](../commands/board-vessel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

**D'où vient ce pouvoir.** Les actes de Dieu n'utilisent pas la charge de l'évêque, mais celle de vos cathédrales (celles de vos alliés comptent aussi) ; chaque acte puise dans toutes. Une cathédrale contient d'abord 100 points, 400 après [Croisade](../upgrades/crusade.md), 1000 après [Chasse aux sorcières](../upgrades/malleus-maleficarum.md) et 1200 une fois achevée une [statue de l'Archange](../buildings/michael-statue.md). Après Croisade, chaque cathédrale se remplit d'elle-même d'environ 0,7 par seconde. **[Prier pour la vertu](../commands/pray-for-righteousness.md)** dans une cathédrale ajoute environ 0,5 par seconde et par évêque, même avant Croisade. Les actes de Dieu portent à 100 m (la cécité à 200 m).

- **[Visions](../commands/inflict-vision.md) :** 100. Vous montre toutes les unités militaires du propriétaire de la cible.
- **[Frapper de cécité](../commands/inflict-blindness.md) :** 400, après Croisade. Les unités et bâtiments à moins de 5 m de la cible ne voient plus rien pendant 45 s.
- **[Répandre la peste](../commands/inflict-plague.md) :** 300, après Croisade. La cible et jusqu'à 13 unités à moins de 20 m perdent 5–15 points de vie toutes les 3 s pendant 30 s. La peste peut aussi frapper vos propres unités.
- **[Déchaîner le Fimbulvetr](../commands/inflict-fimblewinter.md) :** 300, après Chasse aux sorcières. Toutes les unités à moins de 30 m, quel que soit leur camp, sont figées sur place pendant 60 s.
- **[Lancer la foudre](../commands/inflict-lightning.md) :** 700, nécessite la statue. L'unité frappée perd 400 points de vie ; celles à moins de 12 m en perdent jusqu'à 480, d'autant plus qu'elles sont proches. Un bâtiment frappé prend feu.
- **[Déchaîner la colère du Ciel](../commands/inflict-firestorm.md) :** 1000, après Chasse aux sorcières. Pendant 16 s, chaque unité à moins de 30 m perd 8 points de vie toutes les 2 s (64 en tout), et les bâtiments à moins de 20 m peuvent prendre feu.
- **[Déclencher un tremblement de terre](../commands/inflict-earthquake.md) :** 900, après Chasse aux sorcières. Chaque unité à moins de 50 m perd 30–120 points de vie et chaque bâtiment 200–420 points de solidité.
- **[Faire tomber l'Absinthe](../commands/inflict-wormwood.md) :** 1000, nécessite la statue. Une étoile s'abat près de la cible : les bâtiments à moins de 20 m sont écrasés, les unités à moins de 10 m perdent environ 250 points de vie, et chaque unité à moins de 30 m perd une part aléatoire de ses points de vie, parfois tous.
- **[Prier](../commands/pray-at-church.md) :** dans une église ; les paysans qui viennent s'y recueillir rapportent davantage (piété 3).
- **Sorts déjoués :** les malédictions, enlacements et possessions de l'ennemi qui visent des unités à moins de 50 m de lui échouent.

> **wkbai.** La foudre ne fait qu'égratigner un bâtiment (6 % de sa solidité), mais y met toujours le feu ; dans le jeu original, elle lui ôtait 350 points d'un coup.

## Fort contre <!-- #strong-against -->

- **Armées massées et villes.** Le tremblement de terre, l'Absinthe, la peste et la colère du Ciel touchent tout dans un vaste cercle, à travers les armures.
- **Archers** : grâce à sa protection contre les flèches et à son armure avant de 5, une flèche ne lui fait rien de face. Le jeu le juge efficace contre les archers et les engins de siège.

## Faible contre <!-- #weak-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Cavalerie et mousquetaires.** Un chevalier lui inflige 24 par coup, une balle 15 ; il a 100 points de vie.
- **Le temps.** Les grands actes demandent des recherches, une statue et beaucoup de prières.
- **Mêlées confuses** : la peste, le Fimbulvetr, la foudre, le tremblement de terre et l'Absinthe blessent aussi vos propres unités dans la zone.

## Conseils <!-- #tips -->

- Gardez un évêque ou deux en prière dans une cathédrale toute la partie : c'est ce qui remplit la réserve.
- Frappez avant que les armées ne se rencontrent, tant que l'ennemi est seul dans la zone.
- Gardez les évêques loin derrière la ligne : 100 points de vie ne durent pas longtemps.
