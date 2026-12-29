---
title: Manoir
order: 10
translation-of: ceac2ce68c7e
---

# Manoir

<!-- gen:icon -->
![Manoir](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 750 bois, 150 or |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 600 |
| Attaque à distance | 15 par flèche |
| Coût de réparation | 750 bois, 150 or |
| Champ de vision | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Manor is the heart of your town. It trains peasants and carts, stores goods, shoots at attackers and is where most games start. As you build the buildings of a path it grows: into a Keep, then a Castle, then a Palace, each one stronger.

## Effet <!-- #what-it-does -->

- **Its own archers:** four archers live inside. About every 5 seconds each looses an arrow. Its range is its sight (10, about 50 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 15 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Shelter for peasants:** 50 places. [Sanctuary (Ring Bell)](../commands/ring-bell.md) sends every peasant to the nearest of your buildings with room within 200 m; [Sanctuary (Recall Peasants)](../commands/recall-peasants.md) sends them back to the work they left. Soldiers can't be ordered inside (only Artos can enter). After the [Crossbow](../upgrades/crossbow.md) research everyone inside shoots too, sheltering peasants included.
- **Stores goods:** peasants and carts deliver here, straight into your stock. If an enemy destroys it, they take a share of your stock ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).
- **Militia:** [Conscript all Peasants into Militia](../commands/conscript-all-peasants.md) arms every peasant at once; [Convert all Militia into Peasants](../commands/demob-all-militia.md) sends them back to work.

## Défense <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Château impérial](castle-celestial.md) ou construire : [Château païen](castle-pagan.md) ou construire : [Château de la Renaissance](castle-tech.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Paysan](../units/peasant.md), [Charrette](../units/cart.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Attaquer (fort)](../commands/fort-attack.md)
- [Faire sortir la garnison](../commands/ungarrison.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Refuge (sonner la cloche)](../commands/ring-bell.md)
- [Refuge (rappeler les paysans)](../commands/recall-peasants.md)
- [Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md)
- [Renvoyer toute la milice aux champs](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Keep it training peasants for most of the early game.
- Ring the bell ([Sanctuary (Ring Bell)](../commands/ring-bell.md)) when raiders come: the peasants hide, and come back to work when you recall them.
- It shoots without a garrison, but only four arrows at a time: it needs soldiers around it against a real attack.
- [Conscript all Peasants into Militia](../commands/conscript-all-peasants.md) arms the whole town at once; [Convert all Militia into Peasants](../commands/demob-all-militia.md) sends them back to work.
- A second Manor needs a Castle first.
