---
title: Brulote
order: 10
translation-of: 7a6e6c8c6365
---

# Brulote

<!-- gen:icon -->
![Brulote](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 200 madera |
| Consumo de comida | 2 |
| Puntos de vida | 70 |
| Armadura | 10 (frente 1, costados 1, retaguardia 1) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 30 cada 2 s, alcance 35 m |
| Daño a edificios | 5 por proyectil |
| Velocidad | 10 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The fire boat is a fast (speed 10) but flimsy ship, 70 hit points and armour 1, that showers ships and the shore with burning arrows: three every 2 seconds, 30 damage each. It costs 100 food and 200 wood at the [Dock](../buildings/dock-wood.md).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Puerto](../buildings/dock-wood.md)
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
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Salva de flechas incendiarias](../commands/arrow-boat-attack.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Reparar (en el puerto)](../commands/docking.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** every 2 s it shoots 3 burning arrows at enemies within 35 m: 30 damage and 5 structure damage each. They are not ordinary arrows, so arrow armour does not help against them. They do not set buildings on fire, but they can set off an [Explosive Cart](explosive-cart.md).
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Ships at close range.** 22 an arrow to a [Corsair](arrow-boat.md), 20 to a [Cog](cog.md)'s side, 8 even to a [Galleass](bombard-boat.md), three arrows every 2 s.
- **Troops on the shore**, including siege engines and clerics with arrow armour: 18 to a knight's front, 25 to a mangonel's.

## Débil contra <!-- #weak-against -->

- **Corsairs.** One volley of three bolts (25 each) sinks it.
- **Anything that shoots back**: 70 hit points last two Galleass balls or five arrows.
- **Range**: at 35 m it has to get close.

## Consejos <!-- #tips -->

- Send several at once: they burn fast and die fast.
- Use their speed to close on Galleasses and Cogs, and keep away from Corsairs.
