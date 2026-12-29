---
title: Marchand
order: 10
translation-of: 062614bf8f6b
---

# Marchand

<!-- gen:icon -->
![Marchand](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 20 or |
| Consommation de nourriture | 2 |
| Points de vie | 80 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 8 toutes les 1,5 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The merchant turns your wood into gold. Trained at the [Warehouse](../buildings/warehouse-stone.md) for 100 food and 20 gold, it works a [Shop](../buildings/shop-stone.md) half as well again as a peasant does, then carries the money home. It has 80 hit points and no real fighting value.

## Capacités <!-- #abilities -->

- **[Trade at Shop](../commands/shop.md):** at one of your own Shops that nobody else is using, each round of trade (about 2.75 seconds) uses 1 wood from your stock and earns 0.42 gold (a peasant earns 0.28). The merchant carries up to 20 gold, about 48 wood's worth.
- **Banks:** on the way home it stops at your [Bank](../buildings/bank.md) if one is within 60 m (or nearer than the Village), which raises the load by half, to 30 gold.
- It stops when you run out of wood or the Shop is paused.

## Fort contre <!-- #strong-against -->

- Nothing: it fights only to defend itself (8-point blows).

## Faible contre <!-- #weak-against -->

- **Everything.** Raiders and light cavalry kill merchants quickly, and the [Archangel](michael.md) and similar demons make them flee.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Entrepôt](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Interroger](../commands/interrogate.md)
- [Changer les marchandises en or](../commands/convert-goods-to-gold.md)
- [Commercer à la boutique](../commands/shop.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Merchants are a steady source of gold when your mines run dry, as long as you have wood to spare.
- Build a Bank close to your Shops: it adds half to every load.
- Keep their route short and away from enemy patrols.
