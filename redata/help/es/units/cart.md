---
title: Carreta
order: 10
translation-of: 8244ef2a7335
---

# Carreta

<!-- gen:icon -->
![Carreta](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 50 comida, 50 madera |
| Puntos de vida | 400 |
| Armadura | 5 (frente 5, costados 3,5, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 5 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La carreta transporta mercancías: hasta 500 de comida, madera y oro en total, desde una aldea o un puerto hasta tus reservas, o hasta un edificio que acepte entregas. Tiene 400 puntos de vida y armadura 5 en el frente, pero su golpe de 15 no es una verdadera defensa.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Aldea](../buildings/village-wood.md), [Casa señorial](../buildings/manor.md), [Castillo imperial](../buildings/castle-celestial.md), [Castillo pagano](../buildings/castle-pagan.md), [Castillo renacentista](../buildings/castle-tech.md), [Palacio imperial](../buildings/palace-celestial.md), [Palacio pagano](../buildings/palace-pagan.md), [Palacio renacentista](../buildings/palace-tech.md), [Torreón imperial](../buildings/keep-celestial.md), [Torreón pagano](../buildings/keep-pagan.md), [Torreón renacentista](../buildings/keep-tech.md)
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
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Llevar los recursos de la aldea a las reservas](../commands/transport-resources-from-village-to-global-stocks.md)
- [Entregar recursos (carreta, vuelta a la aldea)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Llevar los recursos de la aldea a las reservas](../commands/transport-resources-from-village-to-global-stocks.md):** haz clic derecho en una aldea o en un puerto. La carreta espera a que haya al menos 50 mercancías, las carga, las lleva al destino de la línea de suministro de la aldea o al palacio, almacén o aldea más cercanos, y vuelve. Lo repite hasta que le des otra orden.
- **[Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)** y **[Entregar recursos (carreta, vuelta a la aldea)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** lleva la carga a un edificio que acepta entregas.
- **Perder al conductor.** Cuando a la carreta solo le queda una cuarta parte de sus puntos de vida (100), su conductor muere. La carreta se detiene, conserva la carga y tiene solo 40 puntos de vida. Cualquier soldado con [Tomar la carreta](../commands/take-cart.md) (arqueros, mosqueteros, lanzadores de jabalina, bárbaros, caballeros y otros) puede subirse: la carreta pasa a ser de su jugador, con todos los puntos de vida y con la carga.
- Puede viajar en una [coca](cog.md); ocupa el sitio de 3 soldados.

## Fuerte contra <!-- #strong-against -->

- Nada: es un transporte.

## Débil contra <!-- #weak-against -->

- **Saqueadores.** La caballería, los bárbaros y los lanzadores de jabalina matan enseguida al conductor; una flecha le hace 10.

## Consejos <!-- #tips -->

- Las aldeas alejadas de la casa señorial necesitan carretas para llevar a casa sus mercancías: vigila el camino que las une.
- Si una carreta enemiga pierde a su conductor, manda a un arquero o a un jinete a tomarla, con carga y todo.
- No dejes carretas solas cerca del frente.
