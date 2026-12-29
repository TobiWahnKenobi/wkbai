---
title: Imperiale Burg
order: 10
translation-of: 0106a9ea8a34
---

# Imperiale Burg

<!-- gen:facts -->
```facts
blueprint: Castle_Celestial
```

<!-- facts:static -->
| | |
|---|---|
| Festigkeit (Zustand des Gebäudes) | 2000 |
| Fernkampfangriff | 15 per arrow |
| Reparaturkosten | 750 Holz, 150 Gold |
| Sichtweite | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Imperial Castle is your Manor's third level. The Keep becomes this Castle by itself when you finish a Cathedral. It has structural integrity 2000 and opens the third tier of research at the Blacksmith; with a Castle you may also build another Manor.

## Was es bewirkt <!-- #what-it-does -->

- **Its own archers:** four archers live inside. About every 5 seconds each looses an arrow. Its range is its sight (10, about 50 m, a little more from high ground). It aims at enemy units only, never at buildings: the nearest, one target for every two shots. Arrows do 15 damage, more when the target stands lower (up to double), and the Blacksmith's [light infantry weapons](../upgrades/light-infantry-iron-tipped-weapon.md) make them hit harder.
- **Shelter for peasants:** 50 places. [Sanctuary (Ring Bell)](../commands/ring-bell.md) sends every peasant to the nearest of your buildings with room within 200 m; [Sanctuary (Recall Peasants)](../commands/recall-peasants.md) sends them back to the work they left. Soldiers can't be ordered inside (only Artos can enter). After the [Crossbow](../upgrades/crossbow.md) research everyone inside shoots too, sheltering peasants included.
- **Stores goods:** peasants and carts deliver here, straight into your stock. If an enemy destroys it, they take a share of your stock ([sacks and losses](../mechanics/resources.md#sacks-and-losses)).
- **Militia:** [Conscript all Peasants into Militia](../commands/conscript-all-peasants.md) arms every peasant at once; [Convert all Militia into Peasants](../commands/demob-all-militia.md) sends them back to work.
- **Resupply:** your and your allies' archers, gunners, siege engines and other troops that use ammunition get 10 back every 5 seconds or so while within 25 m of it; 50 m after [Logistics](../upgrades/logistics.md).
- **Falling:** below 10% of its strength, everyone inside runs out unhurt.

## Verteidigung <!-- #defence -->

- **Strength:** 2000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 0.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Entsteht aus:** Bau: [Kathedrale](cathedral-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
- **Der Bau schaltet frei:** [Gutshof](manor.md)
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

- Use [Sanctuary (Ring Bell)](../commands/ring-bell.md) to send peasants into shelter during a raid.
- A second [Manor](manor.md) elsewhere gives you another place to train peasants and store goods; it also spreads your stock, so one lost headquarters costs you less.
