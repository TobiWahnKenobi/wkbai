---
title: Peasant
ids: [unit/Peasant, command/Spawn Peasant]
order: 10
---

# Peasant

<!-- gen:icon -->
![Peasant](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Cost | 50 food |
| Hit points | 80 |
| Armour | 5 (front 1, sides 0, rear 0) |
| Melee attack | 5 every 2 s |
| Speed | 4 |
| Sight | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Role

The peasant is the worker of your town. Peasants gather food, wood, stone and gold, carry it to a store (10 at a time), put up every building and repair what is damaged. At 50 food each they are cheap, and they cost no food upkeep, but with 80 hit points, armour 1 at the front and none elsewhere and a 5-point blow they die quickly to any soldier.

![Peasants chopping wood and farming](shot:gamedata-peasants-at-work)

## Abilities

- **[Conscript Peasant into Militia](../commands/convert-to-militia.md):** the peasant walks to your nearest Manor or Village and becomes [Militia](militia.md), at no cost.
- **[Extinguish Fire](../commands/extinguish.md):** peasants put out your burning buildings, two at most on each; a peasant picks the nearest fire within 70 m and then goes on to repair the building.
- **[Repair (Character)](../commands/repair-character.md):** mends your siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Wickerman Sacrifice](../commands/wickerman-sacrifice.md):** for a Pagan rite that needs victims, the peasant dances to its death; each one adds 10 to the rite.
- **Panic:** a peasant that is hurt, and not under an attack order, runs 15 m away from its attacker.
- **Danger from magic:** an enemy [Succubus](succubus.md) can possess a peasant and turn it into a heretic, whose preaching makes nearby peasants stop work. A [Priest](priest.md) ends it with [Burn a Heretic](../commands/burn-heretic.md).

## Strong against

- Nothing. A peasant fights only to defend itself.

## Weak against

- **Everything.** Light cavalry and raiders are the worst: a [Vandavar Barbarian](vandavar.md) kills one in four blows, and kills of loaded workers hand their goods to the raider.
- The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make peasants flee on sight.

## Trained at / Built by

<!-- gen:trained -->
- **Trained at:** [Imperial Castle](../buildings/castle-celestial.md), [Imperial Keep](../buildings/keep-celestial.md), [Imperial Palace](../buildings/palace-celestial.md), [Manor](../buildings/manor.md), [Pagan Castle](../buildings/castle-pagan.md), [Pagan Keep](../buildings/keep-pagan.md), [Pagan Palace](../buildings/palace-pagan.md), [Renaissance Castle](../buildings/castle-tech.md), [Renaissance Keep](../buildings/keep-tech.md), [Renaissance Palace](../buildings/palace-tech.md), [Village](../buildings/village-wood.md)
- **Comes from:** [Convert to Peasant](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Needs

<!-- gen:needs -->
- Nothing beyond the building that trains it and the cost.
<!-- /gen:needs -->

## Leads to

<!-- gen:leads -->
- **Builds:** [Manor](../buildings/manor.md), [Warehouse](../buildings/warehouse-stone.md), [Village](../buildings/village-wood.md), [Standard Farm](../buildings/standard-farm.md), [Shop](../buildings/shop-stone.md), [Bank](../buildings/bank.md), [Barracks](../buildings/barracks-stone.md), [Training Dummy](../buildings/training-dummy.md), [Stables](../buildings/stables.md), [Armoury](../buildings/armoury-stone.md), [Dock](../buildings/dock-wood.md), [Trading Post](../buildings/trading-post.md), [Tavern](../buildings/tavern-wood.md), [Hall of Warriors](../buildings/hall-of-warriors.md), [Blacksmith](../buildings/blacksmith.md), [Maypole](../buildings/maypole.md), [Guildhall](../buildings/guildhall-stone.md), [Church](../buildings/church-stone.md), [Sacred Grove](../buildings/temple.md), [Windmill](../buildings/windmill.md), [Sawmill](../buildings/sawmill.md), [Monastery](../buildings/monastery.md), [Temple of the Moon](../buildings/black-mass.md), [Observatory](../buildings/observatory.md), [Cathedral](../buildings/cathedral-stone.md), [The Wickerman](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [University](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Statue of the Archangel](../buildings/michael-statue.md), [Watch Tower](../buildings/watch-tower.md), [Fort](../buildings/fort-wood.md), [Holy Fortress](../buildings/fort-stone.md), [Stockade Gatehouse](../buildings/stockade-gatehouse-closed.md), [Fortified Gatehouse](../buildings/unaligned-gatehouse-closed.md), [Gatehouse Battlements](../buildings/technological-gatehouse-closed.md), [Gatehouse Ramparts](../buildings/celestial-gatehouse-closed.md), [Stockade](../buildings/stockade.md), [Fortified Wall](../buildings/unaligned-wall.md), [Battlements](../buildings/technological-wall.md), [Ramparts](../buildings/celestial-wall.md)
- **Can turn into or call up:** [Militia](militia.md)
<!-- /gen:leads -->

## Commands

<!-- gen:commands -->
- [Capture](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Extinguish Fire](../commands/extinguish.md)
- [Enter Dark Portal](../commands/enter-dark-portal.md)
- [Interrogate](../commands/interrogate.md)
- [Attack](../commands/attack.md)
- [Repair (Character)](../commands/repair-character.md)
- [Finish Building](../commands/finish-building.md)
- [Take Cart](../commands/take-cart.md)
- [Conscript Peasant into Militia](../commands/convert-to-militia.md)
- [Gather Materials](../commands/chop-tree.md)
- [Mine for Stone](../commands/mine.md)
- [Mine Gold](../commands/mine-gold.md)
- [Farm](../commands/farm.md)
- [Trade at Shop](../commands/shop.md)
- [Pick Up Resource Sack (Peasant Pick up Sack)](../commands/peasant-pick-up-sack.md)
- [Deliver Resources (to Deliverable Building)](../commands/deliver-resources-to-deliverable-building.md)
- [Garrison](../commands/garrison.md)
- [Board Vessel](../commands/board-vessel.md)
- [Wickerman Sacrifice](../commands/wickerman-sacrifice.md)
- [Build](../commands/build.md)
- [Repair](../commands/repair.md)
- [Finish Wall](../commands/finish-wall.md)
- [Resupply Ammunition](../commands/resupply.md)
- [Guard Next Unit Selected](../commands/guard.md)
- [Move](../commands/move.md)
<!-- /gen:commands -->

## Tips

- Keep the Manor and Villages training peasants early on: more workers means more of everything later.
- When raiders come, [ring the Manor's bell](../commands/ring-bell.md) so the peasants take shelter, or arm them with [Conscript Peasant into Militia](../commands/convert-to-militia.md); bare peasants lose every fight.
- A peasant builds every town building; the [Sapper](sapper.md) builds the siege engines and traps instead.
- Against Pagans, keep a priest near the fields to unmask possessed peasants.
