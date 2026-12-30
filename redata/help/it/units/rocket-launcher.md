---
title: Lanciarazzi
order: 10
translation-of: a64f5d62baec
---

# Lanciarazzi

<!-- gen:icon -->
![Lanciarazzi](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 500 legna, 500 oro |
| Tempo di costruzione | 80 s |
| Consumo di cibo | 2 |
| Punti vita | 400 |
| Armatura | 5 (fronte 5, fianchi 5, retro 5) |
| Attacco corpo a corpo | 20 ogni 6 s |
| Raggio visivo | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The rocket launcher fires rockets that ignore armour. A [Sapper](sapper.md) builds it for 500 wood and 500 gold in 80 seconds, after [Rocketry](../upgrades/rocketry.md). It has 400 hit points and armour 5, and comes out limbered: it must be unlimbered to fire, and can't move while unlimbered.

## Abilità <!-- #abilities -->

- **[Fire Rocket](../commands/fire-rocket.md):** from 25 m out to 200 m. A rocket takes 150 hit points and 250 structure from everything within 10 m of where it hits, and 60 hit points and 80 structure from everything within 30 m. The unit or building it strikes takes another 150 and 250. Armour, research and arrow-proofing don't count, and it hits your own and allied units as well.
- **Ammunition:** one rocket per full charge bar; the bar refills in about 38 seconds, faster near a [Supply Wagon](supply-wagon.md).
- **[Limber](../commands/limber.md)** (5 seconds) packs it up to move at speed 3; **[Unlimber](../commands/unlimber.md)** sets it up again. It can't fire while limbered.
- Set up, arrows do it only a quarter of their damage.

## Forte contro <!-- #strong-against -->

- **Packed formations**: one rocket can wreck a whole block of men.
- **Heavily armoured targets**: the [Archangel](michael.md), giants, elephants and the [Undead Legion](undead-legion.md) take the full damage.
- **Buildings**: 580 structure to the building it strikes.

## Debole contro <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow, and it can't shoot inside 25 m or run while set up.
- **Slow fire**: one rocket every 38 seconds.
- **Your own troops** near the target.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Razzi da guerra](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Interrogare](../commands/interrogate.md)
- [Agganciare](../commands/limber.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Lanciare un razzo](../commands/fire-rocket.md)
- [Alt](../commands/halt.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Piazzare](../commands/unlimber.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Limber](../commands/limber.md) it to move and [Unlimber](../commands/unlimber.md) it to shoot; plan where it will stand.
- Fire into enemy formations before your troops close in, never into a melee.
- Guard it closely: it can't escape once set up.
