---
title: Récolter des matériaux
order: 10
translation-of: 1f10e4cf3e27
---

# Récolter des matériaux

<!-- gen:icon -->
![Récolter des matériaux](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Envoie des [paysans](../units/peasant.md) couper du bois, qui devient vos matériaux. Faites un clic droit sur un arbre ; le curseur de coupe du bois apparaît.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un arbre qui a encore du bois et moins de cinq bûcherons.
- **Vitesse :** 1 bois par coup de hache, un coup toutes les 2 secondes. Un paysan complète son chargement de 10 en 20 secondes environ.
- **Les arbres s'épuisent :** un arbre qui n'a plus de bois disparaît. Le bûcheron passe alors à l'arbre le plus proche où il y a de la place pour lui, à moins de 25 m de l'endroit où il coupait.
- **Retour :** une fois chargé, il va au [manoir](../buildings/manor.md) (ou donjon, château, palais), à l'[entrepôt](../buildings/warehouse-stone.md) ou au [village](../buildings/village-wood.md) le plus proche parmi les vôtres, puis revient en chercher ([Livrer les ressources](deliver-resources-to-deliverable-building.md)).
- **Scierie :** si une [scierie](../buildings/sawmill.md) à vous ou à un allié se trouve à moins de 40 m sur le chemin, il s'y arrête 6 secondes et son chargement compte double (×2,5 après la recherche [Scierie perfectionnée](../upgrades/advanced-sawmill.md)).
- **Jour de repos :** tous les sept trajets, il se rend à une église ou à un arbre de mai des environs, s'il y en a ([église et arbre de mai](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Limites :** cinq bûcherons au plus par arbre. Une unité sous l'emprise de [Posséder](possess.md) ne peut pas recevoir cet ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Un bois proche d'un village ou du manoir épargne du temps de marche ; une scierie à la lisière double chaque chargement.
- Si le point de ralliement d'un bâtiment est placé sur un arbre, ses nouveaux paysans vont directement y travailler.
