---
title: Démon araignée
order: 10
translation-of: b333f64a47f2
---

# Démon araignée

<!-- gen:icon -->
![Démon araignée](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 nourriture, 25 or |
| Consommation de nourriture | 3 |
| Points de vie | 500 |
| Armure | 10 (avant 2, côtés 0, arrière 0) |
| Attaque à distance | 30 toutes les 4 s, portée 30 m |
| Vitesse | 10 |
| Champ de vision | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Spider Demon is a fast Pagan monster from the [Henge](../buildings/henge.md): speed 10, 500 hit points, and an acid spray that burns everything in front of it. It has almost no armour (2 at the front, 0 elsewhere) and no hand-to-hand attack.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cercle de pierres](../buildings/henge.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](../buildings/observatory.md) ou construire : [L'Homme d'osier](../buildings/wickerman.md)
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
- [Jet d'acide](../commands/spew-acid.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Acid Spray](../commands/spew-acid.md):** every enemy unit and building in a cone 45° wide and 35 m long in front of it takes 30 hit points and 50 structure damage. Armour does not count. It sprays from about 30 m.
- **Acid supply:** a charge bar of 150 that starts full. Each spray costs 25, so 6 sprays from full. It refills by itself at about 1 point a second, and a [Supply Wagon](supply-wagon.md) speeds that up.
- **[Hold Fire](../commands/hold-fire.md) / [Fire at Will](../commands/fire-at-will.md)** switch automatic spraying off and on.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it. It cannot be turned into a tree by Greengrow.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Packed troops.** 30 to every man in the cone, through any armour: two sprays kill a block of archers or gunners (50 hit points).
- **Heavy infantry, siege engines and buildings.** Its flat damage ignores their armour, and 50 structure a spray hurts houses and walls. The game rates it well against heavy infantry, cavalry and siege engines.

## Faible contre <!-- #weak-against -->

- **Elementals**: the game rates them well against it, and they shrug off the rest of your army.
- **Anything that reaches it.** With armour 2, an arrow does it 13 and a knight 27. Once its acid is spent, it cannot fight back.
- **[Inquisitors](inquisitor.md)**: 58 a holy flame and up to 200 for an exorcism.

## Conseils <!-- #tips -->

- Use its speed: run in, spray a dense formation or a block of archers, and run out.
- Watch the charge bar; with less than 25 it is helpless.
- Against it, spread your troops and send cavalry while it is out of acid.
