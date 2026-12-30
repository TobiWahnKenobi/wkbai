---
title: Corsario
order: 10
translation-of: 84496ca1d322
---

# Corsario

<!-- gen:icon -->
![Corsario](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 400 madera |
| Consumo de comida | 3 |
| Puntos de vida | 300 |
| Armadura | 10 (frente 8, costados 8, retaguardia 8) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 26 cada 4 s, alcance 70 m |
| Velocidad | 8 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The Corsair is a warship full of archers: 300 hit points, armour 8 on every side and volleys of three bolts, each for 26. It costs 100 food and 400 wood at the [Dock](../buildings/dock-wood.md). It never runs out of bolts.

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

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** left to itself, it shoots 3 bolts every 4 s at up to the 3 nearest enemy units within 70 m. Given a target, it puts all 3 bolts into it every 5 s.
- Its bolts count as arrows: anything with arrow armour takes only a quarter.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Fire Boats.** Three bolts do 25 each to a Fire Boat's 70 hit points: one volley sinks it.
- **Troops on the shore.** 24 a bolt to an archer, 14 to a knight, three bolts at a time.
- **Cogs from the side** (16 a bolt) and anything without armour.

## Débil contra <!-- #weak-against -->

- **[Galleasses](bombard-boat.md)**: armour 22 lets only 4 of each bolt through, while each Galleass ball does 42.
- **Siege engines and clerics on the shore**, with their arrow armour.
- **Massed Fire Boats** if it cannot sink them first: each one does 22 an arrow, three arrows every 2 s.

## Consejos <!-- #tips -->

- Clear enemy ships and shore troops before your cogs land.
- Hunt Fire Boats with it; leave Galleasses to your own Galleasses.
- Send it home to the dock to repair between fights.
