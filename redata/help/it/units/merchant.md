---
title: Mercante
order: 10
translation-of: 5feb42ec389e
---

# Mercante

<!-- gen:icon -->
![Mercante](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 20 oro |
| Consumo di cibo | 2 |
| Punti vita | 80 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 8 ogni 1,5 s |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The merchant turns your wood into gold. Trained at the [Warehouse](../buildings/warehouse-stone.md) for 100 food and 20 gold, it works a [Shop](../buildings/shop-stone.md) half as well again as a peasant does, then carries the money home. It has 80 hit points and no real fighting value.

## Abilità <!-- #abilities -->

- **[Trade at Shop](../commands/shop.md):** at one of your own Shops that nobody else is using, each round of trade (about 2.75 seconds) uses 1 wood from your stock and earns 0.42 gold (a peasant earns 0.28). The merchant carries up to 20 gold, about 48 wood's worth.
- **Banks:** on the way home it stops at your [Bank](../buildings/bank.md) if one is within 60 m (or nearer than the Village), which raises the load by half, to 30 gold.
- It stops when you run out of wood or the Shop is paused.

## Forte contro <!-- #strong-against -->

- Nothing: it fights only to defend itself (8-point blows).

## Debole contro <!-- #weak-against -->

- **Everything.** Raiders and light cavalry kill merchants quickly, and the [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make them flee.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Magazzino](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Cambiare merci in oro](../commands/convert-goods-to-gold.md)
- [Commerciare alla bottega](../commands/shop.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Merchants are a steady source of gold when your mines run dry, as long as you have wood to spare.
- Build a Bank close to your Shops: it adds half to every load.
- Keep their route short and away from enemy patrols.
