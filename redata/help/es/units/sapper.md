---
title: Zapador
order: 10
translation-of: 873e65f8e7b7
---

# Zapador

<!-- gen:icon -->
![Zapador](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 150 comida, 25 oro |
| Consumo de comida | 1 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Daño a edificios | 20 por golpe |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The sapper is the army's engineer. It puts up siege engines ([Battering Rams](battering-ram.md), [Siege Towers](siege-tower.md), [Trebuchets](trebuchet.md), [Rocket Launchers](rocket-launcher.md)), wooden [Palings](../buildings/palings.md), [Training Dummies](../buildings/training-dummy.md) and explosive mines, and repairs engines in the field. It costs 150 food and 25 gold at the [Armoury](../buildings/armoury-stone.md) and has 100 hit points; its own blows do 20 structural damage to buildings.

## Habilidades <!-- #abilities -->

- **Explosive mine:** after the [Explosive Mine](../upgrades/explosive-mine.md) research (100 gold at the Armoury) each sapper can plant one [mine](../buildings/explosive-mine.md), free and in half a second. Planting a new one removes its old one, and the mine goes when the sapper dies.
- **[Explosive Mine](../commands/detonate-mine.md) (detonate):** the sapper lights a fuse that runs to the mine. The blast hits every unit and building within 30 m, of any side, for up to 480 hit points and 300 structure at the centre, less farther out. The sapper can then plant another.
- **[Defuse](../commands/defuse-mine.md):** 5 seconds next to any mine remove it.
- **[Repair (Character)](../commands/repair-character.md):** mends siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Repair (Sapper)](../commands/sapper-repair.md):** speeds up building your Palings.
- **Palings** (20 wood, 5 seconds to build) are a fence no unit can cross. Your archers don't skirmish away from enemies when Palings stand in front of them.

## Fuerte contra <!-- #strong-against -->

- **Walls and buildings**, through the engines it builds and its mines.
- **Packed troops** that walk over a mine.

## Débil contra <!-- #weak-against -->

- **Any soldier**: it has 100 hit points and armour 5.
- **Your own troops** near its mine: the blast spares no one.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construye:** [Mina explosiva](../buildings/explosive-mine.md), [Muñeco de entrenamiento](../buildings/training-dummy.md), [Cerca de estacas](../buildings/palings.md), [Ariete](battering-ram.md), [Torre de asedio](siege-tower.md), [Trabuquete](trebuchet.md), [Lanzacohetes](rocket-launcher.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Mina explosiva](../commands/detonate-mine.md)
- [Desactivar](../commands/defuse-mine.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Reparar (unidad)](../commands/repair-character.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Construir](../commands/build.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Reparar (zapador)](../commands/sapper-repair.md)
- [Terminar el edificio](../commands/finish-building.md)
- [Terminar el muro](../commands/finish-wall.md)
- [Reparar el muro](../commands/repair-wall.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Take sappers with the army: the siege engines are built on the spot, close to the walls you want to break.
- Plant a mine in a gateway or a narrow pass, pull your men back past 30 m, and detonate when the enemy is on it.
- Ring your archers with Palings so cavalry can't reach them.
