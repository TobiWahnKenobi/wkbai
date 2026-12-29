---
title: Ramasser le sac de ressources (chariot de ravitaillement)
order: 10
translation-of: a5edad57a50d
---

# Ramasser le sac de ressources (chariot de ravitaillement)

## Rôle <!-- #role -->

Un [chariot de ravitaillement](../units/supply-wagon.md) ramasse les marchandises des sacs posés au sol. Faites un clic droit sur un sac ; le curseur de livraison s'affiche.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un sac qui n'est pas vide, tant que le chariot a de la place.
- **Charge :** le chariot contient jusqu'à 800 unités, bien plus qu'un paysan.
- **Vitesse :** à chaque cinquième de seconde, il prend 1 unité de chaque marchandise du sac.
- **Ensuite :** un sac vide disparaît, et le chariot passe au sac le plus proche à moins de 30 m, jusqu'à ce qu'il n'en reste plus ou qu'il soit plein. Il ne rapporte pas les marchandises de lui-même : envoyez-le à un dépôt avec [Livrer les ressources](deliver-resources-to-deliverable-building.md).

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Chariot de ravitaillement](../units/supply-wagon.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

