---
title: Chariot de ravitaillement
order: 10
translation-of: 69f1cf69dbd0
---

# Chariot de ravitaillement

<!-- gen:icon -->
![Chariot de ravitaillement](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 150 bois |
| Consommation de nourriture | 1 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Vitesse | 3,3 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le chariot de ravitaillement est à la fois un hôpital de campagne et un chariot de munitions. Il soigne avec votre nourriture les troupes blessées autour de lui, remplit leur barre de charge et peut ramasser des sacs de marchandises. Il coûte 100 nourriture et 150 bois, a 100 points de vie et est lent (vitesse de 3,3) ; comme les autres chariots, il ne peut entrer ni en forêt ni en terrain rocheux. Les flèches lui font peu de mal : il ne subit qu'un quart de leurs dégâts.

## Capacités <!-- #abilities -->

- **[Distribuer des rations (chariot de ravitaillement)](../commands/supply.md) :** le chariot se rend auprès d'un allié blessé, puis rend chaque seconde 5 points de vie (environ 8 après la recherche [Chirurgie](../upgrades/surgery.md)) à chaque allié blessé à moins de 30 m. Chaque soin vous coûte 1 nourriture. Il s'arrête quand plus personne n'est blessé à proximité ou que votre nourriture est épuisée. Les engins de siège, les élémentaires et les autres unités qui ne peuvent pas être soignées sont ignorés.
- **[Distribuer des rations (formation)](../commands/formation-supply.md) :** la même chose pour tous les blessés d'une de vos formations.
- **Réapprovisionnement :** vos unités à moins de 25 m (50 m avec [Logistique](../upgrades/logistics.md)) reçoivent 10 points de charge supplémentaires toutes les 5 secondes, ce qui recharge bien plus vite les munitions des archers, des mousquetaires et des engins de siège. Une unité qui reçoit l'ordre [Refaire le plein de munitions](../commands/resupply.md) s'approche à moins de 10 m du chariot et y est soignée.
- **[Ramasser le sac de ressources](../commands/supply-wagon-pick-up-sack.md) :** il charge les marchandises des sacs (jusqu'à 800) et les porte à un dépôt.
- **En garde**, il soigne les alliés blessés à moins de 15 m de l'unité qu'il protège.

## Fort contre <!-- #strong-against -->

- Rien au combat (un coup à 5).

## Faible contre <!-- #weak-against -->

- **N'importe quel soldat**, la cavalerie surtout. C'est une proie facile : la cavalerie lourde le compte parmi ses meilleures cibles.
- **Les engins de siège** le considèrent eux aussi comme leur meilleure cible.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Entrepôt](../buildings/warehouse-stone.md)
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
- [Halte](../commands/halt.md)
- [Interroger](../commands/interrogate.md)
- [Distribuer des rations (formation)](../commands/formation-supply.md)
- [Distribuer des rations (chariot de ravitaillement)](../commands/supply.md)
- [Monter à bord](../commands/board-vessel.md)
- [Ramasser le sac de ressources (chariot de ravitaillement)](../commands/supply-wagon-pick-up-sack.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Lors d'une longue campagne, placez un chariot de ravitaillement juste derrière une formation : les soldats n'auront ni à rentrer se faire soigner, ni à craindre de manquer de flèches.
- Surveillez votre nourriture : chaque point de vie rendu en coûte.
- Faites-le garder par quelques lanciers ; le perdre loin de chez vous prive l'armée de soins.
