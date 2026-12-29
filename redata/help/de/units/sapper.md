---
title: Sappeur
order: 10
translation-of: 873e65f8e7b7
---

# Sappeur

<!-- gen:icon -->
![Sappeur](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 150 Nahrung, 25 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Schaden an Gebäuden | 20 pro Schlag |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The sapper is the army's engineer. It puts up siege engines ([Battering Rams](battering-ram.md), [Siege Towers](siege-tower.md), [Trebuchets](trebuchet.md), [Rocket Launchers](rocket-launcher.md)), wooden [Palings](../buildings/palings.md), [Training Dummies](../buildings/training-dummy.md) and explosive mines, and repairs engines in the field. It costs 150 food and 25 gold at the [Armoury](../buildings/armoury-stone.md) and has 100 hit points; its own blows do 20 structural damage to buildings.

## Fähigkeiten <!-- #abilities -->

- **Explosive mine:** after the [Explosive Mine](../upgrades/explosive-mine.md) research (100 gold at the Armoury) each sapper can plant one [mine](../buildings/explosive-mine.md), free and in half a second. Planting a new one removes its old one, and the mine goes when the sapper dies.
- **[Explosive Mine](../commands/detonate-mine.md) (detonate):** the sapper lights a fuse that runs to the mine. The blast hits every unit and building within 30 m, of any side, for up to 480 hit points and 300 structure at the centre, less farther out. The sapper can then plant another.
- **[Defuse](../commands/defuse-mine.md):** 5 seconds next to any mine remove it.
- **[Repair (Character)](../commands/repair-character.md):** mends siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Repair (Sapper)](../commands/sapper-repair.md):** speeds up building your Palings.
- **Palings** (20 wood, 5 seconds to build) are a fence no unit can cross. Your archers don't skirmish away from enemies when Palings stand in front of them.

## Stark gegen <!-- #strong-against -->

- **Walls and buildings**, through the engines it builds and its mines.
- **Packed troops** that walk over a mine.

## Schwach gegen <!-- #weak-against -->

- **Any soldier**: it has 100 hit points and armour 5.
- **Your own troops** near its mine: the blast spares no one.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Sprengmine](../buildings/explosive-mine.md), [Übungspuppe](../buildings/training-dummy.md), [Pfahlzaun](../buildings/palings.md), [Rammbock](battering-ram.md), [Belagerungsturm](siege-tower.md), [Tribok](trebuchet.md), [Raketenwerfer](rocket-launcher.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Sprengmine](../commands/detonate-mine.md)
- [Entschärfen](../commands/defuse-mine.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Reparieren (Einheit)](../commands/repair-character.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Bauen](../commands/build.md)
- [Karren nehmen](../commands/take-cart.md)
- [Reparieren (Sappeur)](../commands/sapper-repair.md)
- [Gebäude fertigstellen](../commands/finish-building.md)
- [Mauer fertigstellen](../commands/finish-wall.md)
- [Mauer reparieren](../commands/repair-wall.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Take sappers with the army: the siege engines are built on the spot, close to the walls you want to break.
- Plant a mine in a gateway or a narrow pass, pull your men back past 30 m, and detonate when the enemy is on it.
- Ring your archers with Palings so cavalry can't reach them.
