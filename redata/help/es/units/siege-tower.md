---
title: Torre de asedio
order: 10
translation-of: 1217eb9dc5ba
---

# Torre de asedio

<!-- gen:icon -->
![Torre de asedio](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 30 s |
| Consumo de comida | 1 |
| Puntos de vida | 600 |
| Armadura | 5 (frente 15, costados 15, retaguardia 15) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Velocidad | 3,5 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The siege tower carries foot soldiers over a wall. A [Sapper](sapper.md) builds it in 30 seconds. It has 600 hit points, armour 15 on every side while closed, and takes only a quarter of an arrow's damage.

## Habilidades <!-- #abilities -->

- **[Siege Tower Dock With Wall](../commands/siege-tower-dock-with-wall.md):** point at a Stockade or stone wall section. The tower drives up to it, opens and faces the wall. If another tower already uses that section, it picks the nearest free one within 25 m.
- **While open** it can't move and its armour drops to 5 on every side.
- **[Scale Siege Tower](../commands/scale-siege-tower.md):** your foot soldiers climb the open tower one after another and come down about 10 m beyond it, on the far side of the wall. Archers, gunners, spearmen, pikemen and spearwomen, mercenaries, barbarians, sappers and scouts can climb; horsemen can't. Only the tower's owner's troops can use it.
- **[Close Siege Tower](../commands/close-siege-tower.md)** shuts it so it can move again.

## Fuerte contra <!-- #strong-against -->

- **Walls**: it gets troops past a wall without breaking it.

## Débil contra <!-- #weak-against -->

- **Any attack while it is open** (armour 5).
- **Heavy siege**: trebuchet stones, rockets and mines.
- It has no real attack of its own (5 a blow).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Arrimar la torre de asedio al muro](../commands/siege-tower-dock-with-wall.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Cerrar la torre de asedio](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Clear the wall's defenders with missile troops before you send men over.
- Send the climbers in a stream and have them meet up beyond the wall before they fight.
- [Close Siege Tower](../commands/close-siege-tower.md) as soon as the troops are across, to restore its armour.
