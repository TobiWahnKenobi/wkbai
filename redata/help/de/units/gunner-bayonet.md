---
title: Musketier mit Bajonett
order: 10
translation-of: a1362943de18
---

# Musketier mit Bajonett

<!-- gen:icon -->
![Musketier mit Bajonett](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 15 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 80 |
| Rüstung | 6 (vorn 10, Seiten 5, hinten 2) |
| Nahkampfangriff | 35 alle 3 s |
| Schaden an Gebäuden | 1 pro Geschoss |
| Tempo | 4,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

After the [Bayonet](../upgrades/upgrade-to-bayonet.md) research (at the [Scriptorium](../buildings/scriptorium.md) or the [University](../buildings/university.md), 180 s), every [Gunner](gunner.md) becomes a gunner with a bayonet. It shoots like a gunner but has 80 hit points instead of 50 and armour 5 at the front. With the bayonet fixed it becomes heavy infantry: it cannot shoot, but fights hand to hand with a 35-point blow every 3 seconds and armour 10 at the front.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
- **Entsteht aus:** [Musketier](gunner.md), [Bajonett](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Bajonett](../upgrades/upgrade-to-bayonet.md)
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
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Besetzen](../commands/garrison.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Bajonett abnehmen](../commands/convert-to-gunner.md)
- [Üben](../commands/train.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Feuer (Kugel)](../commands/fire-bullet.md)
- [Bajonett aufpflanzen](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **Musket (bayonet off):** [Fire (Bullet)](../commands/fire-bullet.md), 20 damage about every 4 s, range 70 m, 16 shots, a clear line of sight needed. Bullets go through arrow armour.
- **[Convert to Bayonet](../commands/convert-to-bayonet.md):** fixes the bayonet. It now fights as heavy infantry and can no longer fire.
- **[Convert to Gunner](../commands/convert-to-gunner.md):** takes the bayonet off again to shoot.
- Each change takes as long as the soldier's loading animation.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Heavy cavalry, with the bayonet fixed.** 23 a blow to a knight's front, and a knight does it only 19 back. The game rates it well against heavy cavalry, and heavy cavalry that hits it in formation from the front breaks off.
- **Siege engines and clerics, with the musket**, as the plain gunner: 15 a bullet where arrows do nothing.

## Schwach gegen <!-- #weak-against -->

- **Missiles, with the bayonet fixed.** It can no longer shoot back; the game rates archers and mounted archers well against it.
- **Light cavalry**: javelin riders and mounted archers keep their distance.
- **Real heavy infantry in a long melee**: a [Man-at-Arms](pikeman.md) does it 25 a blow.

## Tipps <!-- #tips -->

- Shoot while the enemy approaches, and fix bayonets when cavalry closes in instead of letting the gunners be ridden down.
- Take bayonets off again once the cavalry is gone: a gunner's bullets are worth more than its blade.
