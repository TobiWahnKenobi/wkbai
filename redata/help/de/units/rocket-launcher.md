---
title: Raketenwerfer
order: 10
translation-of: a64f5d62baec
---

# Raketenwerfer

<!-- gen:icon -->
![Raketenwerfer](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 500 Holz, 500 Gold |
| Bauzeit | 80 s |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 400 |
| Rüstung | 5 (vorn 5, Seiten 5, hinten 5) |
| Nahkampfangriff | 20 alle 6 s |
| Sichtweite | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The rocket launcher fires rockets that ignore armour. A [Sapper](sapper.md) builds it for 500 wood and 500 gold in 80 seconds, after [Rocketry](../upgrades/rocketry.md). It has 400 hit points and armour 5, and comes out limbered: it must be unlimbered to fire, and can't move while unlimbered.

## Fähigkeiten <!-- #abilities -->

- **[Fire Rocket](../commands/fire-rocket.md):** from 25 m out to 200 m. A rocket takes 150 hit points and 250 structure from everything within 10 m of where it hits, and 60 hit points and 80 structure from everything within 30 m. The unit or building it strikes takes another 150 and 250. Armour, research and arrow-proofing don't count, and it hits your own and allied units as well.
- **Ammunition:** one rocket per full charge bar; the bar refills in about 38 seconds, faster near a [Supply Wagon](supply-wagon.md).
- **[Limber](../commands/limber.md)** (5 seconds) packs it up to move at speed 3; **[Unlimber](../commands/unlimber.md)** sets it up again. It can't fire while limbered.
- Set up, arrows do it only a quarter of their damage.

## Stark gegen <!-- #strong-against -->

- **Packed formations**: one rocket can wreck a whole block of men.
- **Heavily armoured targets**: the [Archangel](michael.md), giants, elephants and the [Undead Legion](undead-legion.md) take the full damage.
- **Buildings**: 580 structure to the building it strikes.

## Schwach gegen <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow, and it can't shoot inside 25 m or run while set up.
- **Slow fire**: one rocket every 38 seconds.
- **Your own troops** near the target.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Sappeur](sapper.md) (das Gerät wird an Ort und Stelle wie ein Gebäude errichtet und rollt dann los)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Raketentechnik](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Verhören](../commands/interrogate.md)
- [Aufprotzen](../commands/limber.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Rakete abfeuern](../commands/fire-rocket.md)
- [Halt](../commands/halt.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Abprotzen](../commands/unlimber.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Limber](../commands/limber.md) it to move and [Unlimber](../commands/unlimber.md) it to shoot; plan where it will stand.
- Fire into enemy formations before your troops close in, never into a melee.
- Guard it closely: it can't escape once set up.
