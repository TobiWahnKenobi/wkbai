---
title: Ariete
order: 10
translation-of: 85e87f687029
---

# Ariete

<!-- gen:icon -->
![Ariete](game:interface/icons/characters/unaligned_battering_ram.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Battering Ram
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 40 s |
| Consumo de comida | 2 |
| Puntos de vida | 150 |
| Armadura | 5 (frente 15, costados 15, retaguardia 15) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Daño a edificios | 40 por golpe |
| Velocidad | 3,5 |
| Campo de visión | 2 (10 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The battering ram breaks gates and walls. A [Sapper](sapper.md) builds it on the spot for 200 wood; it needs no crew. It has 150 hit points, armour 15 on every side and arrow armour, and does 40 damage to buildings with every blow, every 2 seconds, from up to 10 m away. It is slow (speed 3.5) and cannot climb slopes steeper than 30°.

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
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Battering:** 40 structure damage a blow. Against soldiers it does only 15.
- **Arrow armour:** arrows and javelins do only a quarter of their damage, which against armour 15 is nothing.
- It can be carried in a [Cog](cog.md); it takes the room of 5 soldiers.

## Fuerte contra <!-- #strong-against -->

- **Gates, walls and buildings.** That is all it is for.
- **Archers and javelins**: they cannot hurt it at all.

## Débil contra <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Any soldier who reaches it.** A knight does 14 a blow, a [Man-at-Arms](pikeman.md) 20, an [Imperial Pikeman](man-at-arms.md) 23, and it has only 150 hit points. Every soldier is rated as good against it.
- **Gunners** (5 a bullet) and siege engines.

## Consejos <!-- #tips -->

- Escort it: it cannot defend itself against soldiers.
- Shoot the archers off the wall first; they cannot hurt the ram, but they will hurt its escort.
- Against a ram, send any melee troops out of the gate: even militia wear it down.
