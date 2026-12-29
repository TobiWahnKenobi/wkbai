---
title: Combat
order: 70
translation-of: c8309472a8cb
---

# Combat <!-- #combat -->

## Classes d'unités <!-- #unit-classes -->

Toute unité combattante appartient à une classe, et chaque classe en domine une autre, en cercle :

| Classe | Exemples | Rôle habituel |
|---|---|---|
| **Infanterie lourde** (HI) | [Homme d'armes](../units/pikeman.md), [piquier impérial](../units/man-at-arms.md) | tient une ligne ; arrête la cavalerie de front |
| **Infanterie légère** (LI) | [Archer](../units/archer.md), [mousquetaire](../units/gunner.md), [lanceur de javelot](../units/javelineer.md) | use l'ennemi à distance |
| **Cavalerie lourde** (HC) | [Chevalier](../units/knight.md), [cavalier de bataille](../units/heavy-horseman.md) | écrase les troupes de tir ; frappe les flancs et les arrières |
| **Cavalerie légère** (LC) | [Écuyer](../units/mounted-spearman.md), [éclaireur](../units/scout.md) | reconnaissance, raids, poursuite |
| **Engins de siège** (SW) | [Mangonneau](../units/mangonel.md), [trébuchet](../units/trebuchet.md) | bâtiments, troupes serrées |

Chaque type d'unité a aussi une note d'efficacité contre chaque classe ; c'est elle que montre le curseur d'attaque.

Le curseur d'attaque vous dit comment s'annonce un duel : **vert** quand votre unité est nettement plus adaptée à cette cible que l'inverse, **rouge** dans le cas contraire, neutre sinon.

## Dégâts au corps à corps <!-- #hand-to-hand-damage -->

Chaque coup inflige :

> (attaque × recherche d'armes + attaque × bonus de hauteur + attaque × expérience) × bonus d'attaque de la formation
> − armure du côté touché × recherche d'armure × bonus d'armure de la formation

et jamais moins de 0.

- **L'armure par côté.** Chaque unité a une valeur d'armure à l'avant, à gauche, à droite et à l'arrière. Un coup compte celle du côté que la victime tourne vers l'attaquant. La plupart des unités sont surtout protégées à l'avant : un coup de flanc ou dans le dos passe donc souvent en entier.
- **La hauteur.** Frapper de haut en bas ajoute jusqu'à la moitié de l'attaque ; à niveau égal ou d'en bas, rien.
- **L'expérience** ajoute sa propre part de l'attaque (jusqu'à +75 % ou +100 %, voir [expérience](experience.md)).
- **La recherche** multiplie l'attaque et l'armure (×1,15, ×1,3, ×1,45 ; [formation et recherche](upgrades-and-research.md#armour-and-weapons)).
- **Les formations** multiplient encore les deux ([formations](formations.md#bonuses)).
- **Trois à la fois.** Trois unités au plus combattent un même ennemi au corps à corps ; les autres cherchent une autre victime à proximité.
- **La charge.** La cavalerie galope vers sa cible, mais une charge n'inflige pas de dégâts supplémentaires par elle-même. En [Coin](formations.md), le premier coup fait trois fois plus de dégâts. La cavalerie lourde qui heurte de front une infanterie lourde en formation, hors d'un Coin, rompt après un seul coup et repart.
- **Le premier coup du Coin** fait trois fois plus de dégâts ([formations](formations.md)). Tous les cavaliers participent à une charge, en Coin comme en Ligne, en Colonne ou en Cercle, et pas seulement ceux de devant ([combattre en formation](formations.md#fighting)).
- **La cavalerie contre les piques.** La cavalerie lourde qui frappe de front une infanterie lourde en formation rompt après son coup et s'éloigne, sauf si elle attaque en Coin.

## Projectiles <!-- #missiles -->

- **La portée** est le champ de vision de l'unité en mètres (champ de vision × 5) : un archer voit et tire à 70 m. Un terrain plus élevé allonge les deux ([brouillard de guerre et champ de vision](fog-of-war.md#how-far-a-unit-sees)).
- **La cadence :** environ un tir toutes les 3 s pour un archer, 4 s pour un mousquetaire, 7 s pour un mangonneau, 12 s pour un trébuchet ; chaque fois un peu plus vite ou plus lentement, au hasard.
- **La visée, pas les dés.** Aucun tirage ne décide si un coup porte : un projectile touche ce que rencontre sa trajectoire. Chaque tir se disperse autour de sa cible, d'autant plus qu'elle est loin et d'autant moins que le tireur est expérimenté. Un archer inexpérimenté à portée maximale manque de 3 m au plus, un mousquetaire de 5 m au plus. Les tirs contre les bâtiments vont droit dessus.
- **Par-dessus les obstacles.** Les archers et les lanceurs de javelot tirent en cloche par-dessus les murs et les collines quand ils ne voient pas directement leur cible, mais avec bien moins de précision (trois fois la dispersion). **Les mousquetaires ont besoin d'une ligne de vue dégagée** et ne tirent pas sans elle.
- **Les dégâts :** ceux du projectile × la recherche, moins l'armure du côté touché, mais toujours au moins 1. Tirer d'en haut ajoute 5 % par mètre de hauteur, jusqu'au double. L'infanterie lourde en Cercle subit 30 % de moins des projectiles.
- **La portée minimale.** Les mangonneaux ne peuvent pas tirer à moins de 15 m, les trébuchets et les bombardes à moins de 20 m, les lance-fusées à moins de 25 m.
- **Les munitions.** Les unités de tir en portent une quantité limitée (un archer 6 tirs, un mousquetaire 16) ; les engins de siège quelques-uns. Leur réserve se refait d'elle-même, lentement. Un [chariot de ravitaillement](../units/supply-wagon.md), une tour, un fort, la caserne ou l'armurerie la refont plus vite. Les flèches enflammées épuisent vite les munitions.

## Dégâts de zone et tirs amis <!-- #splash-and-friendly-fire -->

- **Les flèches, les carreaux et les javelots** traversent les arbres ainsi que vos unités et celles de vos alliés, mais **les bâtiments les arrêtent**, même alliés (voir la note wkbai plus bas).
- **Les pierres des mangonneaux, des trébuchets et des bombardes** blessent **tout le monde dans un rayon de 8 m** autour de leur point de chute, à hauteur d'un dixième de leurs dégâts : vos propres unités et vos alliés aussi.
- **Les fusées** ignorent l'armure et blessent tout dans un rayon de 30 m, bien davantage à moins de 10 m.
- Un tir révèle le tireur au propriétaire de la cible pendant quelques secondes, même dans le brouillard de guerre.

## Postures <!-- #stances -->

Elles se règlent sur le panneau de commandes de l'unité ([ordres](../commands/index.md)) :

- **[Ne pas tirer](../commands/hold-fire.md)** / **[Tirer à volonté](../commands/fire-at-will.md)** : les unités de tir attendent un ordre, ou tirent sur ce qui arrive à portée.
- **[Tenir la position](../commands/hold-ground.md)** : l'unité ne va pas vers ses cibles.
- **[Harceler](../commands/skirmish-mode.md)** : les archers et les mousquetaires reculent devant les ennemis qui approchent, en gardant environ la moitié de leur portée de tir (environ 35 m pour un archer), et tirent en reculant.
- Les unités de tir contraintes au corps à corps se défendent à la dague.

## Blessés et mourants <!-- #wounded-and-dying -->

- Une unité en formation qui tombe à **15 %** de ses points de vie quitte la formation et court vers le village ou la résidence les plus proches.
- Les paysans paniquent quand ils sont touchés ([les paysans](peasants-and-work.md#danger)).
- Il n'y a pas de moral : les soldats ne s'enfuient pas en déroute.

## Soins <!-- #healing -->

- **Les [chariots de ravitaillement](../units/supply-wagon.md)** soignent et réapprovisionnent les unités alliées proches.
- **Les [moines](../units/monk.md)** et certaines unités saintes soignent.
- Un mouton abattu laisse de la viande : une unité blessée peut en manger, 5 points de vie par bouchée.

![Des archers en ligne tirent d'une colline sur de la cavalerie](shot:mech-combat-archers-hill)

> **wkbai.** Dans cette version de wkbai, les flèches, les carreaux et les javelots peuvent encore toucher des unités alliées et entrer dans les fermes, et un chemin bloqué n'amène pas encore les soldats à attaquer le mur qui les gêne. L'alignement sur l'original est en cours. Les ennemis tués sont comptés par unité pour [l'histoire des unités](unit-history.md).
