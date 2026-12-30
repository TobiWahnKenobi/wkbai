---
title: Torre d'assedio
order: 10
translation-of: 1217eb9dc5ba
---

# Torre d'assedio

<!-- gen:icon -->
![Torre d'assedio](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 30 s |
| Consumo di cibo | 1 |
| Punti vita | 600 |
| Armatura | 5 (fronte 15, fianchi 15, retro 15) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 3,5 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The siege tower carries foot soldiers over a wall. A [Sapper](sapper.md) builds it in 30 seconds. It has 600 hit points, armour 15 on every side while closed, and takes only a quarter of an arrow's damage.

## Abilità <!-- #abilities -->

- **[Siege Tower Dock With Wall](../commands/siege-tower-dock-with-wall.md):** point at a Stockade or stone wall section. The tower drives up to it, opens and faces the wall. If another tower already uses that section, it picks the nearest free one within 25 m.
- **While open** it can't move and its armour drops to 5 on every side.
- **[Scale Siege Tower](../commands/scale-siege-tower.md):** your foot soldiers climb the open tower one after another and come down about 10 m beyond it, on the far side of the wall. Archers, gunners, spearmen, pikemen and spearwomen, mercenaries, barbarians, sappers and scouts can climb; horsemen can't. Only the tower's owner's troops can use it.
- **[Close Siege Tower](../commands/close-siege-tower.md)** shuts it so it can move again.

## Forte contro <!-- #strong-against -->

- **Walls**: it gets troops past a wall without breaking it.

## Debole contro <!-- #weak-against -->

- **Any attack while it is open** (armour 5).
- **Heavy siege**: trebuchet stones, rockets and mines.
- It has no real attack of its own (5 a blow).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Accostare la torre d'assedio al muro](../commands/siege-tower-dock-with-wall.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Chiudere la torre d'assedio](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Clear the wall's defenders with missile troops before you send men over.
- Send the climbers in a stream and have them meet up beyond the wall before they fight.
- [Close Siege Tower](../commands/close-siege-tower.md) as soon as the troops are across, to restore its armour.
