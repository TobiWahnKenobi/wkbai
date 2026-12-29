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

The supply wagon is a field hospital and ammunition cart. It heals wounded troops around it with your food, refills their charge bars and can collect sacks of goods. It costs 100 food and 150 wood, has 100 hit points, and is slow (speed 3.3); like other wagons it can't enter forest or rocky ground. Arrows do it little harm: it takes only a quarter of an arrow's damage.

## Capacités <!-- #abilities -->

- **[Distribute Food Rations (Supply)](../commands/supply.md):** the wagon goes to a wounded ally and then, every second, heals every wounded ally within 30 m by 5 hit points (about 8 after [Surgery](../upgrades/surgery.md)). Each heal costs you 1 food. It stops when no one nearby is hurt or your food runs out. Siege engines, elementals and other units that can't be healed are skipped.
- **[Distribute Food Rations (Formation Supply)](../commands/formation-supply.md):** the same for every wounded member of one of your formations.
- **Resupply:** your units within 25 m (50 m with [Logistics](../upgrades/logistics.md)) get 10 extra charge every 5 seconds, which refills archers', gunners' and siege engines' ammunition much faster. A unit given [Resupply Ammunition](../commands/resupply.md) walks to within 10 m of the wagon and is healed there.
- **[Pick Up Resource Sack](../commands/supply-wagon-pick-up-sack.md):** it loads goods from sacks (up to 800) and takes them to a store.
- **On guard**, it heals wounded allies within 15 m of the unit it guards.

## Fort contre <!-- #strong-against -->

- Nothing in a fight (a 5-point blow).

## Faible contre <!-- #weak-against -->

- **Any soldier**, cavalry most of all. It is easy prey: heavy cavalry rates it among the best targets.
- **Siege engines** rate it as their best target too.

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
- [Aborder le navire](../commands/board-vessel.md)
- [Ramasser le sac de ressources (chariot de ravitaillement)](../commands/supply-wagon-pick-up-sack.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Park a supply wagon just behind a formation on a long campaign so the soldiers neither walk home to heal nor run out of arrows.
- Watch your food: every hit point healed costs it.
- Guard it with a few spearmen; losing it far from home leaves the army without healing.
