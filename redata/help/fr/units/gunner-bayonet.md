---
title: Mousquetaire à baïonnette
order: 10
translation-of: a1362943de18
---

# Mousquetaire à baïonnette

<!-- gen:icon -->
![Mousquetaire à baïonnette](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 15 or |
| Consommation de nourriture | 1 |
| Points de vie | 80 |
| Armure | 6 (avant 10, côtés 5, arrière 2) |
| Attaque au corps à corps | 35 toutes les 3 s |
| Dégâts aux bâtiments | 1 par projectile |
| Vitesse | 4,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

After the [Bayonet](../upgrades/upgrade-to-bayonet.md) research (at the [Scriptorium](../buildings/scriptorium.md) or the [University](../buildings/university.md), 180 s), every [Gunner](gunner.md) becomes a gunner with a bayonet. It shoots like a gunner but has 80 hit points instead of 50 and armour 5 at the front. With the bayonet fixed it becomes heavy infantry: it cannot shoot, but fights hand to hand with a 35-point blow every 3 seconds and armour 10 at the front.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
- **Provient de :** [Mousquetaire](gunner.md), [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Baïonnette](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Mettre en garnison](../commands/garrison.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [Retirer la baïonnette](../commands/convert-to-gunner.md)
- [S'entraîner](../commands/train.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Feu (balle)](../commands/fire-bullet.md)
- [Mettre la baïonnette](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Musket (bayonet off):** [Fire (Bullet)](../commands/fire-bullet.md), 20 damage about every 4 s, range 70 m, 16 shots, a clear line of sight needed. Bullets go through arrow armour.
- **[Convert to Bayonet](../commands/convert-to-bayonet.md):** fixes the bayonet. It now fights as heavy infantry and can no longer fire.
- **[Convert to Gunner](../commands/convert-to-gunner.md):** takes the bayonet off again to shoot.
- Each change takes as long as the soldier's loading animation.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Heavy cavalry, with the bayonet fixed.** 23 a blow to a knight's front, and a knight does it only 19 back. The game rates it well against heavy cavalry, and heavy cavalry that hits it in formation from the front breaks off.
- **Siege engines and clerics, with the musket**, as the plain gunner: 15 a bullet where arrows do nothing.

## Faible contre <!-- #weak-against -->

- **Missiles, with the bayonet fixed.** It can no longer shoot back; the game rates archers and mounted archers well against it.
- **Light cavalry**: javelin riders and mounted archers keep their distance.
- **Real heavy infantry in a long melee**: a [Man-at-Arms](pikeman.md) does it 25 a blow.

## Conseils <!-- #tips -->

- Shoot while the enemy approaches, and fix bayonets when cavalry closes in instead of letting the gunners be ridden down.
- Take bayonets off again once the cavalry is gone: a gunner's bullets are worth more than its blade.
