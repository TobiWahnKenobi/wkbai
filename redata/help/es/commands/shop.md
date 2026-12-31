---
title: Comerciar en la tienda
order: 10
translation-of: 2f8531ec2c43
---

# Comerciar en la tienda

<!-- gen:icon -->
![Comerciar en la tienda](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Coste | 2 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

Pone a un [campesino](../units/peasant.md) o un [mercader](../units/merchant.md) a atender una [tienda](../buildings/shop-stone.md), que convierte tus materiales en oro. Haz clic derecho en una de tus tiendas que no tenga tendero; el cursor muestra el símbolo de la tienda.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** una tienda tuya sin tendero. Hay un tendero por tienda: si está ocupada, va a la más cercana de las tuyas que no tenga, y desiste si no hay ninguna.
- **Comercio:** cada 2,75 segundos, el tendero toma 1 unidad de materiales de tus reservas y gana 0,28 de oro (un mercader, 0,42 de oro).
- **Carga:** un campesino completa su carga con 10 de oro, unas 36 rondas (100 segundos); un mercader lleva 20. Después lleva el oro a tu residencia o [almacén](../buildings/warehouse-stone.md) más cercano, o a una [aldea](../buildings/village-wood.md) tuya que le pille de camino, y vuelve.
- **Banco:** si hay un [banco](../buildings/bank.md) tuyo o de un aliado a menos de 60 m (o más cerca que la aldea más próxima), pasa primero por él y su oro cuenta 1,5 veces.
- **Sin materiales:** cuando se te acaban los materiales, el tendero espera en la tienda y lo comprueba cada 5 segundos.
- **En pausa:** mientras la tienda está [en pausa](pause-shopping.md), el tendero espera y no gasta nada.
- **Límites:** una unidad [poseída](possess.md) no puede recibir la orden.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md), [Mercader](../units/merchant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

## Consejos <!-- #tips -->

- Cuando se termina una tienda, uno de sus constructores se convierte por su cuenta en tendero.
- Un mercader gana la mitad más que un campesino con los mismos materiales; un banco junto a la tienda multiplica todavía más esa ganancia.
