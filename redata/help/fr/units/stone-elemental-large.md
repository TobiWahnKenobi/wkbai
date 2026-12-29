---
title: Élémentaire de pierre
order: 10
translation-of: e2a8ae3a8ee8
---

# Élémentaire de pierre

<!-- gen:facts -->
```facts
blueprint: Stone Elemental Large
```

<!-- facts:static -->
| | |
|---|---|
| Points de vie | 500 |
| Attaque au corps à corps | 100 toutes les 2 s |
| Dégâts aux bâtiments | 20 par coup |
| Vitesse | 2 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Stone Elemental is a giant of rock woken by an [Arch Druid](arch-druid.md) from a rock outcrop, once you have built an [Arcanum](../buildings/arcanum.md). At full size it has 500 hit points, 100-point blows and armour 30 on every side, but crawls along at speed 2. It is a demon: it eats nothing and can't be healed.

## Capacités <!-- #abilities -->

- **[Awaken Stone Elemental](../commands/awaken-stone-elemental.md):** the druid stands next to a rock outcrop and spends charge equal to the stone in it (10 to 200). The rock is used up. The elemental's size is the stone divided by 200 (at least a fifth): a small rock gives a small elemental with fewer hit points and weaker blows, but a little faster.
- **Shrinks as it is hurt:** while it has 200 hit points or more, each wound makes it smaller, weaker and quicker.
- **Lasts** until it is killed or its druid dies; then it falls back into small rocks (10 stone each) you can mine.
- While it lives, its druid's charge refills a third slower; that comes back when the elemental dies.
- It takes only a quarter of an arrow's damage, and can wade through water.

## Fort contre <!-- #strong-against -->

- **Almost everything hand to hand.** Through armour 30, a [Knight](knight.md) or [Spearman](spearman.md) does nothing at all, a [Man-at-Arms](pikeman.md) 5. It hits a knight for 88.
- **Missiles**: arrows and bullets do 1 or nothing; a [Mangonel](mangonel.md) stone 1.
- **Buildings**: its blows wreck walls and towers.

## Faible contre <!-- #weak-against -->

- **Exorcism**: a [Priest](priest.md) does 100 to it.
- **Rockets**, which ignore armour, and [Trebuchet](trebuchet.md) stones (45).
- **The heaviest blows**: the [Archangel](michael.md) does 45, an [Imperial War Elephant](war-elephant.md) 20, and blessed or upgraded heavy infantry gets through.
- **Speed**: at 2 everything can walk away from it.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Éveiller l'élémentaire de pierre](../commands/awaken-stone-elemental.md)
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
- [Halte](../commands/halt.md)
- [Interroger](../commands/interrogate.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Attaquer](../commands/attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Very slow: wake it where the fight will come to it, or next to the walls you want down.
- Use the biggest rocks you can find: a full-size elemental is far tougher.
- Keep the druid safe: if he dies, the elemental crumbles.
