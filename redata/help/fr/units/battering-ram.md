---
title: Bélier
order: 10
translation-of: 85e87f687029
---

# Bélier

<!-- gen:icon -->
![Bélier](game:interface/icons/characters/unaligned_battering_ram.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Battering Ram
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 40 s |
| Consommation de nourriture | 2 |
| Points de vie | 150 |
| Armure | 5 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Dégâts aux bâtiments | 40 par coup |
| Vitesse | 3,5 |
| Champ de vision | 2 (10 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The battering ram breaks gates and walls. A [Sapper](sapper.md) builds it on the spot for 200 wood; it needs no crew. It has 150 hit points, armour 15 on every side and arrow armour, and does 40 damage to buildings with every blow, every 2 seconds, from up to 10 m away. It is slow (speed 3.5) and cannot climb slopes steeper than 30°.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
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
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Battering:** 40 structure damage a blow. Against soldiers it does only 15.
- **Arrow armour:** arrows and javelins do only a quarter of their damage, which against armour 15 is nothing.
- It can be carried in a [Cog](cog.md); it takes the room of 5 soldiers.

## Fort contre <!-- #strong-against -->

- **Gates, walls and buildings.** That is all it is for.
- **Archers and javelins**: they cannot hurt it at all.

## Faible contre <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Any soldier who reaches it.** A knight does 14 a blow, a [Man-at-Arms](pikeman.md) 20, an [Imperial Pikeman](man-at-arms.md) 23, and it has only 150 hit points. Every soldier is rated as good against it.
- **Gunners** (5 a bullet) and siege engines.

## Conseils <!-- #tips -->

- Escort it: it cannot defend itself against soldiers.
- Shoot the archers off the wall first; they cannot hurt the ram, but they will hurt its escort.
- Against a ram, send any melee troops out of the gate: even militia wear it down.
