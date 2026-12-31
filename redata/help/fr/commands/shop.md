---
title: Commercer à la boutique
order: 10
translation-of: 2f8531ec2c43
---

# Commercer à la boutique

<!-- gen:icon -->
![Commercer à la boutique](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Coût | 2 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Charge un [paysan](../units/peasant.md) ou un [marchand](../units/merchant.md) de tenir une [boutique](../buildings/shop-stone.md), qui change vos matériaux en or. Faites un clic droit sur une de vos boutiques sans boutiquier ; le curseur de la boutique s'affiche.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** une de vos boutiques sans boutiquier. Un seul boutiquier par boutique : si elle est prise, il va à la plus proche de vos boutiques qui n'en a pas, et renonce s'il n'y en a aucune.
- **Commerce :** toutes les 2,75 secondes, le boutiquier prend 1 unité de matériaux dans vos réserves et en tire 0,28 or (0,42 or pour un marchand).
- **Charge :** la charge d'un paysan est complète à 10 or, soit environ 36 échanges (100 secondes) ; un marchand en porte 20. Il porte ensuite l'or à la plus proche de vos résidences ou au plus proche de vos [entrepôts](../buildings/warehouse-stone.md), ou à l'un de vos [villages](../buildings/village-wood.md) sur le chemin, puis revient.
- **Banque :** si une [banque](../buildings/bank.md), à vous ou à un allié, se trouve à moins de 60 m (ou plus près que le village le plus proche), il s'y arrête d'abord et son or compte 1,5 fois.
- **Plus de matériaux :** quand vos matériaux sont épuisés, le boutiquier attend à la boutique et vérifie toutes les 5 secondes.
- **Suspension :** tant que le commerce est [suspendu](pause-shopping.md), le boutiquier attend et n'utilise rien.
- **Limites :** une unité [possédée](possess.md) ne peut pas recevoir cet ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Marchand](../units/merchant.md), [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Quand une boutique est terminée, l'un de ceux qui l'ont construite en devient de lui-même le boutiquier.
- Un marchand gagne moitié plus qu'un paysan avec les mêmes matériaux ; une banque à côté de la boutique multiplie encore ce gain.
