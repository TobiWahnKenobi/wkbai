---
title: Cogue
order: 10
translation-of: 11258b803fbc
---

# Cogue

<!-- gen:icon -->
![Cogue](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 25 nourriture, 150 bois, 10 or |
| Consommation de nourriture | 1 |
| Points de vie | 700 |
| Armure | 5 (avant 25, côtés 10, arrière 5) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Vitesse | 6 |
| Champ de vision | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The cog is the transport ship: it carries troops, carts and engines across water, and can run goods between docks. It has 700 hit points and armour 25 at the bow, 10 at the sides and 5 at the stern, and no weapon. It costs 25 food, 150 wood and 10 gold at the [Dock](../buildings/dock-wood.md).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Port](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Halte](../commands/halt.md)
- [Livrer les ressources (cogue, port de destination)](../commands/cog-set-up-drop-off-dock.md)
- [Réparer (au port)](../commands/docking.md)
- [Embarquer la prochaine unité sélectionnée](../commands/pick-up-passenger.md)
- [Débarquer](../commands/unload-passengers.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Passengers.** It holds 40: a soldier or a rider counts 1, a cart 3, a battering ram, a bombard or an explosive cart 5. Other ships, the Archangel and Abaddon cannot board.
  - **[Board Vessel](../commands/board-vessel.md)** (on the unit) or **[Embark Next unit Selected](../commands/pick-up-passenger.md)** (on the cog): units board from within 6 m; the cog waits for boarders up to 40 m away.
  - **[Disembark](../commands/unload-passengers.md):** each passenger is set on the nearest land. The cog must lie next to land troops can walk on.
  - **Sinking.** If the cog sinks at sea, everyone aboard drowns; near the shore they are put ashore.
- **[Deliver Resources (Cog Set Up Drop Off Dock)](../commands/cog-set-up-drop-off-dock.md):** a sea supply route. The cog waits at your dock until it holds 50 goods or more, loads up to 500, sails them to the dock's overseas depot (or your nearest dock with a road to the palace), and repeats.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Fort contre <!-- #strong-against -->

- Nothing: it has no attack.

## Faible contre <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Warships.** A [Galleass](bombard-boat.md) ball does 25 to its bow and 40 to its side; a [Fire Boat](fire-boat.md) does 20 an arrow to its side, three arrows every 2 s.
- **Explosive carts on board**: if one explodes, the cog is destroyed.

## Conseils <!-- #tips -->

- Clear the water with warships before you send a loaded cog.
- Turn its bow to the enemy: armour 25 at the front against 10 at the sides.
- Land troops where the shore is flat and open, or they cannot get off.
