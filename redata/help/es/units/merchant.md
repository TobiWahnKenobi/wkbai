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

El mercader convierte tu madera en oro. Se entrena en el [almacén](../buildings/warehouse-stone.md) por 100 de comida y 20 de oro, atiende una [tienda](../buildings/shop-stone.md) donde rinde la mitad más que un campesino, y luego lleva el dinero a casa. Tiene 80 puntos de vida y no vale para combatir.

## Habilidades <!-- #abilities -->

- **[Comerciar en la tienda](../commands/shop.md):** en una tienda tuya que nadie más esté usando, cada ronda de comercio (unos 2,75 segundos) gasta 1 de madera de tus reservas y da 0,42 de oro (un campesino gana 0,28). El mercader lleva hasta 20 de oro, lo que equivale a unos 48 de madera.
- **Bancos:** de camino a casa se detiene en tu [banco](../buildings/bank.md) si hay uno a menos de 60 m (o más cerca que la aldea), y así su carga aumenta en la mitad, hasta 30 de oro.
- Se detiene cuando te quedas sin madera o la tienda está en pausa.

## Fuerte contra <!-- #strong-against -->

- Nada: solo lucha para defenderse (golpes de 8).

## Débil contra <!-- #weak-against -->

- **Todo.** Los saqueadores y la caballería ligera matan enseguida a los mercaderes, y el [Arcángel](michael.md), [Abadón](abaddon.md) y el [behemot](behemoth.md) los ponen en fuga.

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

- Los mercaderes son una fuente constante de oro cuando se agotan tus minas, siempre que te sobre madera.
- Construye un banco cerca de tus tiendas: añade la mitad a cada carga.
- Procura que su ruta sea corta y quede lejos de las patrullas enemigas.
