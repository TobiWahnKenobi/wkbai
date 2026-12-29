---
title: Brûlot
order: 10
translation-of: 7a6e6c8c6365
---

# Brûlot

<!-- gen:icon -->
![Brûlot](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 200 bois |
| Consommation de nourriture | 2 |
| Points de vie | 70 |
| Armure | 10 (avant 1, côtés 1, arrière 1) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 30 toutes les 2 s, portée 35 m |
| Dégâts aux bâtiments | 5 par projectile |
| Vitesse | 10 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The fire boat is a fast (speed 10) but flimsy ship, 70 hit points and armour 1, that showers ships and the shore with burning arrows: three every 2 seconds, 30 damage each. It costs 100 food and 200 wood at the [Dock](../buildings/dock-wood.md).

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

- **[Flaming Arrow Salvo](../commands/arrow-boat-attack.md):** every 2 s it shoots 3 burning arrows at enemies within 35 m: 30 damage and 5 structure damage each. They are not ordinary arrows, so arrow armour does not help against them. They do not set buildings on fire, but they can set off an [Explosive Cart](explosive-cart.md).
- **[Repair (Docking)](../commands/docking.md):** within 25 m of your dock it is repaired by 10 hit points a second, for 1 wood a second.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Ships at close range.** 22 an arrow to a [Corsair](arrow-boat.md), 20 to a [Cog](cog.md)'s side, 8 even to a [Galleass](bombard-boat.md), three arrows every 2 s.
- **Troops on the shore**, including siege engines and clerics with arrow armour: 18 to a knight's front, 25 to a mangonel's.

## Faible contre <!-- #weak-against -->

- **Corsairs.** One volley of three bolts (25 each) sinks it.
- **Anything that shoots back**: 70 hit points last two Galleass balls or five arrows.
- **Range**: at 35 m it has to get close.

## Conseils <!-- #tips -->

- Send several at once: they burn fast and die fast.
- Use their speed to close on Galleasses and Cogs, and keep away from Corsairs.
