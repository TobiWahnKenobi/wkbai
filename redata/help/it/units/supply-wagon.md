---
title: Carro di rifornimenti
order: 10
translation-of: 69f1cf69dbd0
---

# Carro di rifornimenti

<!-- gen:icon -->
![Carro di rifornimenti](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 150 legna |
| Consumo di cibo | 1 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 3,3 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The supply wagon is a field hospital and ammunition cart. It heals wounded troops around it with your food, refills their charge bars and can collect sacks of goods. It costs 100 food and 150 wood, has 100 hit points, and is slow (speed 3.3); like other wagons it can't enter forest or rocky ground. Arrows do it little harm: it takes only a quarter of an arrow's damage.

## Abilità <!-- #abilities -->

- **[Distribute Food Rations (Supply)](../commands/supply.md):** the wagon goes to a wounded ally and then, every second, heals every wounded ally within 30 m by 5 hit points (about 8 after [Surgery](../upgrades/surgery.md)). Each heal costs you 1 food. It stops when no one nearby is hurt or your food runs out. Siege engines, elementals and other units that can't be healed are skipped.
- **[Distribute Food Rations (Formation Supply)](../commands/formation-supply.md):** the same for every wounded member of one of your formations.
- **Resupply:** your units within 25 m (50 m with [Logistics](../upgrades/logistics.md)) get 10 extra charge every 5 seconds, which refills archers', gunners' and siege engines' ammunition much faster. A unit given [Resupply Ammunition](../commands/resupply.md) walks to within 10 m of the wagon and is healed there.
- **[Pick Up Resource Sack](../commands/supply-wagon-pick-up-sack.md):** it loads goods from sacks (up to 800) and takes them to a store.
- **On guard**, it heals wounded allies within 15 m of the unit it guards.

## Forte contro <!-- #strong-against -->

- Nothing in a fight (a 5-point blow).

## Debole contro <!-- #weak-against -->

- **Any soldier**, cavalry most of all. It is easy prey: heavy cavalry rates it among the best targets.
- **Siege engines** rate it as their best target too.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Magazzino](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Distribuire razioni (formazione)](../commands/formation-supply.md)
- [Distribuire razioni (carro di rifornimenti)](../commands/supply.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Raccogliere il sacco di risorse (carro di rifornimenti)](../commands/supply-wagon-pick-up-sack.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Park a supply wagon just behind a formation on a long campaign so the soldiers neither walk home to heal nor run out of arrows.
- Watch your food: every hit point healed costs it.
- Guard it with a few spearmen; losing it far from home leaves the army without healing.
