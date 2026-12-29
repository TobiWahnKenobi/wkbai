---
title: Todeswurm
order: 10
translation-of: 17a0e17d8cab
---

# Todeswurm

<!-- gen:icon -->
![Todeswurm](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 400 Nahrung, 50 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 500 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 70 alle 5 s, Reichweite 60 m |
| Schaden an Gebäuden | 60 pro Geschoss |
| Tempo | 3,5 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The DeathWyrm is the Pagan war machine from the [Henge](../buildings/henge.md): 500 hit points and three ranged attacks, a stone that hits for 70 (60 to buildings), a poison cloud and a patch of slime. It costs 400 food and 50 gold. It is slow (speed 3.5), has armour 5 at the front and almost none behind, and does not fire on its own until you tell it to.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Steinkreis](../buildings/henge.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Todeswurm](../upgrades/infernal-engine.md) oder Bau: [Universität](../buildings/university.md) oder Bau: [Der Weidenmann](../buildings/wickerman.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](../buildings/church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Gallenstein spucken](../commands/spit-projectile.md)
- [Giftgalle verspritzen](../commands/poison-bile.md)
- [Schleim verspritzen](../commands/squirt-ichor.md)
- [Munition auffüllen](../commands/resupply.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

All three attacks reach 60 m and draw on a charge bar of 60 that starts empty and refills by itself at about 1 point a second.

- **[Spit Gallstone](../commands/spit-projectile.md):** 2 charge a shot. 70 damage and 60 structure damage, minus armour. Every unit within 8 m of the hit, yours included, takes a tenth of that.
- **[Squirt Poison Bile](../commands/poison-bile.md):** 30 charge. Every unit within 15 m of where it lands, of any side, loses 10 hit points every 3 s, 8 times (up to 80 in about 24 s).
- **[Squirt Slime](../commands/squirt-ichor.md):** 50 charge. A 15 m patch where everyone loses 2 hit points a second and slows to a crawl (speed 1) for about 31 s.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Everything at range.** 70 a stone: 58 against a knight, 55 against an [Imperial Pikeman](man-at-arms.md).
- **Blobs of troops.** Poison bile and slime hit whole formations, through armour, and the slime holds them in place for your other weapons.
- **Buildings**: 60 structure damage a stone.

## Schwach gegen <!-- #weak-against -->

- **Cavalry and fast troops.** Every kind of cavalry is rated very well against it; a knight does 24 a blow from the front and 28 from behind.
- **Archers and gunners**: it has no arrow armour, so an arrow does 10 and a bullet 15.
- **Your own troops in the way**: bile and slime hurt your units as much as the enemy's.

## Tipps <!-- #tips -->

- Keep it behind your line and order it to fire; it waits for orders.
- Slime a formation, then shoot it with stones while it crawls.
- Keep your own troops out of the bile and slime.
