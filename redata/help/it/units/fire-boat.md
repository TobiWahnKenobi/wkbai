---
title: Brulotto
order: 10
translation-of: 7a6e6c8c6365
---

# Brulotto

<!-- gen:icon -->
![Brulotto](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 200 legna |
| Consumo di cibo | 2 |
| Punti vita | 70 |
| Armatura | 10 (fronte 1, fianchi 1, retro 1) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 30 ogni 2 s, gittata 35 m |
| Danni agli edifici | 5 per proiettile |
| Velocità | 10 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The fire boat is a fast (speed 10) but flimsy ship, 70 hit points and armour 1, that showers ships and the shore with burning arrows: three every 2 seconds, 30 damage each. It costs 100 food and 200 wood at the [Dock](../buildings/dock-wood.md).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Porto](../buildings/dock-wood.md)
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
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Salva di frecce infuocate](../commands/arrow-boat-attack.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Riparare (in porto)](../commands/docking.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** every 2 s it shoots 3 burning arrows at enemies within 35 m: 30 damage and 5 structure damage each. They are not ordinary arrows, so arrow armour does not help against them. They do not set buildings on fire, but they can set off an [Explosive Cart](explosive-cart.md).
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Ships at close range.** 22 an arrow to a [Corsair](arrow-boat.md), 20 to a [Cog](cog.md)'s side, 8 even to a [Galleass](bombard-boat.md), three arrows every 2 s.
- **Troops on the shore**, including siege engines and clerics with arrow armour: 18 to a knight's front, 25 to a mangonel's.

## Debole contro <!-- #weak-against -->

- **Corsairs.** One volley of three bolts (25 each) sinks it.
- **Anything that shoots back**: 70 hit points last two Galleass balls or five arrows.
- **Range**: at 35 m it has to get close.

## Consigli <!-- #tips -->

- Send several at once: they burn fast and die fast.
- Use their speed to close on Galleasses and Cogs, and keep away from Corsairs.
