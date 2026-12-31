---
title: Cercle de pierres
order: 10
translation-of: 9d148374e006
---

# Cercle de pierres

<!-- gen:icon -->
![Cercle de pierres](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 400 bois |
| Durée de construction | 40 s |
| Solidité (état du bâtiment) | 300 |
| Coût de réparation | 375 bois, 75 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le cercle de pierres est le lieu de pouvoir des païens, bâti par une grande prêtresse. Il fait surgir la horde hurlante, les succubes, les démons araignées, les bêtes fomoriennes, les vers de mort et le Béhémoth.

## Effet <!-- #what-it-does -->

- **Construit** uniquement par une [grande prêtresse](../units/high-priestess.md).
- **Fait surgir** les créatures païennes (voir la liste ci-dessous).

## Défense <!-- #defence -->

- **Solidité :** 300. Fragile : cachez-le derrière votre ville.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Grande prêtresse](../units/high-priestess.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Bosquet sacré](temple.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Horde hurlante](../units/gibbering-horde.md), [Succube](../units/succubus.md), [Démon araignée](../units/horde-spewer.md), [Bête fomorienne](../units/rock-thrower.md), [Ver de mort](../units/infernal-engine.md), [Béhémoth](../units/behemoth.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les succubes](../commands/succubi-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Formez d'abord une grande prêtresse au bosquet sacré : elle seule peut le construire.
