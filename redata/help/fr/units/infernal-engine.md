---
title: Ver de mort
order: 10
translation-of: 17a0e17d8cab
---

# Ver de mort

<!-- gen:icon -->
![Ver de mort](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 nourriture, 50 or |
| Consommation de nourriture | 2 |
| Points de vie | 500 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 70 toutes les 5 s, portée 60 m |
| Dégâts aux bâtiments | 60 par projectile |
| Vitesse | 3,5 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The DeathWyrm is the Pagan war machine from the [Henge](../buildings/henge.md): 500 hit points and three ranged attacks, a stone that hits for 70 (60 to buildings), a poison cloud and a patch of slime. It costs 400 food and 50 gold. It is slow (speed 3.5), has armour 5 at the front and almost none behind, and does not fire on its own until you tell it to.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cercle de pierres](../buildings/henge.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Ver de mort](../upgrades/infernal-engine.md) ou construire : [Université](../buildings/university.md) ou construire : [L'Homme d'osier](../buildings/wickerman.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Cracher un calcul biliaire](../commands/spit-projectile.md)
- [Cracher de la bile empoisonnée](../commands/poison-bile.md)
- [Projeter de la bave](../commands/squirt-ichor.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

All three attacks reach 60 m and draw on a charge bar of 60 that starts empty and refills by itself at about 1 point a second.

- **[Spit Gallstone](../commands/spit-projectile.md):** 2 charge a shot. 70 damage and 60 structure damage, minus armour. Every unit within 8 m of the hit, yours included, takes a tenth of that.
- **[Squirt Poison Bile](../commands/poison-bile.md):** 30 charge. Every unit within 15 m of where it lands, of any side, loses 10 hit points every 3 s, 8 times (up to 80 in about 24 s).
- **[Squirt Slime](../commands/squirt-ichor.md):** 50 charge. A 15 m patch where everyone loses 2 hit points a second and slows to a crawl (speed 1) for about 31 s.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Everything at range.** 70 a stone: 58 against a knight, 55 against an [Imperial Pikeman](man-at-arms.md).
- **Blobs of troops.** Poison bile and slime hit whole formations, through armour, and the slime holds them in place for your other weapons.
- **Buildings**: 60 structure damage a stone.

## Faible contre <!-- #weak-against -->

- **Cavalry and fast troops.** Every kind of cavalry is rated very well against it; a knight does 24 a blow from the front and 28 from behind.
- **Archers and gunners**: it has no arrow armour, so an arrow does 10 and a bullet 15.
- **Your own troops in the way**: bile and slime hurt your units as much as the enemy's.

## Conseils <!-- #tips -->

- Keep it behind your line and order it to fire; it waits for orders.
- Slime a formation, then shoot it with stones while it crawls.
- Keep your own troops out of the bile and slime.
