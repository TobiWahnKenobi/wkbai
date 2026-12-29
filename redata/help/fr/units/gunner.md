---
title: Mousquetaire
order: 10
translation-of: c1049df46942
---

# Mousquetaire

<!-- gen:icon -->
![Mousquetaire](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 15 or |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 6 (avant 2, côtés 1, arrière 0) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Attaque à distance | 20 toutes les 4,2 s, portée 70 m |
| Dégâts aux bâtiments | 1 par projectile |
| Vitesse | 5,5 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The gunner fires a musket for 20 damage about every 4 seconds, out to 70 m. It costs 100 food and 15 gold at the [Barracks](../buildings/barracks-stone.md) and needs [Bombard Upgrade](../upgrades/gunpowder.md), [Gunpowder](../upgrades/celestial-gunpowder.md) or a [University](../buildings/university.md). It is hidden once you take a pure path (Statue of the Archangel or Wickerman). It has 50 hit points and armour 2 at the front.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (recherche)](../upgrades/gunpowder.md) ou [Poudre à canon](../upgrades/celestial-gunpowder.md) ou construire : [Université](../buildings/university.md)
- Pas sur les voies pures : le bouton disparaît dès que vous construisez l'un de ces bâtiments : [Statue de l'Archange](../buildings/michael-statue.md) ou [L'Homme d'osier](../buildings/wickerman.md).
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
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Feu (balle)](../commands/fire-bullet.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 20 damage, one shot every 3.4-5 s, range 70 m. It needs a clear line of sight: it does not fire over walls or hills.
- **Bullets go through arrow armour.** Siege engines, clerics and monsters that shrug off arrows take full damage from bullets.
- **Ammunition:** 16 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)).
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 40 m from approaching enemies.
- **[Take Cart](../commands/take-cart.md).**
- The [Bayonet](../upgrades/upgrade-to-bayonet.md) research turns every gunner into a [Gunner (with Bayonet)](gunner-bayonet.md).

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Siege engines and clerics.** 15 a bullet to a mangonel, a bombard or a bishop, where an arrow does nothing.
- **Light troops**: 18 to an archer, 19 to a peasant or a javelin rider.
- **Armour, better than arrows do**: 8 to a knight's or a [Man-at-Arms](pikeman.md)'s front, against 3 for an arrow.

## Faible contre <!-- #weak-against -->

- **Archers**: the game rates archers better against gunners than the other way round, and archers can shoot over cover while the gunner needs a clear view.
- **Heavy cavalry.** A knight does 27 a blow: two blows. Heavy cavalry is rated well against all missile troops.
- **The heaviest armour**: 2 to a [Warrior of the Sun](pagan-pikeman.md), 1 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md).

## Conseils <!-- #tips -->

- Gunners are fragile (50 hit points): keep them behind a line.
- Use them against what arrows cannot hurt: engines, clerics and arrow-armoured monsters.
- Give them open ground; behind a hedge or a crest they will not fire.
