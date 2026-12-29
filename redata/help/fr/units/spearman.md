---
title: Lancier
order: 10
translation-of: d8aee7b1220e
---

# Lancier

<!-- gen:icon -->
![Lancier](game:interface/icons/characters/unaligned_spearman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spearman
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture |
| Consommation de nourriture | 1 |
| Points de vie | 120 |
| Armure | 13 (avant 8, côtés 4, arrière 1) |
| Attaque au corps à corps | 30 toutes les 2,5 s |
| Vitesse | 3,6 |
| Champ de vision | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le lancier est le moins cher des soldats réguliers : 60 nourriture à la [caserne](../buildings/barracks-stone.md), sans aucune recherche. Il a 120 points de vie, un coup à 30 toutes les 2,5 secondes et une armure de 8 à l'avant, 4 sur les côtés et 1 à l'arrière. Il fait partie de l'infanterie lourde : son rôle est de tenir une ligne et d'arrêter les cavaliers.

## Fort contre <!-- #strong-against -->

- **La cavalerie lourde, de face.** Un [chevalier](knight.md) inflige 21 à l'avant d'un lancier (29 − 8) ; le lancier lui rend 18 (30 − 12). Un [cavalier de bataille](heavy-horseman.md) encaisse 20 par coup.
- **La cavalerie qui charge une ligne en formation.** La cavalerie lourde qui frappe de face une infanterie lourde en formation se cabre après son coup et s'éloigne de 25 à 35 m, sauf si elle attaque en coin. Une ligne de lanciers en formation brise donc les charges de cavalerie les unes après les autres.
- **Les engins de siège qu'il parvient à atteindre.** Un [mangonneau](mangonel.md) a une armure de 5 à l'avant : 25 par coup.
- Le jeu lui-même considère les cavaliers et les béliers comme les meilleures cibles de l'infanterie lourde : le [curseur d'attaque](../mechanics/combat.md#unit-classes) devient vert quand il passe sur eux.

## Faible contre <!-- #weak-against -->

- **Les troupes de tir.** Pour la cavalerie légère, le lancier est la cible idéale. Une [chasseresse à cheval](pagan-mounted-bowoman.md) ou un [dragon à cheval](mounted-hand-gunner.md) est trois fois plus rapide (vitesse de 12 contre 3,6), et leurs tirs à 18 ou 20 infligent encore 10 à 12 de face, 17 à 19 dans le dos.
- **Les fantassins plus lourds.** Un [homme d'armes](pikeman.md) lui inflige 27 et n'en encaisse que 18.
- **Les attaques de flanc et de dos.** Armure de 4 sur les côtés et de 1 à l'arrière : un chevalier dans son dos lui inflige 28 par coup.
- **Les éclats.** Les pierres des mangonneaux et des trébuchets blessent tout le monde à moins de 8 m : des lanciers serrés perdent des hommes à chaque tir.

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
- [S'entraîner](../commands/train.md)
- [Se mettre en formation](../commands/formation.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Disposez les lanciers en [ligne](../commands/formation.md) face à la cavalerie ennemie : la ligne augmente l'attaque et l'armure d'un cinquième ([formations](../mechanics/formations.md#bonuses)), et la cavalerie qui charge se brise sur son front.
- Contre des archers, formez un cercle : l'infanterie lourde en cercle subit 30 % de dégâts de projectiles en moins.
- Employez-les tôt ; plus tard dans la partie, un [homme d'armes](pikeman.md) ou une [guerrière de l'aube](pagan-spearwoman.md) fait mieux le même travail.
- Pour battre des lanciers, tirez-leur dessus avec des archers montés ou frappez-les de côté.
