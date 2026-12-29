---
title: Baron Artos
order: 10
translation-of: e590af529500
---

# Baron Artos

<!-- gen:facts -->
```facts
blueprint: Artos
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 75 nourriture, 10 or |
| Consommation de nourriture | 2 |
| Points de vie | 350 |
| Armure | 17 (avant 22, côtés 13, arrière 7) |
| Attaque au corps à corps | 45 toutes les 1 s |
| Vitesse | 8 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le baron Artos est un héros de la campagne : 350 points de vie, une armure de 22 à l'avant, de 13 sur les côtés et de 7 à l'arrière, et un coup à 45 par seconde. On ne le forme pas : ce sont les missions qui le font entrer en jeu.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- Ne se forme pas dans une partie normale : l'unité vient avec le niveau ou la campagne.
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
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Il se soigne lui-même.** Quand il est inactif et blessé, sans ennemi à moins de 30 m, il dépense chaque seconde 10 points de sa barre de charge (60 au maximum) pour se soigner, puis va soigner les autres unités blessées à moins de 30 m. La barre se remplit d'elle-même d'environ 1 point par seconde. Chaque soin rend 15 points de vie, 25 après [Chirurgie](../upgrades/surgery.md).
- **Il soigne l'unité qu'il garde.** S'il a reçu l'ordre de [garder](../commands/guard.md) une unité, il la soigne un peu toutes les 3 s.
- **Sorts déjoués :** les malédictions, enlacements et possessions de l'ennemi qui visent des unités à moins de 50 m de lui échouent.
- **Alerte.** Quand il est attaqué, un cercle jaune clignote sur la minicarte.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Cavalerie.** Un coup par seconde à 45 : 33 contre l'avant d'un chevalier, 40 contre son flanc. Son armure avant de 22 réduit le coup d'un chevalier à 7.
- **Archers et troupes légères.** Son armure arrête l'essentiel de leurs dégâts : une flèche lui inflige 1.

## Faible contre <!-- #weak-against -->

- **Infanterie lourde en nombre.** Un [homme d'armes](pikeman.md) lui inflige encore 13 par coup et un [piquier impérial](man-at-arms.md) 16, et à trois ils finissent par l'user. Le jeu juge l'infanterie lourde efficace contre lui.
- **Encerclement.** Son armure arrière n'est que de 7.

## Conseils <!-- #tips -->

- On ne peut pas le former de nouveau : tenez-le à l'écart du plus fort des combats.
- Retirez-le du combat pour qu'il se soigne : il ne le fait que sans ennemi à moins de 30 m.
