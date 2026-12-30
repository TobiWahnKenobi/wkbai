---
title: Carro de suministros
order: 10
translation-of: 69f1cf69dbd0
---

# Carro de suministros

<!-- gen:icon -->
![Carro de suministros](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 150 madera |
| Consumo de comida | 1 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Velocidad | 3,3 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The supply wagon is a field hospital and ammunition cart. It heals wounded troops around it with your food, refills their charge bars and can collect sacks of goods. It costs 100 food and 150 wood, has 100 hit points, and is slow (speed 3.3); like other wagons it can't enter forest or rocky ground. Arrows do it little harm: it takes only a quarter of an arrow's damage.

## Habilidades <!-- #abilities -->

- **[Distribute Food Rations (Supply)](../commands/supply.md):** the wagon goes to a wounded ally and then, every second, heals every wounded ally within 30 m by 5 hit points (about 8 after [Surgery](../upgrades/surgery.md)). Each heal costs you 1 food. It stops when no one nearby is hurt or your food runs out. Siege engines, elementals and other units that can't be healed are skipped.
- **[Distribute Food Rations (Formation Supply)](../commands/formation-supply.md):** the same for every wounded member of one of your formations.
- **Resupply:** your units within 25 m (50 m with [Logistics](../upgrades/logistics.md)) get 10 extra charge every 5 seconds, which refills archers', gunners' and siege engines' ammunition much faster. A unit given [Resupply Ammunition](../commands/resupply.md) walks to within 10 m of the wagon and is healed there.
- **[Pick Up Resource Sack](../commands/supply-wagon-pick-up-sack.md):** it loads goods from sacks (up to 800) and takes them to a store.
- **On guard**, it heals wounded allies within 15 m of the unit it guards.

## Fuerte contra <!-- #strong-against -->

- Nothing in a fight (a 5-point blow).

## Débil contra <!-- #weak-against -->

- **Any soldier**, cavalry most of all. It is easy prey: heavy cavalry rates it among the best targets.
- **Siege engines** rate it as their best target too.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Almacén](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Repartir raciones (formación)](../commands/formation-supply.md)
- [Repartir raciones (carro de suministros)](../commands/supply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Recoger el saco de recursos (carro de suministros)](../commands/supply-wagon-pick-up-sack.md)
- [Reponer munición](../commands/resupply.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Park a supply wagon just behind a formation on a long campaign so the soldiers neither walk home to heal nor run out of arrows.
- Watch your food: every hit point healed costs it.
- Guard it with a few spearmen; losing it far from home leaves the army without healing.
