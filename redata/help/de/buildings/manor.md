---
title: Gutshof
order: 10
translation-of: ceac2ce68c7e
---

# Gutshof

<!-- gen:icon -->
![Gutshof](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 750 Holz, 150 Gold |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Fernkampfangriff | 15 per arrow |
| Reparaturkosten | 750 Holz, 150 Gold |
| Sichtweite | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Manor is the heart of your town. It trains peasants and carts, stores goods, shoots at attackers and is where most games start. As you build the buildings of a path it grows: into a Keep, then a Castle, then a Palace, each one stronger.

## Was es bewirkt <!-- #what-it-does -->

- **Its own archers:** four archers live inside. About every 5 seconds each looses an arrow. Its range is its sight (10, about 50 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 15 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Shelter for peasants:** 50 places. [Sanctuary (Ring Bell)](../commands/ring-bell.md) sends every peasant to the nearest of your buildings with room within 200 m; [Sanctuary (Recall Peasants)](../commands/recall-peasants.md) sends them back to the work they left. Soldiers can't be ordered inside (only Artos can enter). After the [Crossbow](../upgrades/crossbow.md) research everyone inside shoots too, sheltering peasants included.
- **Stores goods:** peasants and carts deliver here, straight into your stock. If an enemy destroys it, they take a share of your stock ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).
- **Militia:** [Conscript all Peasants into Militia](../commands/conscript-all-peasants.md) arms every peasant at once; [Convert all Militia into Peasants](../commands/demob-all-militia.md) sends them back to work.

## Verteidigung <!-- #defence -->

- **Strength:** 600.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Imperiale Burg](castle-celestial.md) oder Bau: [Heidnische Burg](castle-pagan.md) oder Bau: [Renaissance-Burg](castle-tech.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Angreifen (Fort)](../commands/fort-attack.md)
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Zuflucht (Glocke läuten)](../commands/ring-bell.md)
- [Zuflucht (Bauern zurückrufen)](../commands/recall-peasants.md)
- [Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md)
- [Alle Milizionäre wieder zu Bauern machen](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Keep it training peasants for most of the early game.
- Ring the bell ([Sanctuary (Ring Bell)](../commands/ring-bell.md)) when raiders come: the peasants hide, and come back to work when you recall them.
- It shoots without a garrison, but only four arrows at a time: it needs soldiers around it against a real attack.
- [Conscript all Peasants into Militia](../commands/conscript-all-peasants.md) arms the whole town at once; [Convert all Militia into Peasants](../commands/demob-all-militia.md) sends them back to work.
- A second Manor needs a Castle first.
