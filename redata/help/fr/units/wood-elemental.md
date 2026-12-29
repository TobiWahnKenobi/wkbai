---
title: Élémentaire de bois
order: 10
translation-of: 1f9e03c6ea13
---

# Élémentaire de bois

<!-- gen:facts -->
```facts
blueprint: Wood Elemental
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Points de vie | 200 |
| Armure | 20 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 40 toutes les 2 s |
| Dégâts aux bâtiments | 10 par coup |
| Vitesse | 5 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Wood Elemental is a tree woken by an [Arch Druid](arch-druid.md): 200 hit points, a 40-point blow every 2 seconds with a long reach, armour 15 on every side and speed 5. It is a demon: it eats nothing and can't be healed.

## Capacités <!-- #abilities -->

- **[Awaken Wood Elemental](../commands/awaken-wood-elemental.md):** the druid stands next to a tree and spends 75 charge. The tree shrinks for 15 seconds and the elemental steps out of it. No building is needed.
- **Lasts** until it is killed or its druid dies; then it turns back into a tree.
- While it lives, its druid's charge refills a quarter slower; that comes back when the elemental dies.
- It takes only a quarter of an arrow's damage.

## Fort contre <!-- #strong-against -->

- **Archers and light foot**: 38 a blow to an [Archer](archer.md), and arrows do nothing through its armour.
- **Spearmen**: 32 a blow through a [Spearman](spearman.md)'s front, which does 15 back.

## Faible contre <!-- #weak-against -->

- **Exorcism**: a [Priest](priest.md) does 100 to it, half its hit points.
- **Heavy infantry**: a [Man-at-Arms](pikeman.md) does 20 a blow, a [Warrior of the Sun](pagan-pikeman.md) 25.
- **Gunners**: bullets do 5 a shot, arrows nothing.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Éveiller l'élémentaire de bois](../commands/awaken-wood-elemental.md)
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
- [Attaquer](../commands/attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- It is cheap: wake one in any wood next to a fight, and wake more while the druid has charge.
- Use its speed (5) and reach to catch archers.
- Keep it away from enemy priests.
