---
title: Lanceur de javelot
order: 10
translation-of: f811c36c6f5a
---

# Lanceur de javelot

<!-- gen:icon -->
![Lanceur de javelot](game:interface/icons/characters/unaligned_javelineer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Javelineer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 90 nourriture, 20 bois |
| Consommation de nourriture | 2 |
| Points de vie | 90 |
| Armure | 7 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 17 toutes les 2 s |
| Attaque à distance | 13 toutes les 4 s, portée 45 m |
| Vitesse | 13 |
| Champ de vision | 9 (45 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The javelineer is a fast mounted skirmisher, speed 13, the fastest regular unit. It throws 13-point javelins every 4 seconds out to 45 m. It has 90 hit points and almost no armour (1 at the front). It costs 90 food and 20 wood at the [Stables](../buildings/stables.md).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Écurie](../buildings/stables.md)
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
- [Prendre la charrette](../commands/take-cart.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tenir la position (formation)](../commands/hold-ground.md)
- [Harceler](../commands/skirmish-mode.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Lancer le javelot](../commands/fire-javelin.md)
- [Mettre en garnison](../commands/garrison.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Throw Javelin](../commands/fire-javelin.md):** 13 damage, one every 4 s, range 45 m. It lobs over cover when it cannot see the target.
- **Ammunition:** 10 javelins. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)).
- **[Skirmish](../commands/skirmish-mode.md):** keeps 27 m from approaching enemies.
- **[Take Cart](../commands/take-cart.md).**
- Javelins count as arrows: arrow armour stops three quarters of their damage.
- It runs away from [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) when idle.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Slow troops it can outrun.** The game rates it well against heavy infantry, heavy cavalry and siege engines: they cannot catch it, and it shoots their backs. A javelin does 12 to a [Man-at-Arms](pikeman.md)'s rear and to a knight's rear.
- **Peasants, archers and gunners**: 11-12 a javelin, and they cannot escape it.

## Faible contre <!-- #weak-against -->

- **Armour from the front**: 1 to a knight's or a pikeman's front.
- **Archers and gunners shooting back**: an arrow does it 14, a bullet 19.
- **Anything that catches it**: a knight does 28 a blow. Elementals are rated well against it.
- **Arrow-armoured targets** (engines, clerics, monsters): almost nothing.

## Conseils <!-- #tips -->

- Use its speed to harass archers, peasants and engines, then ride off before the spears arrive.
- Circle round to shoot at flanks and rears.
- Never charge it into a formed line.
