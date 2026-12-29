---
title: Mercenaire
order: 10
translation-of: 4f665fa04218
---

# Mercenaire

<!-- gen:icon -->
![Mercenaire](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 20 or |
| Points de vie | 120 |
| Armure | 8 (avant 10, côtés 5, arrière 2) |
| Attaque au corps à corps | 25 toutes les 3 s |
| Vitesse | 3 |
| Champ de vision | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The mercenary is paid in gold only (20 gold at the [Tavern](../buildings/tavern-wood.md)) and eats no food, which makes it useful when food is short. It is heavy infantry with 120 hit points, a 25-point blow every 3 seconds and armour 10 from the front, 5 on the sides and 2 from behind. It can also set buildings on fire.

## Capacités <!-- #abilities -->

- **[Arson Attack](../commands/arson.md):** the mercenary stands at an enemy building for 15 seconds and sets it alight. If it is interrupted, nothing burns. A fresh fire takes 5 structure at once and then keeps burning, growing stronger and spreading to buildings within 25 m until peasants put it out. A formation that is given the order breaks up and every member sets a fire.

## Fort contre <!-- #strong-against -->

- **Buildings**, through arson: fire does far more than its 0.1 structure damage a blow.
- **Light foot**: 23 a blow to an [Archer](archer.md) or [Gunner](gunner.md).

## Faible contre <!-- #weak-against -->

- **Regular heavy infantry.** It does 17 every 3 seconds to a [Spearman](spearman.md); the spearman does 20 every 2.5 seconds back.
- **Cavalry**: a [Knight](knight.md) does 19 a blow and the mercenary only 13 back.
- **Archangel and demons**: idle mercenaries flee from them.
- It sees little (sight 3) and is slow (speed 3).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Taverne](../buildings/tavern-wood.md)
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
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Interroger](../commands/interrogate.md)
- [Incendier](../commands/arson.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Hire mercenaries when your farms cannot feed more soldiers.
- Use them to burn outlying enemy buildings while your army keeps the enemy busy.
- Pair them with faster units that spot for them.
