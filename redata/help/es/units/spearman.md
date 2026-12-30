---
title: Lancero
order: 10
translation-of: d8aee7b1220e
---

# Lancero

<!-- gen:icon -->
![Lancero](game:interface/icons/characters/unaligned_spearman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spearman
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 60 comida |
| Consumo de comida | 1 |
| Puntos de vida | 120 |
| Armadura | 13 (frente 8, costados 4, retaguardia 1) |
| Ataque cuerpo a cuerpo | 30 cada 2,5 s |
| Velocidad | 3,6 |
| Campo de visión | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El lancero es el soldado regular más barato: 60 de comida en el [cuartel](../buildings/barracks-stone.md), sin investigar nada. Tiene 120 puntos de vida, un golpe de 30 cada 2,5 segundos y armadura 8 en el frente, 4 en los costados y 1 en la retaguardia. Es infantería pesada: su trabajo es mantener la línea y frenar a los jinetes.

## Fuerte contra <!-- #strong-against -->

- **Caballería pesada de frente.** Un [caballero](knight.md) golpea a un lancero de frente con 21 (29 − 8); el lancero le devuelve 18 (30 − 12). Un [jinete de batalla](heavy-horseman.md) recibe 20 por golpe.
- **Caballería que carga contra una línea formada.** La caballería pesada que golpea de frente a una infantería pesada en formación se encabrita tras el golpe y se aleja de 25 a 35 m, salvo que ataque en cuña. Por eso, una línea de lanzas en formación rompe una y otra vez las cargas de caballería.
- **Máquinas de asedio a las que llega.** Un [mangonel](mangonel.md) tiene armadura 5 en el frente: 25 por golpe.
- El propio juego considera a los jinetes y los arietes los mejores objetivos de la infantería pesada: el [cursor de ataque](../mechanics/combat.md#unit-classes) se pone verde sobre ellos.

## Débil contra <!-- #weak-against -->

- **Tropas de tiro.** Los lanceros son el objetivo ideal de la caballería ligera. Una [cazadora a caballo](pagan-mounted-bowoman.md) o un [dragón a caballo](mounted-hand-gunner.md) es tres veces más rápido (velocidad 12 contra 3,6), y sus disparos de 18 a 20 siguen haciendo de 10 a 12 de frente y de 17 a 19 por la espalda.
- **Infantería más pesada.** Un [hombre de armas](pikeman.md) lo golpea con 27 y solo recibe 18.
- **Flancos y retaguardia.** Armadura 4 en los costados y 1 detrás: un caballero por la espalda le hace 28 por golpe.
- **Daño en área.** Las piedras de mangoneles y trabuquetes hieren a todos los que estén a menos de 8 m, así que los lanceros apiñados pierden hombres con cada disparo.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Cuartel](../buildings/barracks-stone.md)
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
- [Tomar la carreta](../commands/take-cart.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Guarnecer](../commands/garrison.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Entrenarse](../commands/train.md)
- [Formar](../commands/formation.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Pon a los lanceros en [línea](../commands/formation.md) de cara a la caballería enemiga: la línea aumenta su ataque y su armadura en una quinta parte ([formaciones](../mechanics/formations.md#bonuses)), y la caballería que carga rebota contra su frente.
- Contra arqueros, forma un círculo: la infantería pesada en círculo recibe un 30 % menos de daño de los proyectiles.
- Úsalos al principio; más adelante, un [hombre de armas](pikeman.md) o una [guerrera del alba](pagan-spearwoman.md) hace mejor el mismo trabajo.
- Para vencer a los lanceros, dispárales con arqueros a caballo o atácalos por el costado.
