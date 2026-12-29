---
title: Lance-fusées
order: 10
translation-of: a64f5d62baec
---

# Lance-fusées

<!-- gen:icon -->
![Lance-fusées](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 500 bois, 500 or |
| Durée de construction | 80 s |
| Consommation de nourriture | 2 |
| Points de vie | 400 |
| Armure | 5 (avant 5, côtés 5, arrière 5) |
| Attaque au corps à corps | 20 toutes les 6 s |
| Champ de vision | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The rocket launcher fires rockets that ignore armour. A [Sapper](sapper.md) builds it for 500 wood and 500 gold in 80 seconds, after [Rocketry](../upgrades/rocketry.md). It has 400 hit points and armour 5, and comes out limbered: it must be unlimbered to fire, and can't move while unlimbered.

## Capacités <!-- #abilities -->

- **[Fire Rocket](../commands/fire-rocket.md):** from 25 m out to 200 m. A rocket takes 150 hit points and 250 structure from everything within 10 m of where it hits, and 60 hit points and 80 structure from everything within 30 m. The unit or building it strikes takes another 150 and 250. Armour, research and arrow-proofing don't count, and it hits your own and allied units as well.
- **Ammunition:** one rocket per full charge bar; the bar refills in about 38 seconds, faster near a [Supply Wagon](supply-wagon.md).
- **[Limber](../commands/limber.md)** (5 seconds) packs it up to move at speed 3; **[Unlimber](../commands/unlimber.md)** sets it up again. It can't fire while limbered.
- Set up, arrows do it only a quarter of their damage.

## Fort contre <!-- #strong-against -->

- **Packed formations**: one rocket can wreck a whole block of men.
- **Heavily armoured targets**: the [Archangel](michael.md), giants, elephants and the [Undead Legion](undead-legion.md) take the full damage.
- **Buildings**: 580 structure to the building it strikes.

## Faible contre <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow, and it can't shoot inside 25 m or run while set up.
- **Slow fire**: one rocket every 38 seconds.
- **Your own troops** near the target.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Fusées de guerre](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Interroger](../commands/interrogate.md)
- [Atteler](../commands/limber.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tirer une fusée](../commands/fire-rocket.md)
- [Halte](../commands/halt.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Mettre en batterie](../commands/unlimber.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Limber](../commands/limber.md) it to move and [Unlimber](../commands/unlimber.md) it to shoot; plan where it will stand.
- Fire into enemy formations before your troops close in, never into a melee.
- Guard it closely: it can't escape once set up.
