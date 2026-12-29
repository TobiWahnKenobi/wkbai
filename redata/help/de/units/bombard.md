---
title: Bombarde
order: 10
translation-of: b69d8490f0bb
---

# Bombarde

<!-- gen:icon -->
![Bombarde](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 100 Holz, 50 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,5, hinten 0,5) |
| Fernkampfangriff | 45 alle 10 s, Reichweite 150 m |
| Schaden an Gebäuden | 50 pro Geschoss |
| Tempo | 3,7 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The bombard is an early cannon: 45 damage (50 to buildings) every 10 seconds or so, from 20 m out to about 150 m. It needs [Bombard Upgrade](../upgrades/gunpowder.md) and is hidden once you take a pure path. It has only 100 hit points, armour 5 at the front and almost none behind, and starts on Hold Fire.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (Forschung)](../upgrades/gunpowder.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](../buildings/michael-statue.md) oder [Der Weidenmann](../buildings/wickerman.md).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Verhören](../commands/interrogate.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Feuer (Bombarde)](../commands/fire-bombard.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Fire (Bombard)](../commands/fire-bombard.md):** 45 damage and 50 structure damage, one shot every 8-12 s. It picks targets by itself out to about 140 m and fires from up to 150 m. It cannot hit anything closer than 20 m. Every unit within 8 m of the hit, yours included, takes a tenth of the damage.
- **Ammunition:** 3 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One shot takes about 43 s to come back on its own.
- **[Hold Fire](../commands/hold-fire.md):** it starts with fire held; give it [Fire at Will](../commands/fire-at-will.md) or a target.
- **Arrow armour:** arrows and javelins do only a quarter of their damage. It cannot climb slopes steeper than 30°.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Towers, forts and buildings**: 50 structure a shot from outside their range.
- **Heavy targets.** A ball does 33 to a knight, 30 to an [Imperial Pikeman](man-at-arms.md) and still 20 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md), where arrows do nothing.
- **Archers**: their arrows do it nothing from the front.

## Schwach gegen <!-- #weak-against -->

- **Cavalry and anything that gets close.** Inside 20 m it cannot fire; a knight does 24 a blow and it has 100 hit points. Every kind of cavalry and infantry is rated well against it.
- **Gunners**: 15 a bullet.

## Tipps <!-- #tips -->

- Shell towers and forts from a safe distance.
- Bring a [Supply Wagon](supply-wagon.md): three shots go fast, and refilling alone is slow.
- Guard it with pikes or spears against cavalry.
