---
title: Dragoner
order: 10
translation-of: b80021e41b3e
---

# Dragoner

<!-- gen:icon -->
![Dragoner](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 20 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 120 |
| Rüstung | 7 (vorn 1, Seiten 0, hinten 0) |
| Nahkampfangriff | 22 alle 2 s |
| Fernkampfangriff | 20 alle 4 s, Reichweite 75 m |
| Tempo | 12 |
| Sichtweite | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Dragoon is a horseman with a firearm: speed 12, 120 hit points and a 20-point shot every 4 seconds out to 75 m, for 100 food and 20 gold at the [Stables](../buildings/stables.md). It needs [Gunpowder](../upgrades/celestial-gunpowder.md) and is not offered on the Pagan path. It is light cavalry, armoured almost nowhere (1 at the front, none elsewhere).

## Fähigkeiten <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 13 shots on a full charge bar; the bar refills by about 1 a second, faster near a [Supply Wagon](supply-wagon.md). It needs a clear line of sight and won't fire over hills or walls.
- **Bullets are not arrows:** units that shrug off arrows (siege engines, priests, the Archangel) take a bullet's full damage less their armour.
- **[Skirmish](../commands/skirmish-mode.md):** when enemy heavy infantry, heavy cavalry or a fighting siege beast comes within about 37 m, it rides away to the far side and keeps shooting. It doesn't skirmish in a formation, or with your Palings or heavy infantry close in front of it. [Hold Ground](../commands/hold-ground.md) switches this off.
- **[Follow Next Unit Selected](../commands/follow.md)** keeps it next to another unit.

## Stark gegen <!-- #strong-against -->

- **Slow heavy infantry**, which light cavalry rates as its ideal target: 12 a shot through a [Spearman](spearman.md)'s front, 19 in its back, and the spearman can't catch it.
- **Siege engines and priests**: 15 a shot to a [Mangonel](mangonel.md), where an archer does nothing.
- **Light foot**: 18 a shot to an [Archer](archer.md).

## Schwach gegen <!-- #weak-against -->

- **Heavy cavalry**: a [Knight](knight.md) does 28 a blow and kills it in five.
- **Any melee**: its own blow is 22, but with armour 1 it loses every close fight.
- **Archers**: an [Archer](archer.md) does 14 a shot.
- Hills, walls and woods that block its view.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Ställe](../buildings/stables.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Schießpulver](../upgrades/celestial-gunpowder.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](../buildings/maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Der nächsten gewählten Einheit folgen](../commands/follow.md)
- [Verhören](../commands/interrogate.md)
- [Feuer (Kugel)](../commands/fire-bullet.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Üben](../commands/train.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Ride in, fire, ride out: it is a raider, not a line unit. Leave Skirmish on so it backs away from heavy troops by itself.
- Shoot enemy siege engines and clergy, which archers can hardly hurt.
- Keep your own spearmen near it to fend off cavalry.
