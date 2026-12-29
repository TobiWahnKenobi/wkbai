---
title: Éveiller l'élémentaire de pierre
order: 10
translation-of: e3f70df3f407
---

# Éveiller l'élémentaire de pierre

## Rôle <!-- #role -->

The [Arch Druid](../units/arch-druid.md) wakes a rock outcrop and turns it into a [Stone Elemental](../units/stone-elemental-large.md). It needs an [Arcanum](../buildings/arcanum.md).

## Fonctionnement <!-- #how-it-works -->

- **Target:** a rock outcrop. Right-click it; the cursor changes over it when you have built an Arcanum and he has enough mana.
- **Range:** he walks up to it (within 5 m).
- **Effect:** the rock outcrop is gone and the elemental rises there. Its size depends on how much stone was left: a full rock outcrop (200) gives a full-size elemental, a nearly empty one a small one (at least a fifth of full size). Hit points, reach, melee damage and damage to buildings grow with the size; small elementals are a little faster. As it is hurt, it shrinks.
- **Cost:** as much mana as there is stone left in the rock outcrop: 10 to 200. The arch druid's mana bar holds 200. It refills by 2 every 1.9 s (about 3 minutes from empty to full), less while his elementals live (see [Awaken Wood Elemental](awaken-wood-elemental.md)). Supply wagons don't refill it.
- **Upkeep:** while it lives, his bar refills a third slower (1.34 instead of 2 every 1.9 s). The full rate comes back when it dies.
- **Limits:** if the arch druid dies, his stone elementals crumble into stone that peasants can gather.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Archidruide](../units/arch-druid.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

