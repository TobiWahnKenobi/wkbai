---
title: Hohepriesterin
order: 10
translation-of: 777c3248eb31
---

# Hohepriesterin

<!-- gen:icon -->
![Hohepriesterin](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 50 Gold |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 10 alle 2 s |
| Tempo | 3,6 |
| Sichtweite | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The high priestess is the Pagan cleric from the [Sacred Grove](../buildings/temple.md). She builds the [Henge](../buildings/henge.md), turns enemy soldiers into gibbering hordes, curses the enemy, opens dark portals and can raise a ghost army. She is no fighter: 100 hit points and a 10-point blow.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Heiliger Hain](../buildings/temple.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](../buildings/church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Steinkreis](../buildings/henge.md)
- **Kann werden zu oder herbeirufen:** [Schnatternde Horde](gibbering-horde.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Bauen](../commands/build.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal erschaffen](../commands/dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Ungläubigen verbrennen](../commands/burn-unbeliever.md)
- [Reparieren (Hohepriesterin)](../commands/high-priestess-repair.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [In Schnatternde Horde verwandeln](../commands/summon-gibbering-horde.md)
- [Fluch](../commands/curse.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Geisterarmee](../commands/ghost-army.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

Her spells use a charge bar of 60 that starts empty and fills by itself at about 1 point a second, so about a minute from empty to full. Supply Wagons do not fill it. Spells reach 50 m.

- **[Build](../commands/build.md):** she builds the [Henge](../buildings/henge.md). [Repair (High Priestess)](../commands/high-priestess-repair.md) helps finish a Henge under construction, at 7.5 points a second; it does not repair a finished Henge.
- **[Polymorph to Gibbering Horde](../commands/summon-gibbering-horde.md):** a full bar (60), 60 m. The target enemy unit dies at once and a pack of [Gibbering Hordes](gibbering-horde.md) of yours appears in its place, one for every 10 hit points it had. It needs 3 free places in your population. It works on peasants, archers, spearmen, pikemen, knights, scouts, militia, monks and most other ordinary soldiers.
- **[Curse](../commands/curse.md):** 45 charge. The target and its 7 nearest comrades within 10 m do half damage for 30 s, and lose any Bless.
- **[Create Dark Portal](../commands/dark-portal.md):** 60 charge. A passage to one of your possessed peasants, open about 120 s or until units with 1200 hit points in all have gone through. Needs an [Arcanum](../buildings/arcanum.md).
- **[Ghost Army](../commands/ghost-army.md)** and **[Burn Unbeliever](../commands/burn-unbeliever.md)** (burns a peasant preaching heresy).
- **Arrow armour:** arrows and javelins do only a quarter of their damage.
- **Fizzle:** enemy spells aimed at units within 50 m of her fail.

## Stark gegen <!-- #strong-against -->

- **Big single units.** Polymorph kills a knight or a pikeman outright and gives you hordes for it: the bigger the victim, the more hordes.
- **Archers**: her arrow armour and front armour 5 mean an arrow does her nothing from the front.

## Schwach gegen <!-- #weak-against -->

- **Gunners and cavalry.** A bullet does 15, a knight 24 a blow: she dies quickly.
- **Enemy clerics.** A [Priest](priest.md), a [Bishop](bishop.md), a king piece, a church or a temple within 50 m of her target makes her spells fail, and the charge is lost. [Inquisitors](inquisitor.md) burn her with double damage and can exorcise her.

## Tipps <!-- #tips -->

- Train one early on the Pagan path: you need her for the Henge.
- Save a full bar for the enemy's best unit, a knight or a heavy pikeman.
- Keep her behind your line; she is slow (3.6) and easy to catch.
