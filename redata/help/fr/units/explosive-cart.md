---
title: Charrette explosive
order: 10
translation-of: fc811a45e4cc
---

# Charrette explosive

<!-- gen:icon -->
![Charrette explosive](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 50 or |
| Consommation de nourriture | 3 |
| Points de vie | 200 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 10 toutes les 2 s |
| Vitesse | 5 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The explosive cart is a moving bomb: drive it next to a target and [Detonate](../commands/trigger-explosives.md) it. It costs 200 food and 50 gold at the [Armoury](../buildings/armoury-stone.md) and needs an [Observatory](../buildings/observatory.md). It has 200 hit points and arrow armour, but no attack.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](../buildings/observatory.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Faire exploser](../commands/trigger-explosives.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Detonate](../commands/trigger-explosives.md):** lights a 30-second fuse; the charge bar counts it down. While the fuse burns the cart speeds up from 5 to 8. Then it explodes and is gone.
- **The blast** hits every unit and building within 30 m, yours included, through any armour: up to 480 hit points and 300 structure right next to it, falling to nothing at 30 m. The ring shown when you select it is only 20 m.
- **Flaming arrows** from archers or Fire Boats set it off at once, two times in three, lit or not.
- **On a ship:** if it explodes aboard a [Cog](cog.md), the cog is destroyed too.
- **Arrow armour:** arrows and javelins do only a quarter of their damage.

## Fort contre <!-- #strong-against -->

- **Gatehouses, walls and buildings**: 300 structure at the centre.
- **Packed formations**: 480 at the centre kills anything except the biggest monsters.

## Faible contre <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Being caught on the way.** A knight does 24 a blow, and it cannot fight back.
- **Flaming arrows**, which can blow it up among your own troops.

## Conseils <!-- #tips -->

- Light the fuse about 30 s before it reaches the target, and keep your own troops more than 30 m away.
- Use it on gatehouses and packed formations.
- Keep it away from enemy archers with flaming arrows.
