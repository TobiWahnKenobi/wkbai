---
title: Mercader
order: 10
translation-of: 5feb42ec389e
---

# Mercader

<!-- gen:icon -->
![Mercader](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 20 oro |
| Consumo de comida | 2 |
| Puntos de vida | 80 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 8 cada 1,5 s |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The merchant turns your wood into gold. Trained at the [Warehouse](../buildings/warehouse-stone.md) for 100 food and 20 gold, it works a [Shop](../buildings/shop-stone.md) half as well again as a peasant does, then carries the money home. It has 80 hit points and no real fighting value.

## Habilidades <!-- #abilities -->

- **[Trade at Shop](../commands/shop.md):** at one of your own Shops that nobody else is using, each round of trade (about 2.75 seconds) uses 1 wood from your stock and earns 0.42 gold (a peasant earns 0.28). The merchant carries up to 20 gold, about 48 wood's worth.
- **Banks:** on the way home it stops at your [Bank](../buildings/bank.md) if one is within 60 m (or nearer than the Village), which raises the load by half, to 30 gold.
- It stops when you run out of wood or the Shop is paused.

## Fuerte contra <!-- #strong-against -->

- Nothing: it fights only to defend itself (8-point blows).

## Débil contra <!-- #weak-against -->

- **Everything.** Raiders and light cavalry kill merchants quickly, and the [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make them flee.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Almacén](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Cambiar mercancías por oro](../commands/convert-goods-to-gold.md)
- [Comerciar en la tienda](../commands/shop.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Merchants are a steady source of gold when your mines run dry, as long as you have wood to spare.
- Build a Bank close to your Shops: it adds half to every load.
- Keep their route short and away from enemy patrols.
