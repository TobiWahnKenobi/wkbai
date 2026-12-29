---
title: Fort
order: 10
translation-of: 10908c932ed4
---

# Fort

<!-- gen:icon -->
![Fort](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 700 bois, 70 or |
| Durée de construction | 40 s |
| Solidité (état du bâtiment) | 400 |
| Attaque à distance | 15 par flèche |
| Coût de réparation | 700 bois, 70 or |
| Champ de vision | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Fort is a wooden strongpoint for ten men. Garrisoned, it shoots at enemies around it and refills your archers' ammunition. It needs the Guildhall's [Fort Upgrade](../upgrades/fort-wood.md) research and a Barracks, and it can be rebuilt in stone as the [Holy Fortress](fort-stone.md).

## Effet <!-- #what-it-does -->

- **Garrison:** 10 of your units fit inside, foot or horse, peasants too (not siege engines or carts). Select them and right-click it ([Garrison](../commands/garrison.md)).
- **Shooting:** it shoots only while someone is inside. About every 5 seconds each archer inside looses an arrow and each gunner fires a bullet (25 damage). Other troops shelter but don't shoot, until the Cathedral's [Crossbow](../upgrades/crossbow.md) research: from then on everyone inside shoots.
- **Range and damage:** its range is its sight (18, about 90 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 15 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Orders:** [Attack (Fort)](../commands/fort-attack.md) picks a target in range; [Hold Fire](../commands/hold-fire.md) stops it shooting, [Fire at Will](../commands/fire-at-will.md) starts it again.
- **Leaving:** [Ungarrison](../commands/ungarrison.md) lets everyone out into a ring 10 m around it; [Ungarrison Hand to Hand Defenders](../commands/ungarrison-hand-to-hand-units.md) only those who don't shoot. When it falls below 10% of its strength, everyone inside runs out unhurt.
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Upgrade:** [Upgrade to Holy Fortress](../upgrades/upgrade-to-stone-fort.md) after [Shield of God](../upgrades/masonry.md): 20 places, strength 900.

## Défense <!-- #defence -->

- **Strength:** 400.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** [Transformer la tour de guet en fort](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Fort (recherche)](../upgrades/fort-wood.md)
- construire : [Caserne](barracks-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Transformer en forteresse sainte](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Attaquer (fort)](../commands/fort-attack.md)
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Faire sortir les défenseurs au corps à corps](../commands/ungarrison-hand-to-hand-units.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Garrison archers or gunners: other troops only shelter (until the Crossbow research).
- Ten archers mean ten arrows every 5 seconds at five targets.
- Archers and siege engines fighting next to it keep their ammunition topped up.
- [Upgrade to Holy Fortress](../upgrades/upgrade-to-stone-fort.md) after [Shield of God](../upgrades/masonry.md).
