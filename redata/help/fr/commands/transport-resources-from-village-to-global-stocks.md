---
title: Transporter les ressources du village vers les réserves
order: 10
translation-of: 6d1b5568772a
---

# Transporter les ressources du village vers les réserves

## Rôle <!-- #role -->

The [Cart](../units/cart.md)'s main job: it carries a Village's goods to your stock, over and over. Right-click a [Village](../buildings/village-wood.md) or a [Dock](../buildings/dock-wood.md) with the cart; the cursor shows the delivery cursor. A new Village asks for a cart by itself when it is finished.

## Fonctionnement <!-- #how-it-works -->

- **Loading:** the cart waits at the Village until it holds at least 50 goods and no other cart is loading there (checking every 5 seconds), then takes up to 500, a share of each good the village holds.
- **Unloading:** at the nearest Manor-type building or [Warehouse](../buildings/warehouse-stone.md) of yours it can reach, or at a Village of yours on the way that lies nearer to it. Wood, food and gold arrive as they are, each stone as 2 materials.
- **Supply lines:** if the Village has a [supply line](set-up-overland-supply-route.md), the cart takes its goods there instead. If no Manor-type building can be reached over land (a village on an island), the Village's goods go to your nearest Dock, for a [Cog](../units/cog.md) to ship ([Set Up Overseas Supply Line](set-up-oversea-supply-route.md)).
- **A spy inside:** a spy hiding in the cart ([Enter Cart](enter-cart.md)) climbs out when it unloads.
- **It keeps going** until you give the cart another order or the Village is gone.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Charrette](../units/cart.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Carts are slow and easy prey. Keep the road between a far Village and your Manor guarded, or put a [Warehouse](../buildings/warehouse-stone.md) closer.
