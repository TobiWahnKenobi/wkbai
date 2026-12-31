---
title: Grande prêtresse
order: 10
translation-of: efb143ebc49c
---

# Grande prêtresse

<!-- gen:icon -->
![Grande prêtresse](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Consommation de nourriture | 3 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 10 toutes les 2 s |
| Vitesse | 3,6 |
| Champ de vision | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La grande prêtresse représente le clergé païen et vient du [bosquet sacré](../buildings/temple.md). Elle construit le [cercle de pierres](../buildings/henge.md), change les soldats ennemis en hordes hurlantes, maudit l'ennemi, ouvre des portails obscurs et peut lever une armée fantôme. Ce n'est pas une combattante : 100 points de vie et un coup à 10.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Bosquet sacré](../buildings/temple.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Construit :** [Cercle de pierres](../buildings/henge.md)
- **Peut devenir ou faire apparaître :** [Horde hurlante](gibbering-horde.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Construire](../commands/build.md)
- [Halte](../commands/halt.md)
- [Créer un portail obscur](../commands/dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Brûler un infidèle](../commands/burn-unbeliever.md)
- [Réparer (grande prêtresse)](../commands/high-priestess-repair.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Métamorphoser en horde hurlante](../commands/summon-gibbering-horde.md)
- [Maudire](../commands/curse.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Armée fantôme](../commands/ghost-army.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

Ses sorts puisent dans une barre de charge de 60 points, vide au départ, qui se remplit d'elle-même d'environ 1 point par seconde : il faut donc à peu près une minute pour la remplir. Les chariots de ravitaillement ne la rechargent pas. La malédiction porte à 50 m, la métamorphose à 60 m.

- **[Construire](../commands/build.md) :** elle construit le [cercle de pierres](../buildings/henge.md). L'ordre [Réparer (grande prêtresse)](../commands/high-priestess-repair.md) aide à terminer un cercle de pierres en construction, à raison de 7,5 points par seconde ; il ne répare pas un cercle de pierres achevé.
- **[Métamorphoser en horde hurlante](../commands/summon-gibbering-horde.md) :** une barre pleine (60), 60 m. L'unité ennemie visée meurt aussitôt et une meute de vos propres [hordes hurlantes](gibbering-horde.md) apparaît à sa place, une par tranche de 10 points de vie qu'elle avait. Il faut 3 places libres dans votre population. Le sort agit sur les paysans, archers, lanciers, piquiers, chevaliers, éclaireurs, miliciens, moines et la plupart des autres soldats ordinaires.
- **[Maudire](../commands/curse.md) :** 45 points de charge. La cible et ses 7 compagnons les plus proches à moins de 10 m infligent moitié moins de dégâts pendant 30 s et perdent toute bénédiction.
- **[Créer un portail obscur](../commands/dark-portal.md) :** 60 points de charge. Un passage vers l'un de vos paysans possédés, ouvert environ 120 s ou jusqu'à ce que des unités totalisant 1200 points de vie l'aient franchi. Nécessite un [arcanum](../buildings/arcanum.md).
- **[Armée fantôme](../commands/ghost-army.md)** et **[Brûler un infidèle](../commands/burn-unbeliever.md)** (brûle un paysan qui prêche l'hérésie).
- **Protection contre les flèches :** flèches et javelots n'infligent que le quart de leurs dégâts.
- **Sorts déjoués :** les sorts ennemis qui visent des unités à moins de 50 m d'elle échouent.

## Fort contre <!-- #strong-against -->

- **Grosses unités isolées.** La métamorphose tue net un chevalier ou un piquier et vous donne des hordes en échange : plus la victime est robuste, plus il y a de hordes.
- **Archers** : grâce à sa protection contre les flèches et à son armure avant de 5, une flèche ne lui fait rien de face.

## Faible contre <!-- #weak-against -->

- **Mousquetaires et cavalerie.** Une balle inflige 15, un chevalier 24 par coup : elle meurt vite.
- **Clergé ennemi.** Un [prêtre](priest.md), un [moine](monk.md), un [évêque](bishop.md), un [inquisiteur](inquisitor.md), un [guerrier saint](monastic-knight.md), un [archidruide](arch-druid.md), une autre grande prêtresse, une pièce du roi, une église, un monastère, une cathédrale ou un temple à moins de 50 m de sa cible fait échouer ses sorts, et la charge est perdue. Les [inquisiteurs](inquisitor.md) la brûlent avec des dégâts doublés et peuvent l'exorciser.

## Conseils <!-- #tips -->

- Formez-en une tôt sur la voie païenne : il vous la faut pour le cercle de pierres.
- Gardez une barre pleine pour la meilleure unité de l'ennemi, un chevalier ou un piquier lourd.
- Gardez-la derrière votre ligne ; elle est lente (3,6) et facile à rattraper.
