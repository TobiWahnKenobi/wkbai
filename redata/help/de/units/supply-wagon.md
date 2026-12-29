---
title: Vorratswagen
order: 10
translation-of: 69f1cf69dbd0
---

# Vorratswagen

<!-- gen:icon -->
![Vorratswagen](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 150 Holz |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 5 alle 2 s |
| Tempo | 3,3 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The supply wagon is a field hospital and ammunition cart. It heals wounded troops around it with your food, refills their charge bars and can collect sacks of goods. It costs 100 food and 150 wood, has 100 hit points, and is slow (speed 3.3); like other wagons it can't enter forest or rocky ground. Arrows do it little harm: it takes only a quarter of an arrow's damage.

## Fähigkeiten <!-- #abilities -->

- **[Distribute Food Rations (Supply)](../commands/supply.md):** the wagon goes to a wounded ally and then, every second, heals every wounded ally within 30 m by 5 hit points (about 8 after [Surgery](../upgrades/surgery.md)). Each heal costs you 1 food. It stops when no one nearby is hurt or your food runs out. Siege engines, elementals and other units that can't be healed are skipped.
- **[Distribute Food Rations (Formation Supply)](../commands/formation-supply.md):** the same for every wounded member of one of your formations.
- **Resupply:** your units within 25 m (50 m with [Logistics](../upgrades/logistics.md)) get 10 extra charge every 5 seconds, which refills archers', gunners' and siege engines' ammunition much faster. A unit given [Resupply Ammunition](../commands/resupply.md) walks to within 10 m of the wagon and is healed there.
- **[Pick Up Resource Sack](../commands/supply-wagon-pick-up-sack.md):** it loads goods from sacks (up to 800) and takes them to a store.
- **On guard**, it heals wounded allies within 15 m of the unit it guards.

## Stark gegen <!-- #strong-against -->

- Nothing in a fight (a 5-point blow).

## Schwach gegen <!-- #weak-against -->

- **Any soldier**, cavalry most of all. It is easy prey: heavy cavalry rates it among the best targets.
- **Siege engines** rate it as their best target too.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Lagerhaus](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [Nahrungsrationen verteilen (Formation)](../commands/formation-supply.md)
- [Nahrungsrationen verteilen (Vorratswagen)](../commands/supply.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Rohstoffsack aufheben (Vorratswagen)](../commands/supply-wagon-pick-up-sack.md)
- [Munition auffüllen](../commands/resupply.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Park a supply wagon just behind a formation on a long campaign so the soldiers neither walk home to heal nor run out of arrows.
- Watch your food: every hit point healed costs it.
- Guard it with a few spearmen; losing it far from home leaves the army without healing.
