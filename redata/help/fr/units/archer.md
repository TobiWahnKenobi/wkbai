---
title: Archer
order: 10
translation-of: 45c589690648
---

# Archer

<!-- gen:icon -->
![Archer](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture, 20 bois |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 6 (avant 2, côtés 1, arrière 0) |
| Attaque au corps à corps | 15 toutes les 1,5 s |
| Attaque à distance | 15 toutes les 3,2 s, portée 70 m |
| Vitesse | 5,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The archer is the basic missile soldier: 60 food and 20 wood at the [Barracks](../buildings/barracks-stone.md), no research needed. It shoots 15-point arrows every 3.2 seconds out to 70 m, but has only 50 hit points and armour 2 at the front, 0 at the rear.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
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
- [Capturer](../commands/capture.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Flèche enflammée](../commands/fire-arrow.md)
- [Manger des charognes](../commands/eat-carrion.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Fire Arrow](../commands/fire-arrow.md):** 15 damage, about one arrow every 3.2 s, range 70 m. When it cannot see its target directly it lobs the arrow over walls and hills, less accurately.
- **Ammunition:** 6 arrows. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One arrow takes about 14 s to come back on its own.
- **Flaming arrows.** After [Flaming Arrow](../upgrades/flaming-arrow.md) (at the [Guildhall](../buildings/guildhall-stone.md)), archers shoot burning arrows by themselves at buildings, ships and explosive carts. A burning arrow uses two arrows' worth of ammunition. A building it hits may catch fire, depending on its fire proofing, and fire spreads to buildings within 25 m.
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 30 m from approaching enemies, shooting as it goes.
- **[Take Cart](../commands/take-cart.md)** and **[Eat Carrion](../commands/eat-carrion.md)** (a hurt archer can eat mutton).

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Unarmoured troops.** An arrow does 14 to a peasant or a javelin rider, 13 to an archer or a gunner, 13 to a mounted huntress.
- **Gunners**: the game rates archers better against gunners than the other way round, and archers can shoot over cover, which gunners cannot.
- **Cavalry from the side or behind**: 10 into a knight's flank, 14 into its rear, against 3 at the front.

## Faible contre <!-- #weak-against -->

- **Armour from the front.** A knight's front takes 3, a [Man-at-Arms](pikeman.md) 3, an [Imperial Pikeman](man-at-arms.md) 1.
- **Anything with arrow armour.** Siege engines, clerics, supply wagons, elementals, the Behemoth, Abaddon and the Archangel take only a quarter of an arrow's damage: against a mangonel's front that is nothing.
- **Heavy cavalry.** A knight kills an archer in two blows (27 each); every kind of heavy cavalry is rated well against archers.

## Conseils <!-- #tips -->

- Put archers behind spearmen or pikemen and let them shoot over the line.
- Aim at flanks and rears; from the front, armoured troops barely notice arrows.
- Keep a Supply Wagon near them in long fights; 6 arrows run out fast.
- Use gunners or engines, not archers, against siege weapons.
