---
title: Dragon à cheval
order: 10
translation-of: b80021e41b3e
---

# Dragon à cheval

<!-- gen:icon -->
![Dragon à cheval](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 20 or |
| Consommation de nourriture | 1 |
| Points de vie | 120 |
| Armure | 7 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 22 toutes les 2 s |
| Attaque à distance | 20 toutes les 4 s, portée 75 m |
| Vitesse | 12 |
| Champ de vision | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le dragon à cheval est un cavalier muni d'une arme à feu : une vitesse de 12, 120 points de vie et un tir à 20 toutes les 4 secondes, jusqu'à 75 m, pour 100 nourriture et 20 or à l'[écurie](../buildings/stables.md). Il exige la [poudre à canon](../upgrades/celestial-gunpowder.md) et n'est pas proposé sur la voie païenne. C'est une cavalerie légère, presque sans armure (1 à l'avant, aucune ailleurs).

## Capacités <!-- #abilities -->

- **[Feu (balle)](../commands/fire-bullet.md) :** 13 tirs avec une barre de charge pleine ; elle remonte d'environ 1 par seconde, plus vite près d'un [chariot de ravitaillement](supply-wagon.md). Il lui faut une ligne de tir dégagée : il ne tire pas par-dessus les collines ni les murs.
- **Les balles ne sont pas des flèches :** les unités que les flèches n'inquiètent pas (engins de siège, prêtres, Archange) subissent tous les dégâts d'une balle, moins leur armure.
- **[Harceler](../commands/skirmish-mode.md) :** quand de l'infanterie lourde, de la cavalerie lourde ou une bête de siège combattante de l'ennemi approche à moins de 37 m environ, il s'éloigne du côté opposé et continue de tirer. Il ne harcèle pas en formation, ni quand vos clôtures de pieux ou votre infanterie lourde se trouvent juste devant lui. [Tenir la position](../commands/hold-ground.md) désactive ce comportement.
- **[Suivre la prochaine unité sélectionnée](../commands/follow.md)** le maintient auprès d'une autre unité.

## Fort contre <!-- #strong-against -->

- **L'infanterie lourde, lente**, que la cavalerie légère considère comme sa cible idéale : 12 par tir contre l'avant d'un [lancier](spearman.md), 19 dans son dos, et le lancier ne peut pas le rattraper.
- **Les engins de siège et les prêtres** : 15 par tir contre un [mangonneau](mangonel.md), là où un archer ne fait rien.
- **L'infanterie légère** : 18 par tir contre un [archer](archer.md).

## Faible contre <!-- #weak-against -->

- **La cavalerie lourde** : un [chevalier](knight.md) lui inflige 28 par coup et le tue en cinq.
- **Tout corps à corps** : il frappe lui-même à 22, mais avec une armure de 1 il perd tous les combats rapprochés.
- **Les archers** : un [archer](archer.md) lui inflige 14 par tir.
- Les collines, les murs et les bois qui lui bouchent la vue.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Écurie](../buildings/stables.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Poudre à canon](../upgrades/celestial-gunpowder.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](../buildings/maypole.md) (la voie païenne).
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
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Suivre la prochaine unité sélectionnée](../commands/follow.md)
- [Interroger](../commands/interrogate.md)
- [Feu (balle)](../commands/fire-bullet.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [S'entraîner](../commands/train.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Approchez, tirez, repartez : c'est un pillard, pas une unité de ligne. Laissez l'ordre Harceler activé pour qu'il recule de lui-même devant les troupes lourdes.
- Tirez sur les engins de siège et le clergé ennemis, que les archers blessent à peine.
- Gardez vos lanciers près de lui pour repousser la cavalerie.
