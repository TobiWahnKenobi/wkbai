---
title: Formations
order: 90
translation-of: 9abf0f4bde53
---

# Formations <!-- #formations -->

Huit soldats d'un même type ou plus peuvent se mettre en bloc. Une formation se déplace ensemble, combat ensemble et partage les coups reçus. Comment en donner l'ordre est expliqué dans [l'ordre de formation](../commands/formation.md) ; cette page traite des règles.

## Se mettre en formation <!-- #forming-up -->

- **Au moins 8** unités. Fantassins et cavaliers, archers et piquiers peuvent se mêler dans une formation ([formations mixtes](#mixed-formations)).
- **Quatre formes :** Ligne, Colonne, Cercle et Coin. Le Coin est réservé aux unités lourdes.
- **Rejoindre :** d'autres unités du même type peuvent [rejoindre](../commands/join-formation.md) une formation ; elle se reforme avec elles.
- **Dissolution :** une formation qui tombe sous **8** membres se disperse en unités isolées.

| Forme | Disposition |
|---|---|
| **Ligne** | au moins deux rangs, jusqu'à 12 par rang |
| **Colonne** | environ dix rangs de profondeur, étroite |
| **Coin** | un à la pointe, puis 2, 3, 4 ... |
| **Cercle** | des anneaux tournés vers l'extérieur ; l'anneau extérieur a un rayon de 12 m ou plus |

## Bonus <!-- #bonuses -->

Une formation multiplie l'attaque et l'armure de ses membres et modifie leur vitesse de marche :

| Forme | Attaque | Armure | Vitesse (à pied / à cheval) | Partage un coup avec | Total des dégâts subis |
|---|---|---|---|---|---|
| Ligne | ×1,2 | ×1,2 | −10 % / −10 % | les 5 plus proches | 60 % |
| Colonne | ×0,7 | ×0,5 | +40 % / ±0 | les 2 plus proches | 20 % |
| Coin | ×1,5 | ×0,5 | ±0 / +10 % | les 4 plus proches | 40 % |
| Cercle | ×1,0 | ×1,5 | ±0 / ±0 | les 8 plus proches | 80 % |

- **Une armure au-dessus de 1 protège mieux :** l'armure est retranchée de l'attaque, et une armure ×1,5 retire donc moitié plus à chaque coup.
- **Dégâts partagés.** Un coup de plus de 4 points de vie porté à un membre en formation n'est pas encaissé par lui seul : la part indiquée est répartie à égalité entre les membres les plus proches, celui qui est touché compris. Une Ligne touchée pour 10 perd 6 points de vie en tout, 1,2 chacun sur 5 hommes. Une formation qui n'est pas encore en place (elle marche encore vers sa disposition) ne partage pas.
- **Le premier coup du Coin** fait trois fois plus de dégâts, une fois par ordre donné en Coin.
- **L'infanterie lourde en Cercle** subit 30 % de moins des projectiles, et un Cercle répond aux attaques de tous les côtés.
- **L'expérience** est la moyenne de la formation pour tous ceux qui sont en dessous ([expérience](experience.md)).

## Combattre <!-- #fighting -->

- **Avec l'ordre d'attaquer,** une formation marche en bloc vers sa cible et attaque dès qu'elle arrive : chaque membre choisit une victime dans un rayon de 40 m (8 m pour un Cercle) et s'en prend à elle, en allant vers elle si elle n'est pas encore à portée. Tout membre qui n'a pas encore de victime à lui en reçoit une : la formation entière combat donc, en Ligne, en Colonne ou en Cercle comme en Coin, et pas seulement les premiers arrivés au contact. Toutes les 2,5 secondes, les isolés à plus de 30 m sont rappelés, et le combat fini, le bloc se reforme là où il est.
- **Sans ordre,** une formation de corps à corps ne charge pas ce qui approche. Elle réagit aux coups :
  - un coup sur l'**avant** d'un membre (ou n'importe où sur un Cercle) fait riposter toute la formation ;
  - un coup sur le **flanc ou l'arrière** d'un membre lui fait quitter la formation et combattre seul ; au bout de 5 secondes, le reste de la formation se joint au combat. Le membre revient quand il n'a plus rien à faire.
- **Les formations de tir** tirent de leur place et ne sortent jamais du bloc pour tirer. À l'arrêt, elles tirent sur tout ce qui est à portée et ignorent Ne pas tirer. Attaquées au corps à corps, elles se défendent.
- **La charge d'un Coin** fonctionne de même : les cavaliers de la pointe frappent les premiers, et les autres les rejoignent en quelques secondes, même quand le Coin a reçu l'ordre de traverser l'ennemi.
- **Entrer dans les rangs ennemis :** un cavalier qui se retrouve au milieu de soldats ennemis, par exemple quand un Coin traverse une ligne de lanceurs de javelot ou d'autres tirailleurs, les combat au lieu de rester planté parmi eux.
- **Après un changement de formation,** la formation est considérée comme inoccupée dès qu'elle est en place : ses archers et autres troupes de tir recommencent donc à tirer sur les ennemis qu'ils voient.
- **Les troupes légères en formation ne harcèlent pas.**
- **Les membres gravement blessés** (15 % de leurs points de vie ou moins) quittent la formation et rentrent en courant.
- Il n'y a pas de moral : une formation ne fuit pas en déroute.

## Se déplacer <!-- #moving -->

- Une formation reste groupée, à peu près à l'allure de son membre le plus lent, modifiée par la forme (tableau ci-dessus).
- Sur un terrain accidenté, des membres peuvent perdre leur place un moment, puis rattraper les autres.

## Formations mixtes <!-- #mixed-formations -->

Dans l'original, une formation mixte prenait l'espacement de la première unité venue et plaçait chaque membre là où il se trouvait : des archers se retrouvaient au premier rang, et des chevaliers bousculaient les lanciers.

Avec **Formations mixtes améliorées** de wkbai (activé par défaut, [l'option](../options/controls/mouse.md#improved-mixed-formations)) :

- les places sont espacées pour le membre le plus large, mais jamais à plus de 25 m du centre, si bien que les extrémités restent dans le combat ;
- en Ligne, en Colonne ou en Coin, les cavaliers prennent les files extérieures, les troupes de corps à corps les premiers rangs, les archers et les mousquetaires l'arrière ;
- chaque sorte de membre est jugée à part pour savoir si la formation est à portée d'une cible, et quand la formation est envoyée au combat, ses archers et ses mousquetaires tirent au lieu de dégainer.

Dans tous les cas, la formation marche à l'allure de son membre le plus lent.

![Une Ligne de piquiers tient face à la cavalerie, un Cercle derrière elle](shot:mech-formations-line-orb)

> **wkbai.** Dans cette version de wkbai, une formation à l'arrêt sans ordre se tourne vers une attaque de flanc ou par l'arrière, quand les attaquants sont à plus de 50° de son axe : c'est une règle propre à wkbai. L'original ne fait jamais pivoter une formation ; ses membres ne font que la quitter. Cette version ne partage pas non plus encore les dégâts entre les membres : chacun encaisse en entier les coups qu'il reçoit. Les deux points sont en cours d'alignement sur l'original. Les versions précédentes de wkbai ne laissaient combattre que les trois premiers membres d'une formation, pendant que les autres regardaient ; désormais tous les membres combattent, comme dans l'original.
