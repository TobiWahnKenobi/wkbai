---
title: Corsaire
order: 10
translation-of: 84496ca1d322
---

# Corsaire

<!-- gen:icon -->
![Corsaire](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 400 bois |
| Consommation de nourriture | 3 |
| Points de vie | 300 |
| Armure | 10 (avant 8, côtés 8, arrière 8) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 26 toutes les 4 s, portée 70 m |
| Vitesse | 8 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Corsair is a warship full of archers: 300 hit points, armour 8 on every side and volleys of three bolts, each for 26. It costs 100 food and 400 wood at the [Dock](../buildings/dock-wood.md). It never runs out of bolts.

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
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Salve de flèches enflammées](../commands/arrow-boat-attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Réparer (au port)](../commands/docking.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** left to itself, it shoots 3 bolts every 4 s at up to the 3 nearest enemy units within 70 m. Given a target, it puts all 3 bolts into it every 5 s.
- Its bolts count as arrows: anything with arrow armour takes only a quarter.
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Fire Boats.** Three bolts do 25 each to a Fire Boat's 70 hit points: one volley sinks it.
- **Troops on the shore.** 24 a bolt to an archer, 14 to a knight, three bolts at a time.
- **Cogs from the side** (16 a bolt) and anything without armour.

## Faible contre <!-- #weak-against -->

- **[Galleasses](bombard-boat.md)**: armour 22 lets only 4 of each bolt through, while each Galleass ball does 42.
- **Siege engines and clerics on the shore**, with their arrow armour.
- **Massed Fire Boats** if it cannot sink them first: each one does 22 an arrow, three arrows every 2 s.

## Conseils <!-- #tips -->

- Clear enemy ships and shore troops before your cogs land.
- Hunt Fire Boats with it; leave Galleasses to your own Galleasses.
- Send it home to the dock to repair between fights.
