---
title: Lanzacohetes
order: 10
translation-of: a64f5d62baec
---

# Lanzacohetes

<!-- gen:icon -->
![Lanzacohetes](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 500 madera, 500 oro |
| Tiempo de construcción | 80 s |
| Consumo de comida | 2 |
| Puntos de vida | 400 |
| Armadura | 5 (frente 5, costados 5, retaguardia 5) |
| Ataque cuerpo a cuerpo | 20 cada 6 s |
| Campo de visión | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The rocket launcher fires rockets that ignore armour. A [Sapper](sapper.md) builds it for 500 wood and 500 gold in 80 seconds, after [Rocketry](../upgrades/rocketry.md). It has 400 hit points and armour 5, and comes out limbered: it must be unlimbered to fire, and can't move while unlimbered.

## Habilidades <!-- #abilities -->

- **[Fire Rocket](../commands/fire-rocket.md):** from 25 m out to 200 m. A rocket takes 150 hit points and 250 structure from everything within 10 m of where it hits, and 60 hit points and 80 structure from everything within 30 m. The unit or building it strikes takes another 150 and 250. Armour, research and arrow-proofing don't count, and it hits your own and allied units as well.
- **Ammunition:** one rocket per full charge bar; the bar refills in about 38 seconds, faster near a [Supply Wagon](supply-wagon.md).
- **[Limber](../commands/limber.md)** (5 seconds) packs it up to move at speed 3; **[Unlimber](../commands/unlimber.md)** sets it up again. It can't fire while limbered.
- Set up, arrows do it only a quarter of their damage.

## Fuerte contra <!-- #strong-against -->

- **Packed formations**: one rocket can wreck a whole block of men.
- **Heavily armoured targets**: the [Archangel](michael.md), giants, elephants and the [Undead Legion](undead-legion.md) take the full damage.
- **Buildings**: 580 structure to the building it strikes.

## Débil contra <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow, and it can't shoot inside 25 m or run while set up.
- **Slow fire**: one rocket every 38 seconds.
- **Your own troops** near the target.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Cohetes de guerra](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Interrogar](../commands/interrogate.md)
- [Enganchar](../commands/limber.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Disparar cohete](../commands/fire-rocket.md)
- [Alto](../commands/halt.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Emplazar](../commands/unlimber.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Limber](../commands/limber.md) it to move and [Unlimber](../commands/unlimber.md) it to shoot; plan where it will stand.
- Fire into enemy formations before your troops close in, never into a melee.
- Guard it closely: it can't escape once set up.
