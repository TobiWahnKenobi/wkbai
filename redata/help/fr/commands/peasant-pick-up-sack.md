---
title: Ramasser le sac de ressources (paysan)
order: 10
translation-of: 07b4b94cd43f
---

# Ramasser le sac de ressources (paysan)

## Rôle <!-- #role -->

Un [paysan](../units/peasant.md) ramasse les marchandises d'un sac posé au sol et les rapporte chez vous. Les sacs sont ce qui reste quand un village ou une charrette est détruit avec des marchandises à l'intérieur, et chacun peut prendre ceux des autres. Faites un clic droit sur un sac ; le curseur de livraison s'affiche.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un sac qui n'est pas vide, tant que le paysan a de la place dans sa charge.
- **Vitesse :** à chaque cinquième de seconde, il prend 1 unité de chaque marchandise du sac, jusqu'à ce que sa charge soit complète (10) ou le sac vide.
- **Ensuite :** il va livrer vers votre résidence, votre [entrepôt](../buildings/warehouse-stone.md) ou votre [village](../buildings/village-wood.md) le plus proche ([Livrer les ressources](deliver-resources-to-deliverable-building.md)) et revient en chercher d'autres. Un sac vide disparaît, et le paysan passe au sac le plus proche à moins de 30 m.
- **Ce qui arrive :** comme pour toute livraison, la pierre compte pour 2 matériaux et la nourriture est amputée de la consommation.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

