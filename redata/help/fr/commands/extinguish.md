---
title: Éteindre le feu
order: 10
translation-of: 18debb2faf1c
---

# Éteindre le feu

<!-- gen:icon -->
![Éteindre le feu](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Sends [peasants](../units/peasant.md) to put out a burning building. Right-click a building on fire; the cursor shows the extinguish cursor.

## Fonctionnement <!-- #how-it-works -->

- **Target:** a burning building of yours or an ally's.
- **The fire:** it starts small and burns away 3 strength about every 3 seconds. Each time it may grow by 1.5, up to 27; the better the building's fire proofing, the less often it grows ([fire](../mechanics/buildings-and-construction.md#fire)).
- **Effect:** each throw of water by a peasant takes 1 off the fire's strength. When it reaches nothing, the fire is out.
- **Several peasants:** their throws add up, so a big fire needs many.
- **Afterwards:** every peasant who fought that fire goes on to the nearest burning building of yours or an ally's within 70 m that has fewer than two peasants at it. With no fire left, they start [repairing](repair.md) the nearest damaged building of yours within 50 m.
- **Limits:** a unit under [Possess](possess.md) can't take the order.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Act early: a young fire needs only a few throws, a full one 27.
