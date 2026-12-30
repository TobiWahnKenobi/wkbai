---
title: Cocca
order: 10
translation-of: 11258b803fbc
---

# Cocca

<!-- gen:icon -->
![Cocca](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 25 cibo, 150 legna, 10 oro |
| Consumo di cibo | 1 |
| Punti vita | 700 |
| Armatura | 5 (fronte 25, fianchi 10, retro 5) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Velocità | 6 |
| Raggio visivo | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The cog is the transport ship: it carries troops, carts and engines across water, and can run goods between docks. It has 700 hit points and armour 25 at the bow, 10 at the sides and 5 at the stern, and no weapon. It costs 25 food, 150 wood and 10 gold at the [Dock](../buildings/dock-wood.md).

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
- [Consegnare risorse (cocca, porto di destinazione)](../commands/cog-set-up-drop-off-dock.md)
- [Riparare (in porto)](../commands/docking.md)
- [Imbarcare la prossima unità selezionata](../commands/pick-up-passenger.md)
- [Sbarcare](../commands/unload-passengers.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **Passengers.** It holds 40: a soldier or a rider counts 1, a cart 3, a battering ram, a bombard or an explosive cart 5. Other ships, the Archangel and Abaddon cannot board.
  - **[Board Vessel](../commands/board-vessel.md)** (on the unit) or **[Embark Next unit Selected](../commands/pick-up-passenger.md)** (on the cog): units board from within 6 m; the cog waits for boarders up to 40 m away.
  - **[Disembark](../commands/unload-passengers.md):** each passenger is set on the nearest land. The cog must lie next to land troops can walk on.
  - **Sinking.** If the cog sinks at sea, everyone aboard drowns; near the shore they are put ashore.
- **[Deliver Resources (Cog Set Up Drop Off Dock)](../commands/cog-set-up-drop-off-dock.md):** a sea supply route. The cog waits at your dock until it holds 50 goods or more, loads up to 500, sails them to the dock's overseas depot (or your nearest dock with a road to the palace), and repeats.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Forte contro <!-- #strong-against -->

- Nothing: it has no attack.

## Debole contro <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Warships.** A [Galleass](bombard-boat.md) ball does 25 to its bow and 40 to its side; a [Fire Boat](fire-boat.md) does 20 an arrow to its side, three arrows every 2 s.
- **Explosive carts on board**: if one explodes, the cog is destroyed.

## Consigli <!-- #tips -->

- Clear the water with warships before you send a loaded cog.
- Turn its bow to the enemy: armour 25 at the front against 10 at the sides.
- Land troops where the shore is flat and open, or they cannot get off.
