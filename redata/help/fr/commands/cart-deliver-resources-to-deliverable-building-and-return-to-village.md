---
title: Livrer les ressources (charrette, retour au village)
order: 10
translation-of: 128e54c5e5aa
---

# Livrer les ressources (charrette, retour au village)

## Rôle <!-- #role -->

Starts a [Cart](../units/cart.md)'s round trip with the stores it carries: it takes them to your stock and then goes back to its Village for the next load. Right-click your Manor-type building or a [Warehouse](../buildings/warehouse-stone.md) with the cart; the cursor shows the delivery cursor.

## Fonctionnement <!-- #how-it-works -->

- **Where it unloads:** the nearest Manor-type building or Warehouse of yours that it can reach. A [Village](../buildings/village-wood.md) of yours that lies on the way, nearer to that store, takes the load instead. If the cart's own Village has a [supply line](set-up-overland-supply-route.md), the load goes there.
- **What arrives:** wood, food and gold as they are, each stone as 2 materials. Food carried by cart isn't cut for upkeep a second time.
- **Back at the Village:** the cart waits until the village holds at least 50 goods and no other cart is loading there (it checks every 5 seconds), then loads up to 500 of whatever the village holds, and sets off again.
- **A spy inside:** a spy hiding in the cart ([Enter Cart](enter-cart.md)) climbs out when it unloads.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Charrette](../units/cart.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

