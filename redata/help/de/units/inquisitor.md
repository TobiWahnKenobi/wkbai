---
title: Inquisitor
order: 10
translation-of: baeb7710b483
---

# Inquisitor

<!-- gen:icon -->
![Inquisitor](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 50 Gold |
| Nahrungsverbrauch | 6 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Fernkampfangriff | 30 alle 5 s, Reichweite 70 m |
| Schaden an Gebäuden | 25 pro Geschoss |
| Tempo | 4 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The inquisitor is the Imperial witch hunter from the [Cathedral](../buildings/cathedral-stone.md). He burns heretics, exorcises and banishes demons, and throws holy fire at enemies from 70 m. He has 100 hit points, armour 5 at the front and arrow armour.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kathedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Statue des Erzengels](../buildings/michael-statue.md) oder Bau: [Observatorium](../buildings/observatory.md)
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
- [Einen Ketzer verbrennen](../commands/burn-heretic.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Dämon verbannen](../commands/banish.md)
- [Verhören](../commands/interrogate.md)
- [Heilige Flamme](../commands/holy-fire.md)
- [Beten](../commands/pray-at-church.md)
- [Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)
- [Munition auffüllen](../commands/resupply.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

His powers use his own charge bar of 90, which fills by itself at about 1 point a second. Supply Wagons do not fill it.

- **[Holy Flame](../commands/holy-fire.md):** 15 charge a shot, so 6 shots from full. About one shot every 5 s, range 70 m, a clear line of sight needed. 30 damage and 25 structure damage; units within 8 m of the hit take a tenth. **Against demons it does double damage.**
- **[Exorcise Demons](../commands/exorcism.md):** 15 charge, 70 m, on a demon only. 200 damage, shared among the demons of that player within 10 m of the target: a lone demon takes all 200.
- **[Banish Demon](../commands/banish.md):** 50 m, needs at least 20 charge. It costs 1 charge for every 17 hit points the demon has left; if you have enough, the demon is sent back to its owner's palace.
- **[Burn a Heretic](../commands/burn-heretic.md):** walks up to a peasant preaching heresy and burns him.
- **[Pray](../commands/pray-at-church.md)** at a Church (piety 4: worshippers bring back more) and **[Pray for Righteousness](../commands/pray-for-righteousness.md)** at a Cathedral, which fills the pool for the [Bishop](bishop.md)'s acts of God, about 0.9 a second per inquisitor.

Demons are the Gibbering Horde, Succubus, High Priestess, Arch Druid, Spider Demon, DeathWyrm, Fomorian Beast, the elementals, the Behemoth and Abaddon.

## Stark gegen <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Pagan magic users and monsters.** Holy flame does 58 to an [Arch Druid](arch-druid.md) or a Spider Demon, 55 to a [Succubus](succubus.md) or a [High Priestess](high-priestess.md), 35 even to a Behemoth or Abaddon. An exorcism does up to 200.
- **Archers**: his arrow armour means an arrow does him nothing from the front. The game rates him well against archers and siege engines.

## Schwach gegen <!-- #weak-against -->

- **Ordinary soldiers.** Against a knight his holy flame does only 18, and he has 100 hit points: a knight does him 24 a blow, a bullet 15.
- **Running dry**: 6 shots, then about 15 s for each new one.

## Tipps <!-- #tips -->

- Send inquisitors after enemy succubi, druids, priestesses and monsters; that is where they pay.
- Save an exorcism for the biggest demon, or for a tight group of them.
- Keep heavy infantry in front of him; he cannot hold a line.
