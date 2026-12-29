---
title: Belagerungsturm
order: 10
translation-of: 1217eb9dc5ba
---

# Belagerungsturm

<!-- gen:icon -->
![Belagerungsturm](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 30 s |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 600 |
| Rüstung | 5 (vorn 15, Seiten 15, hinten 15) |
| Nahkampfangriff | 5 alle 2 s |
| Tempo | 3,5 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The siege tower carries foot soldiers over a wall. A [Sapper](sapper.md) builds it in 30 seconds. It has 600 hit points, armour 15 on every side while closed, and takes only a quarter of an arrow's damage.

## Fähigkeiten <!-- #abilities -->

- **[Siege Tower Dock With Wall](../commands/siege-tower-dock-with-wall.md):** point at a Stockade or stone wall section. The tower drives up to it, opens and faces the wall. If another tower already uses that section, it picks the nearest free one within 25 m.
- **While open** it can't move and its armour drops to 5 on every side.
- **[Scale Siege Tower](../commands/scale-siege-tower.md):** your foot soldiers climb the open tower one after another and come down about 10 m beyond it, on the far side of the wall. Archers, gunners, spearmen, pikemen and spearwomen, mercenaries, barbarians, sappers and scouts can climb; horsemen can't. Only the tower's owner's troops can use it.
- **[Close Siege Tower](../commands/close-siege-tower.md)** shuts it so it can move again.

## Stark gegen <!-- #strong-against -->

- **Walls**: it gets troops past a wall without breaking it.

## Schwach gegen <!-- #weak-against -->

- **Any attack while it is open** (armour 5).
- **Heavy siege**: trebuchet stones, rockets and mines.
- It has no real attack of its own (5 a blow).

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Sappeur](sapper.md) (das Gerät wird an Ort und Stelle wie ein Gebäude errichtet und rollt dann los)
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
- [Halt](../commands/halt.md)
- [Belagerungsturm an die Mauer stellen](../commands/siege-tower-dock-with-wall.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Belagerungsturm schließen](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Clear the wall's defenders with missile troops before you send men over.
- Send the climbers in a stream and have them meet up beyond the wall before they fight.
- [Close Siege Tower](../commands/close-siege-tower.md) as soon as the troops are across, to restore its armour.
