---
title: Corsaro
order: 10
translation-of: 84496ca1d322
---

# Corsaro

<!-- gen:icon -->
![Corsaro](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 400 legna |
| Consumo di cibo | 3 |
| Punti vita | 300 |
| Armatura | 10 (fronte 8, fianchi 8, retro 8) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 26 ogni 4 s, gittata 70 m |
| Velocità | 8 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The Corsair is a warship full of archers: 300 hit points, armour 8 on every side and volleys of three bolts, each for 26. It costs 100 food and 400 wood at the [Dock](../buildings/dock-wood.md). It never runs out of bolts.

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

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** left to itself, it shoots 3 bolts every 4 s at up to the 3 nearest enemy units within 70 m. Given a target, it puts all 3 bolts into it every 5 s.
- Its bolts count as arrows: anything with arrow armour takes only a quarter.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Fire Boats.** Three bolts do 25 each to a Fire Boat's 70 hit points: one volley sinks it.
- **Troops on the shore.** 24 a bolt to an archer, 14 to a knight, three bolts at a time.
- **Cogs from the side** (16 a bolt) and anything without armour.

## Debole contro <!-- #weak-against -->

- **[Galleasses](bombard-boat.md)**: armour 22 lets only 4 of each bolt through, while each Galleass ball does 42.
- **Siege engines and clerics on the shore**, with their arrow armour.
- **Massed Fire Boats** if it cannot sink them first: each one does 22 an arrow, three arrows every 2 s.

## Consigli <!-- #tips -->

- Clear enemy ships and shore troops before your cogs land.
- Hunt Fire Boats with it; leave Galleasses to your own Galleasses.
- Send it home to the dock to repair between fights.
