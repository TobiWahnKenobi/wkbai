---
title: Musketier
order: 10
translation-of: c1049df46942
---

# Musketier

<!-- gen:icon -->
![Musketier](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 15 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 50 |
| Rüstung | 6 (vorn 2, Seiten 1, hinten 0) |
| Nahkampfangriff | 15 alle 2 s |
| Fernkampfangriff | 20 alle 4,2 s, Reichweite 70 m |
| Schaden an Gebäuden | 1 pro Geschoss |
| Tempo | 5,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The gunner fires a musket for 20 damage about every 4 seconds, out to 70 m. It costs 100 food and 15 gold at the [Barracks](../buildings/barracks-stone.md) and needs [Bombard Upgrade](../upgrades/gunpowder.md), [Gunpowder](../upgrades/celestial-gunpowder.md) or a [University](../buildings/university.md). It is hidden once you take a pure path (Statue of the Archangel or Wickerman). It has 50 hit points and armour 2 at the front.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (Forschung)](../upgrades/gunpowder.md) oder [Schießpulver](../upgrades/celestial-gunpowder.md) oder Bau: [Universität](../buildings/university.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](../buildings/michael-statue.md) oder [Der Weidenmann](../buildings/wickerman.md).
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
- [Karren nehmen](../commands/take-cart.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Feuer (Kugel)](../commands/fire-bullet.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 20 damage, one shot every 3.4-5 s, range 70 m. It needs a clear line of sight: it does not fire over walls or hills.
- **Bullets go through arrow armour.** Siege engines, clerics and monsters that shrug off arrows take full damage from bullets.
- **Ammunition:** 16 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)).
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 40 m from approaching enemies.
- **[Take Cart](../commands/take-cart.md).**
- The [Bayonet](../upgrades/upgrade-to-bayonet.md) research turns every gunner into a [Gunner (with Bayonet)](gunner-bayonet.md).

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Siege engines and clerics.** 15 a bullet to a mangonel, a bombard or a bishop, where an arrow does nothing.
- **Light troops**: 18 to an archer, 19 to a peasant or a javelin rider.
- **Armour, better than arrows do**: 8 to a knight's or a [Man-at-Arms](pikeman.md)'s front, against 3 for an arrow.

## Schwach gegen <!-- #weak-against -->

- **Archers**: the game rates archers better against gunners than the other way round, and archers can shoot over cover while the gunner needs a clear view.
- **Heavy cavalry.** A knight does 27 a blow: two blows. Heavy cavalry is rated well against all missile troops.
- **The heaviest armour**: 2 to a [Warrior of the Sun](pagan-pikeman.md), 1 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md).

## Tipps <!-- #tips -->

- Gunners are fragile (50 hit points): keep them behind a line.
- Use them against what arrows cannot hurt: engines, clerics and arrow-armoured monsters.
- Give them open ground; behind a hedge or a crest they will not fire.
