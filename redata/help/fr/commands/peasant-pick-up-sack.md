---
title: Ramasser le sac de ressources (paysan)
order: 10
translation-of: 07b4b94cd43f
---

# Ramasser le sac de ressources (paysan)

## Rôle <!-- #role -->

A [peasant](../units/peasant.md) picks up the goods in a sack lying on the ground and carries them home. Sacks are what is left when a Village or a cart is destroyed with goods inside, and anyone's sacks can be taken. Right-click a sack; the cursor shows the delivery cursor.

## Fonctionnement <!-- #how-it-works -->

- **Target:** a sack with something in it, while the peasant has room in his load.
- **Speed:** every fifth of a second he takes 1 of each good the sack holds, until his load is full (10) or the sack is empty.
- **Then:** he delivers to the nearest Manor-type building, [Warehouse](../buildings/warehouse-stone.md) or [Village](../buildings/village-wood.md) of yours ([Deliver Resources](deliver-resources-to-deliverable-building.md)) and comes back for more. An empty sack vanishes, and he moves on to the nearest sack within 30 m.
- **What arrives:** as with any delivery, stone counts as 2 materials and food is cut for upkeep.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

