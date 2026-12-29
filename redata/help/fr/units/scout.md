---
title: Éclaireur
order: 10
translation-of: c84d3aff72b0
---

# Éclaireur

<!-- gen:icon -->
![Éclaireur](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 5 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 4 toutes les 2 s |
| Vitesse | 8 |
| Champ de vision | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The scout explores. It is fast (speed 8) and sees 100 m (sight 20), the farthest of any foot or horse unit, but has only 50 hit points and a 4-point blow. Train it at the [Trading Post](../buildings/trading-post.md) for 60 food. It can climb mountain slopes that other units can't.

## Capacités <!-- #abilities -->

- **[Reconnoitre](../commands/recon.md):** the scout explores on its own, heading for the enemy's least explored base. When an enemy tower, fort, gatehouse, Manor-type building, archer or light horseman first sees it, it backs off 100 m and tries another way, and it avoids places where it was scared. Below half health it goes home to heal if you have a Supply Wagon or Monastery.
- **[Stop Exploring](../commands/stop-recon.md)** hands it back to you.
- **Warnings:** when it is not exploring on its own, it sounds the alarm whenever it sees an enemy soldier. It can't see through a spy's disguise.
- **[Telescope](../upgrades/telescope.md):** after this research (100 gold at the [Observatory](../buildings/observatory.md)) a scout that stands still raises its telescope and sees twice as far, 200 m.

## Fort contre <!-- #strong-against -->

- Nothing in a fight.

## Faible contre <!-- #weak-against -->

- **Everything.** Light cavalry rates scouts as an ideal target and is faster.
- **Towers**, which outrange its 50 hit points.
- The [Archangel](michael.md) and similar demons make idle scouts flee.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Comptoir](../buildings/trading-post.md)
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
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Partir en reconnaissance](../commands/recon.md)
- [Arrêter la reconnaissance](../commands/stop-recon.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Send it off with [Reconnoitre](../commands/recon.md) early on to find where the enemy builds.
- With the Telescope, park scouts on hilltops near the enemy's approach as a cheap watch post.
- Leave one standing near your border to warn you of attacks.
