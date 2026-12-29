---
title: Söldner
order: 10
translation-of: 4f665fa04218
---

# Söldner

<!-- gen:icon -->
![Söldner](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 20 Gold |
| Trefferpunkte | 120 |
| Rüstung | 8 (vorn 10, Seiten 5, hinten 2) |
| Nahkampfangriff | 25 alle 3 s |
| Tempo | 3 |
| Sichtweite | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The mercenary is paid in gold only (20 gold at the [Tavern](../buildings/tavern-wood.md)) and eats no food, which makes it useful when food is short. It is heavy infantry with 120 hit points, a 25-point blow every 3 seconds and armour 10 from the front, 5 on the sides and 2 from behind. It can also set buildings on fire.

## Fähigkeiten <!-- #abilities -->

- **[Arson Attack](../commands/arson.md):** the mercenary stands at an enemy building for 15 seconds and sets it alight. If it is interrupted, nothing burns. A fresh fire takes 5 structure at once and then keeps burning, growing stronger and spreading to buildings within 25 m until peasants put it out. A formation that is given the order breaks up and every member sets a fire.

## Stark gegen <!-- #strong-against -->

- **Buildings**, through arson: fire does far more than its 0.1 structure damage a blow.
- **Light foot**: 23 a blow to an [Archer](archer.md) or [Gunner](gunner.md).

## Schwach gegen <!-- #weak-against -->

- **Regular heavy infantry.** It does 17 every 3 seconds to a [Spearman](spearman.md); the spearman does 20 every 2.5 seconds back.
- **Cavalry**: a [Knight](knight.md) does 19 a blow and the mercenary only 13 back.
- **Archangel and demons**: idle mercenaries flee from them.
- It sees little (sight 3) and is slow (speed 3).

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Taverne](../buildings/tavern-wood.md)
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
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Karren nehmen](../commands/take-cart.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Verhören](../commands/interrogate.md)
- [Brandstiftung](../commands/arson.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
- Use them to burn outlying enemy buildings while your army keeps the enemy busy.
- Pair them with faster units that spot for them.
