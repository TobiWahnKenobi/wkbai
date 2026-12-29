---
title: Bombarde
order: 10
translation-of: b69d8490f0bb
---

# Bombarde

<!-- gen:icon -->
![Bombarde](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 100 bois, 50 or |
| Consommation de nourriture | 2 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,5, arrière 0,5) |
| Attaque à distance | 45 toutes les 10 s, portée 150 m |
| Dégâts aux bâtiments | 50 par projectile |
| Vitesse | 3,7 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The bombard is an early cannon: 45 damage (50 to buildings) every 10 seconds or so, from 20 m out to about 150 m. It needs [Bombard Upgrade](../upgrades/gunpowder.md) and is hidden once you take a pure path. It has only 100 hit points, armour 5 at the front and almost none behind, and starts on Hold Fire.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (recherche)](../upgrades/gunpowder.md)
- Pas sur les voies pures : le bouton disparaît dès que vous construisez l'un de ces bâtiments : [Statue de l'Archange](../buildings/michael-statue.md) ou [L'Homme d'osier](../buildings/wickerman.md).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Interroger](../commands/interrogate.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (bombarde)](../commands/fire-bombard.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Fire (Bombard)](../commands/fire-bombard.md):** 45 damage and 50 structure damage, one shot every 8-12 s. It picks targets by itself out to about 140 m and fires from up to 150 m. It cannot hit anything closer than 20 m. Every unit within 8 m of the hit, yours included, takes a tenth of the damage.
- **Ammunition:** 3 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One shot takes about 43 s to come back on its own.
- **[Hold Fire](../commands/hold-fire.md):** it starts with fire held; give it [Fire at Will](../commands/fire-at-will.md) or a target.
- **Arrow armour:** arrows and javelins do only a quarter of their damage. It cannot climb slopes steeper than 30°.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Towers, forts and buildings**: 50 structure a shot from outside their range.
- **Heavy targets.** A ball does 33 to a knight, 30 to an [Imperial Pikeman](man-at-arms.md) and still 20 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md), where arrows do nothing.
- **Archers**: their arrows do it nothing from the front.

## Faible contre <!-- #weak-against -->

- **Cavalry and anything that gets close.** Inside 20 m it cannot fire; a knight does 24 a blow and it has 100 hit points. Every kind of cavalry and infantry is rated well against it.
- **Gunners**: 15 a bullet.

## Conseils <!-- #tips -->

- Shell towers and forts from a safe distance.
- Bring a [Supply Wagon](supply-wagon.md): three shots go fast, and refilling alone is slow.
- Guard it with pikes or spears against cavalry.
