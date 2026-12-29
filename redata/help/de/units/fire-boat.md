---
title: Brander
order: 10
translation-of: 7a6e6c8c6365
---

# Brander

<!-- gen:icon -->
![Brander](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 200 Holz |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 70 |
| Rüstung | 10 (vorn 1, Seiten 1, hinten 1) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 30 alle 2 s, Reichweite 35 m |
| Schaden an Gebäuden | 5 pro Geschoss |
| Tempo | 10 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The fire boat is a fast (speed 10) but flimsy ship, 70 hit points and armour 1, that showers ships and the shore with burning arrows: three every 2 seconds, 30 damage each. It costs 100 food and 200 wood at the [Dock](../buildings/dock-wood.md).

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

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** every 2 s it shoots 3 burning arrows at enemies within 35 m: 30 damage and 5 structure damage each. They are not ordinary arrows, so arrow armour does not help against them. They do not set buildings on fire, but they can set off an [Explosive Cart](explosive-cart.md).
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Ships at close range.** 22 an arrow to a [Corsair](arrow-boat.md), 20 to a [Cog](cog.md)'s side, 8 even to a [Galleass](bombard-boat.md), three arrows every 2 s.
- **Troops on the shore**, including siege engines and clerics with arrow armour: 18 to a knight's front, 25 to a mangonel's.

## Schwach gegen <!-- #weak-against -->

- **Corsairs.** One volley of three bolts (25 each) sinks it.
- **Anything that shoots back**: 70 hit points last two Galleass balls or five arrows.
- **Range**: at 35 m it has to get close.

## Tipps <!-- #tips -->

- Send several at once: they burn fast and die fast.
- Use their speed to close on Galleasses and Cogs, and keep away from Corsairs.
