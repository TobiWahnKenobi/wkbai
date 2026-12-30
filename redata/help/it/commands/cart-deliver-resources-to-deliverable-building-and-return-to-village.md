---
title: Consegnare risorse (carretto, ritorno al villaggio)
order: 10
translation-of: 128e54c5e5aa
---

# Consegnare risorse (carretto, ritorno al villaggio)

## Ruolo <!-- #role -->

Starts a [Cart](../units/cart.md)'s round trip with the stores it carries: it takes them to your stock and then goes back to its Village for the next load. Right-click your Manor-type building or a [Warehouse](../buildings/warehouse-stone.md) with the cart; the cursor shows the delivery cursor.

## Funzionamento <!-- #how-it-works -->

- **Where it unloads:** the nearest Manor-type building or Warehouse of yours that it can reach. A [Village](../buildings/village-wood.md) of yours that lies on the way, nearer to that store, takes the load instead. If the cart's own Village has a [supply line](set-up-overland-supply-route.md), the load goes there.
- **What arrives:** wood, food and gold as they are, each stone as 2 materials. Food carried by cart isn't cut for upkeep a second time.
- **Back at the Village:** the cart waits until the village holds at least 50 goods and no other cart is loading there (it checks every 5 seconds), then loads up to 500 of whatever the village holds, and sets off again.
- **A spy inside:** a spy hiding in the cart ([Enter Cart](enter-cart.md)) climbs out when it unloads.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Carretto](../units/cart.md)
- Nessun pulsante proprio: si dà con un clic destro sul bersaglio (vedi [Dare ordini](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

