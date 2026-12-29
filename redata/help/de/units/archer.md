---
title: Bogenschütze
order: 10
translation-of: 45c589690648
---

# Bogenschütze

<!-- gen:icon -->
![Bogenschütze](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 60 Nahrung, 20 Holz |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 50 |
| Rüstung | 6 (vorn 2, Seiten 1, hinten 0) |
| Nahkampfangriff | 15 alle 1,5 s |
| Fernkampfangriff | 15 alle 3,2 s, Reichweite 70 m |
| Tempo | 5,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The archer is the basic missile soldier: 60 food and 20 wood at the [Barracks](../buildings/barracks-stone.md), no research needed. It shoots 15-point arrows every 3.2 seconds out to 70 m, but has only 50 hit points and armour 2 at the front, 0 at the rear.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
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
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Munition auffüllen](../commands/resupply.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Karren nehmen](../commands/take-cart.md)
- [Brandpfeil](../commands/fire-arrow.md)
- [Aas fressen](../commands/eat-carrion.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Fire Arrow](../commands/fire-arrow.md):** 15 damage, about one arrow every 3.2 s, range 70 m. When it cannot see its target directly it lobs the arrow over walls and hills, less accurately.
- **Ammunition:** 6 arrows. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One arrow takes about 14 s to come back on its own.
- **Flaming arrows.** After [Flaming Arrow](../upgrades/flaming-arrow.md) (at the [Guildhall](../buildings/guildhall-stone.md)), archers shoot burning arrows by themselves at buildings, ships and explosive carts. A burning arrow uses two arrows' worth of ammunition. A building it hits may catch fire, depending on its fire proofing, and fire spreads to buildings within 25 m.
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 30 m from approaching enemies, shooting as it goes.
- **[Take Cart](../commands/take-cart.md)** and **[Eat Carrion](../commands/eat-carrion.md)** (a hurt archer can eat mutton).

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Unarmoured troops.** An arrow does 14 to a peasant or a javelin rider, 13 to an archer or a gunner, 13 to a mounted huntress.
- **Gunners**: the game rates archers better against gunners than the other way round, and archers can shoot over cover, which gunners cannot.
- **Cavalry from the side or behind**: 10 into a knight's flank, 14 into its rear, against 3 at the front.

## Schwach gegen <!-- #weak-against -->

- **Armour from the front.** A knight's front takes 3, a [Man-at-Arms](pikeman.md) 3, an [Imperial Pikeman](man-at-arms.md) 1.
- **Anything with arrow armour.** Siege engines, clerics, supply wagons, elementals, the Behemoth, Abaddon and the Archangel take only a quarter of an arrow's damage: against a mangonel's front that is nothing.
- **Heavy cavalry.** A knight kills an archer in two blows (27 each); every kind of heavy cavalry is rated well against archers.

## Tipps <!-- #tips -->

- Put archers behind spearmen or pikemen and let them shoot over the line.
- Aim at flanks and rears; from the front, armoured troops barely notice arrows.
- Keep a Supply Wagon near them in long fights; 6 arrows run out fast.
- Use gunners or engines, not archers, against siege weapons.
