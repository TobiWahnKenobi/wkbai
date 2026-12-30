---
title: Zappatore
order: 10
translation-of: 873e65f8e7b7
---

# Zappatore

<!-- gen:icon -->
![Zappatore](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 150 cibo, 25 oro |
| Consumo di cibo | 1 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Danni agli edifici | 20 per colpo |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The sapper is the army's engineer. It puts up siege engines ([Battering Rams](battering-ram.md), [Siege Towers](siege-tower.md), [Trebuchets](trebuchet.md), [Rocket Launchers](rocket-launcher.md)), wooden [Palings](../buildings/palings.md), [Training Dummies](../buildings/training-dummy.md) and explosive mines, and repairs engines in the field. It costs 150 food and 25 gold at the [Armoury](../buildings/armoury-stone.md) and has 100 hit points; its own blows do 20 structural damage to buildings.

## Abilità <!-- #abilities -->

- **Explosive mine:** after the [Explosive Mine](../upgrades/explosive-mine.md) research (100 gold at the Armoury) each sapper can plant one [mine](../buildings/explosive-mine.md), free and in half a second. Planting a new one removes its old one, and the mine goes when the sapper dies.
- **[Explosive Mine](../commands/detonate-mine.md) (detonate):** the sapper lights a fuse that runs to the mine. The blast hits every unit and building within 30 m, of any side, for up to 480 hit points and 300 structure at the centre, less farther out. The sapper can then plant another.
- **[Defuse](../commands/defuse-mine.md):** 5 seconds next to any mine remove it.
- **[Repair (Character)](../commands/repair-character.md):** mends siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Repair (Sapper)](../commands/sapper-repair.md):** speeds up building your Palings.
- **Palings** (20 wood, 5 seconds to build) are a fence no unit can cross. Your archers don't skirmish away from enemies when Palings stand in front of them.

## Forte contro <!-- #strong-against -->

- **Walls and buildings**, through the engines it builds and its mines.
- **Packed troops** that walk over a mine.

## Debole contro <!-- #weak-against -->

- **Any soldier**: it has 100 hit points and armour 5.
- **Your own troops** near its mine: the blast spares no one.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruisce:** [Mina esplosiva](../buildings/explosive-mine.md), [Fantoccio da addestramento](../buildings/training-dummy.md), [Staccionata](../buildings/palings.md), [Ariete](battering-ram.md), [Torre d'assedio](siege-tower.md), [Trabucco](trebuchet.md), [Lanciarazzi](rocket-launcher.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Mina esplosiva](../commands/detonate-mine.md)
- [Disinnescare](../commands/defuse-mine.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Riparare (unità)](../commands/repair-character.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Costruire](../commands/build.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Riparare (zappatore)](../commands/sapper-repair.md)
- [Terminare l'edificio](../commands/finish-building.md)
- [Terminare il muro](../commands/finish-wall.md)
- [Riparare il muro](../commands/repair-wall.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Take sappers with the army: the siege engines are built on the spot, close to the walls you want to break.
- Plant a mine in a gateway or a narrow pass, pull your men back past 30 m, and detonate when the enemy is on it.
- Ring your archers with Palings so cavalry can't reach them.
