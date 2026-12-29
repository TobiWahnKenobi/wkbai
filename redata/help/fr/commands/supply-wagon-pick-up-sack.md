---
title: Ramasser le sac de ressources (chariot de ravitaillement)
order: 10
translation-of: a5edad57a50d
---

# Ramasser le sac de ressources (chariot de ravitaillement)

## Rôle <!-- #role -->

A [Supply Wagon](../units/supply-wagon.md) collects the goods from sacks lying on the ground. Right-click a sack; the cursor shows the delivery cursor.

## Fonctionnement <!-- #how-it-works -->

- **Target:** a sack with something in it, while the wagon has room.
- **Load:** the wagon holds up to 800, far more than a peasant.
- **Speed:** every fifth of a second it takes 1 of each good the sack holds.
- **Then:** when a sack is empty it vanishes, and the wagon moves on to the nearest sack within 30 m, until none are left or it is full. It doesn't take the goods home by itself: send it to a store with [Deliver Resources](deliver-resources-to-deliverable-building.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Chariot de ravitaillement](../units/supply-wagon.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

