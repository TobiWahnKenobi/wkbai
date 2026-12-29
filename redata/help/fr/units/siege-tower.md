---
title: Tour de siège
order: 10
translation-of: 1217eb9dc5ba
---

# Tour de siège

<!-- gen:icon -->
![Tour de siège](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 30 s |
| Consommation de nourriture | 1 |
| Points de vie | 600 |
| Armure | 5 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Vitesse | 3,5 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The siege tower carries foot soldiers over a wall. A [Sapper](sapper.md) builds it in 30 seconds. It has 600 hit points, armour 15 on every side while closed, and takes only a quarter of an arrow's damage.

## Capacités <!-- #abilities -->

- **[Siege Tower Dock With Wall](../commands/siege-tower-dock-with-wall.md):** point at a Stockade or stone wall section. The tower drives up to it, opens and faces the wall. If another tower already uses that section, it picks the nearest free one within 25 m.
- **While open** it can't move and its armour drops to 5 on every side.
- **[Scale Siege Tower](../commands/scale-siege-tower.md):** your foot soldiers climb the open tower one after another and come down about 10 m beyond it, on the far side of the wall. Archers, gunners, spearmen, pikemen and spearwomen, mercenaries, barbarians, sappers and scouts can climb; horsemen can't. Only the tower's owner's troops can use it.
- **[Close Siege Tower](../commands/close-siege-tower.md)** shuts it so it can move again.

## Fort contre <!-- #strong-against -->

- **Walls**: it gets troops past a wall without breaking it.

## Faible contre <!-- #weak-against -->

- **Any attack while it is open** (armour 5).
- **Heavy siege**: trebuchet stones, rockets and mines.
- It has no real attack of its own (5 a blow).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Placer la tour de siège contre le mur](../commands/siege-tower-dock-with-wall.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Fermer la tour de siège](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Clear the wall's defenders with missile troops before you send men over.
- Send the climbers in a stream and have them meet up beyond the wall before they fight.
- [Close Siege Tower](../commands/close-siege-tower.md) as soon as the troops are across, to restore its armour.
