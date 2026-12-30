---
title: Comida, población y consumo
order: 30
translation-of: adbd4673bdd7
---

# Comida, población y consumo <!-- #food-population-and-upkeep -->

Los soldados comen. Cada unidad militar tiene un **consumo de comida** (la mayoría de los soldados de a pie, 1; la caballería y las máquinas de asedio, 2; los sacerdotes y las criaturas grandes, más; los campesinos y la milicia, 0). Tus granjeros aportan el **suministro de comida**. Mientras el suministro cubre el consumo, todo va bien; cuando no llega, tus reservas de comida bajan y, una vez vacías, tus soldados pasan hambre.

## El suministro de comida <!-- #the-food-support -->

Suministro = **4 + el número de granjeros que trabajan × el suministro por granjero**.

| Investigación (en la [casa de los gremios](../buildings/guildhall-stone.md)) | Suministro por granjero |
|---|---|
| ninguna | 4 |
| [Arado pesado](../upgrades/heavy-plough.md) | 6 |
| [Arnés de caballo](../upgrades/horse-harness.md) | 10 |
| [Rotación de cultivos](../upgrades/crop-rotation.md) | 15 |

Un granjero solo cuenta mientras hace la tarea Granja (incluido el camino para entregar). La barra de comida de la barra superior compara el consumo con el suministro.

## El coste del consumo <!-- #the-upkeep-penalty -->

En cuanto tu ejército come algo más que un poco, ocurren dos cosas:

1. **La comida paga un impuesto al entregarse.** Cada carga de comida que entrega un campesino se reduce en la proporción consumo ÷ suministro. Con un ejército que come la mitad de tu suministro, los granjeros traen la mitad de su comida; si iguala o supera el suministro, no traen nada. (Cuando superas el suministro, aparece un «0» sobre los campesinos al entregar.)
2. **Las reservas se vacían.** Cada 3,1 segundos, si el consumo supera el suministro, se quita de tus reservas de comida una décima parte de lo que falta.

Así, un ejército pequeño y bien alimentado cuesta poco; uno que se acerca a tu suministro se come casi toda la cosecha.

## El hambre <!-- #starving -->

Cuando se acaban las reservas de comida y el consumo sigue por encima del suministro:

- cada 3,1 segundos, los soldados que comen pierden puntos de vida: en total una décima parte de lo que falta, repartida entre tantos soldados como unidades de comida faltan (un ejército que supera en 20 su suministro daña a 20 soldados, 0,1 a cada uno);
- solo sufren las unidades que tienen más de una décima parte de sus puntos de vida, y **el hambre nunca mata**: una unidad se queda en 1 punto de vida;
- el remedio es tener más granjeros, las investigaciones agrícolas, menos soldados o comida de un tributo.

Entrenar una unidad que te haría superar el suministro muestra un aviso en su botón, pero no te lo impide.

## El límite de población <!-- #the-population-limit -->

- **Qué cuenta:** cada personaje que tienes, incluidos los que guarnecen edificios y los que van en barcos (los del ejército fantasma, no). Los campesinos cuentan igual que los soldados.
- **El límite** se fija en la sala (200 de forma predeterminada, hasta 10 000 en wkbai). Al llegar a él, el entrenamiento espera: la cola de un edificio se detiene hasta que queda una plaza libre.
- **Los generales IA** de la categoría Recluta tienen la mitad del límite de un jugador humano, y los de la categoría Veterano, tres cuartas partes; los de Élite tienen el límite completo ([jugadores IA](ai-opponents.md)).
- **En la campaña,** el límite crece con las provincias que conquistas ([campaña](campaign.md)).

![La barra de comida y la población en la barra superior, con un ejército por encima de su suministro](shot:mech-food-support)

> **wkbai.** En invierno, con las estaciones de wkbai activadas, los campos están en barbecho y el suministro por granjero se reduce (a la mitad en un invierno suave, a una cuarta parte en uno normal y a nada en uno inclemente). La ciudad vive entonces de la comida que ha guardado. Consulta [estaciones y tiempo](seasons-weather.md#fields-in-winter).
