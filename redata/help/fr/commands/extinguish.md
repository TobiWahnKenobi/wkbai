---
title: Éteindre le feu
order: 10
translation-of: 18debb2faf1c
---

# Éteindre le feu

<!-- gen:icon -->
![Éteindre le feu](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Envoie des [paysans](../units/peasant.md) éteindre un bâtiment en feu. Faites un clic droit sur un bâtiment qui brûle ; le curseur d'extinction apparaît.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un bâtiment en feu, à vous ou à un allié.
- **Le feu :** il commence petit et ronge 3 points de solidité toutes les 3 secondes environ. Chaque fois, il peut grandir de 1,5, jusqu'à 27 ; mieux le bâtiment est protégé contre le feu, moins cela arrive souvent ([le feu](../mechanics/buildings-and-construction.md#fire)).
- **Effet :** chaque seau d'eau jeté par un paysan enlève 1 à la force du feu. Quand elle tombe à zéro, le feu est éteint.
- **Plusieurs paysans :** leurs seaux s'additionnent ; un grand feu en demande donc beaucoup.
- **Ensuite :** chaque paysan qui a combattu ce feu va au bâtiment en feu le plus proche, à vous ou à un allié, à moins de 70 m, où s'activent moins de deux paysans. Quand il n'y a plus de feu, ils se mettent à [réparer](repair.md) le plus proche de vos bâtiments endommagés à moins de 50 m.
- **Limites :** une unité sous l'emprise de [Posséder](possess.md) ne peut pas recevoir cet ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Agissez tôt : un feu naissant ne demande que quelques seaux, un feu à son maximum 27.
