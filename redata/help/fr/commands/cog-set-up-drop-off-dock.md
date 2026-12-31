---
title: Livrer les ressources (cogue, port de destination)
order: 10
translation-of: be452629660d
---

# Livrer les ressources (cogue, port de destination)

## Rôle <!-- #role -->

Charge une [cogue](../units/cog.md) de transporter des marchandises par mer depuis un [port](../buildings/dock-wood.md). Sélectionnez la cogue et faites un clic droit sur le port où elle doit charger ; le curseur montre le signe de livraison.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un port à vous ou à un allié.
- **Chargement :** la cogue attend au port qu'au moins 50 marchandises y soient stockées et qu'aucune charrette ni aucune autre cogue n'y charge, en vérifiant toutes les 5 s. Elle prend alors jusqu'à 500 unités de nourriture, de bois et d'or en un seul chargement.
- **Livraison :** elle fait voile vers le port choisi avec [Établir une ligne de ravitaillement par mer](set-up-oversea-supply-route.md) ou, si aucun n'a été choisi, vers celui de vos ports qui est le plus proche d'une résidence qu'une charrette peut atteindre. Elle y décharge en 3 s.
- **Et ainsi de suite :** elle retourne ensuite chercher le chargement suivant, jusqu'à ce que vous lui donniez un autre ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Cogue](../units/cog.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

