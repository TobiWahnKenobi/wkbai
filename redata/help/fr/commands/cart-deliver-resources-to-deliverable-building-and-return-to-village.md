---
title: Livrer les ressources (charrette, retour au village)
order: 10
translation-of: 128e54c5e5aa
---

# Livrer les ressources (charrette, retour au village)

## Rôle <!-- #role -->

Lance l'aller-retour d'une [charrette](../units/cart.md) avec les marchandises qu'elle porte : elle les livre à vos réserves, puis retourne à son village chercher le chargement suivant. Avec la charrette, faites un clic droit sur votre résidence ou sur un [entrepôt](../buildings/warehouse-stone.md) ; le curseur de livraison apparaît.

## Fonctionnement <!-- #how-it-works -->

- **Où elle décharge :** à la résidence ou à l'entrepôt les plus proches qu'elle peut atteindre. Si l'un de vos [villages](../buildings/village-wood.md) se trouve sur le chemin, plus près de ce bâtiment, c'est lui qui reçoit le chargement. Si le village de la charrette a une [ligne de ravitaillement](set-up-overland-supply-route.md), le chargement va à sa destination.
- **Ce qui arrive :** le bois, la nourriture et l'or tels quels, chaque pierre sous forme de 2 matériaux. La nourriture transportée par charrette n'est pas amputée une seconde fois pour nourrir l'armée.
- **De retour au village :** la charrette attend que le village contienne au moins 50 marchandises et qu'aucune autre charrette n'y charge (elle vérifie toutes les 5 secondes), puis charge jusqu'à 500 unités de ce que le village contient et repart.
- **Un espion à l'intérieur :** un espion caché dans la charrette ([Monter dans la charrette](enter-cart.md)) en descend quand elle décharge.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Charrette](../units/cart.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

