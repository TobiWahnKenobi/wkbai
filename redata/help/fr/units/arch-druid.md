---
title: Archidruide
order: 10
translation-of: 7f581ea970e1
---

# Archidruide

<!-- gen:icon -->
![Archidruide](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 250 nourriture, 150 or |
| Consommation de nourriture | 3 |
| Points de vie | 60 |
| Armure | 5 (avant 2, côtés 0, arrière 0) |
| Attaque au corps à corps | 10 toutes les 2 s |
| Vitesse | 5 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'archidruide est le plus puissant magicien païen. Il vient du [temple de la Lune](../buildings/black-mass.md), et chaque joueur ne peut en avoir qu'un. Il éveille des élémentaires dans les arbres, les rochers et l'or, change les ennemis en arbres, les enlace, les maudit et endurcit vos troupes contre les flèches. C'est un piètre combattant : 60 points de vie, une armure de 2 à l'avant et un coup à 10.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Temple de la Lune](../buildings/black-mass.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Peut devenir ou faire apparaître :** [Élémentaire de bois](wood-elemental.md), [Élémentaire de pierre](stone-elemental-large.md), [Élémentaire d'or](gold-elemental-large.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Éveiller l'élémentaire de bois](../commands/awaken-wood-elemental.md)
- [Éveiller l'élémentaire de pierre](../commands/awaken-stone-elemental.md)
- [Éveiller l'élémentaire d'or](../commands/awaken-gold-elemental.md)
- [Verte pousse](../commands/greengrow.md)
- [Peau d'écorce](../commands/barkskin.md)
- [Enlacer](../commands/entangle.md)
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Créer un portail obscur](../commands/dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Brûler un infidèle](../commands/burn-unbeliever.md)
- [Réparer (grande prêtresse)](../commands/high-priestess-repair.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Maudire](../commands/curse.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

Ses sorts puisent dans une barre de charge de 200 points, vide au départ, qui se remplit d'elle-même d'environ 1 point par seconde : il faut donc environ 190 s pour la remplir. Les chariots de ravitaillement ne la rechargent pas. Les sorts portent à 70 m. Chaque élémentaire en vie ralentit la barre : d'un quart pour un élémentaire de bois, d'un tiers pour un élémentaire de pierre, de moitié pour un élémentaire d'or. Avec 4 élémentaires de bois ou 2 d'or, elle s'arrête.

- **[Éveiller l'élémentaire de bois](../commands/awaken-wood-elemental.md) :** 75 points de charge, sur n'importe quel arbre. L'arbre rapetisse pendant 15 s et devient un [élémentaire de bois](wood-elemental.md) : 200 points de vie, des coups à 40, une armure de 15 de tous côtés, vitesse 5. Aucun bâtiment n'est nécessaire.
- **[Éveiller l'élémentaire de pierre](../commands/awaken-stone-elemental.md) / [Éveiller l'élémentaire d'or](../commands/awaken-gold-elemental.md) :** sur un affleurement rocheux ou un gisement d'or, qui est alors épuisé. Le sort coûte autant de points que le gisement contient encore de pierre ou d'or : un gisement plein de 200 demande donc une barre pleine. Plus le gisement est gros, plus l'élémentaire est grand : un gisement plein donne 500 points de vie et des coups à 100. Nécessite un [arcanum](../buildings/arcanum.md).
- **[Verte pousse](../commands/greengrow.md) :** 100 points de charge, 35 m. Change en arbres une unité ennemie et jusqu'à 3 de ses compagnons à moins de 7 m. Nécessite [l'Homme d'osier](../buildings/wickerman.md). Le démon araignée, le ver de mort, le béhémoth, Abaddon et le druide lui-même sont immunisés.
- **[Enlacer](../commands/entangle.md) :** 70 m. Les unités ennemies à moins de 20 m de la cible s'arrêtent net et perdent 4 points de vie toutes les 3 s. Celles qui entrent dans la zone sont prises elles aussi. Le sort dure 30 s ; les unités qui en sortent peuvent de nouveau se déplacer.
- **[Peau d'écorce](../commands/barkskin.md) :** sur l'une de vos unités à moins de 70 m et sur ses voisines à moins de 20 m. Pendant 20 s, flèches et javelots ne leur infligent que le quart de leurs dégâts. Le sort coûte 5 points de charge par unité, mais il en faut 150 dans la barre pour le lancer. Chaque unité ne peut le recevoir qu'une fois par partie.
- **[Maudire](../commands/curse.md) :** 45 points de charge. La cible et ses 7 compagnons les plus proches à moins de 10 m infligent moitié moins de dégâts, au corps à corps comme à distance, pendant 30 s. La malédiction annule aussi une bénédiction.
- **[Créer un portail obscur](../commands/dark-portal.md) :** 60 points de charge. Ouvre 10 m devant lui un passage vers l'un de vos paysans possédés (c'est la [succube](succubus.md) qui les possède), qui devient la sortie. Le portail reste ouvert environ 120 s, ou jusqu'à ce que des unités totalisant 1200 points de vie l'aient franchi. Nécessite un [arcanum](../buildings/arcanum.md).
- **[Brûler un infidèle](../commands/burn-unbeliever.md) :** il s'approche d'un paysan qui prêche l'hérésie et le brûle.
- **Sorts déjoués :** les malédictions, enlacements, possessions et invocations de l'ennemi qui visent des unités à moins de 50 m de lui échouent.

Quand le druide meurt, ses élémentaires reprennent leur forme première : ceux de bois redeviennent des arbres, ceux de pierre et d'or de petits tas de pierre ou d'or.

## Fort contre <!-- #strong-against -->

- **Armées massées.** Enlacer et Verte pousse agissent sur des groupes, et Maudire réduit de moitié les dégâts de tout un bloc.
- **Engins de siège et troupes lentes**, qui ne peuvent pas échapper à l'enlacement ; le jeu le juge efficace contre les engins de siège.
- **Archers**, grâce à la peau d'écorce sur vos propres troupes et à sa propre protection contre les flèches : une flèche ne lui inflige qu'environ 2 points de dégâts.

## Faible contre <!-- #weak-against -->

- **Tout ce qui l'atteint.** Il n'a que 60 points de vie et une armure de 2 : un chevalier lui inflige 27 par coup et une balle de mousquetaire 18.
- **Mousquetaires et cavalerie** : les balles ignorent sa protection contre les flèches, et les cavaliers sont sur lui avant ses sorts.
- **Clergé ennemi.** Un [prêtre](priest.md), un [évêque](bishop.md), une pièce du roi, une église ou un temple à moins de 50 m de sa cible fait échouer Maudire et Enlacer, et la charge est perdue. La flamme sacrée d'un [inquisiteur](inquisitor.md) lui inflige le double de dégâts, et l'inquisiteur peut aussi l'exorciser.

## Conseils <!-- #tips -->

- Vous ne pouvez en avoir qu'un : gardez-le derrière vos lignes et hors de portée des mousquetaires.
- Éveillez tôt un élémentaire de bois : c'est le moins cher, et il ne demande aucune recherche.
- Enlacez l'ennemi, puis criblez-le de projectiles ou chargez-le pendant qu'il est immobilisé.
- Verte pousse d'un côté, les sorts de pierre, d'or et du portail de l'autre demandent des bâtiments opposés ([l'Homme d'osier](../buildings/wickerman.md) exclut l'[arcanum](../buildings/arcanum.md), et inversement) : choisissez votre voie.
