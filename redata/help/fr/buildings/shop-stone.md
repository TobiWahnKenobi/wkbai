---
title: Boutique
order: 10
translation-of: a5531b0b04ec
---

# Boutique

<!-- gen:icon -->
![Boutique](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 300 |
| Coût de réparation | 100 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La boutique est l'endroit où le commerce change les marchandises en or. Paysans et marchands viennent y commercer.

## Effet <!-- #what-it-does -->

- **Un seul boutiquier.** Un seul paysan à la fois y commerce ([Commercer à la boutique](../commands/shop.md)) ; les autres que vous y envoyez cherchent une boutique libre.
- **Des matériaux contre de l'or.** Chaque cycle prélève 1 unité de matériaux dans vos réserves et rapporte 0,28 or ([l'or](../mechanics/resources.md#gold)). Un [marchand](../units/merchant.md) comme boutiquier rapporte moitié plus.
- **Banque.** Avec une [banque](bank.md) à moins de 60 m du trajet du boutiquier, l'or vaut 1,5 fois plus. Sélectionnez une boutique pour voir vos banques.
- Elle s'arrête quand vous n'avez plus de matériaux.

## Défense <!-- #defence -->

- **Solidité :** 300.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Village](village-wood.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Sa construction débloque :** [Taverne](tavern-wood.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Suspendre le commerce à la boutique](../commands/pause-shopping.md)
- [Reprendre le commerce à la boutique](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Suspendre le commerce à la boutique](../commands/pause-shopping.md) et [Reprendre le commerce à la boutique](../commands/continue-shopping.md) arrêtent et relancent son commerce, pour les moments où vous avez besoin des matériaux.
- Construisez plusieurs boutiques autour d'une même banque.
- La boutique débloque la taverne.
