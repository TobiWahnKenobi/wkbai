---
title: Korsar
order: 10
translation-of: 84496ca1d322
---

# Korsar

<!-- gen:icon -->
![Korsar](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 400 Holz |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 300 |
| Rüstung | 10 (vorn 8, Seiten 8, hinten 8) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 26 alle 4 s, Reichweite 70 m |
| Tempo | 8 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Corsair is a warship full of archers: 300 hit points, armour 8 on every side and volleys of three bolts, each for 26. It costs 100 food and 400 wood at the [Dock](../buildings/dock-wood.md). It never runs out of bolts.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Hafen](../buildings/dock-wood.md)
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
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Salve aus Brandpfeilen](../commands/arrow-boat-attack.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Reparieren (im Hafen)](../commands/docking.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** left to itself, it shoots 3 bolts every 4 s at up to the 3 nearest enemy units within 70 m. Given a target, it puts all 3 bolts into it every 5 s.
- Its bolts count as arrows: anything with arrow armour takes only a quarter.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Fire Boats.** Three bolts do 25 each to a Fire Boat's 70 hit points: one volley sinks it.
- **Troops on the shore.** 24 a bolt to an archer, 14 to a knight, three bolts at a time.
- **Cogs from the side** (16 a bolt) and anything without armour.

## Schwach gegen <!-- #weak-against -->

- **[Galleasses](bombard-boat.md)**: armour 22 lets only 4 of each bolt through, while each Galleass ball does 42.
- **Siege engines and clerics on the shore**, with their arrow armour.
- **Massed Fire Boats** if it cannot sink them first: each one does 22 an arrow, three arrows every 2 s.

## Tipps <!-- #tips -->

- Clear enemy ships and shore troops before your cogs land.
- Hunt Fire Boats with it; leave Galleasses to your own Galleasses.
- Send it home to the dock to repair between fights.
