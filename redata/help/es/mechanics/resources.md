---
title: Recursos
order: 10
translation-of: 218611af4635
---

# Recursos <!-- #resources -->

La barra superior muestra tres reservas: **comida**, **materiales** y **oro**. Con ellas se paga todo lo que entrenas, construyes o investigas. Los campesinos recogen las materias primas del terreno y las llevan a casa; solo cuenta lo que llega a un edificio donde se almacena.

![Cómo llegan los recursos a tus reservas](../../img/mechanics/resource-flow.svg)

## Los cuatro bienes <!-- #the-four-goods -->

| Bien | De dónde sale | Notas |
|---|---|---|
| **Comida** | [Granjas](../buildings/standard-farm.md), con un granjero cada una | Lo que rinde una granja depende del suelo que ocupa (más abajo). Los datos del juego no incluyen pesca ni caza para tus reservas. |
| **Materiales** (madera) | Árboles: de 95 a 300 de madera cada uno | Un campesino corta 1 de madera por golpe. Un árbol talado desaparece. |
| **Piedra** | Yacimientos de piedra: de 10 a 200 de piedra cada uno | La piedra no tiene reserva propia: cada piedra entregada suma **2 materiales**. |
| **Oro** | Yacimientos de oro (de 10 a 200 de oro), [tiendas](../buildings/shop-stone.md), [mercaderes](../units/merchant.md), tributos | Un yacimiento mengua según se explota y desaparece cuando se agota. |

**Reservas iniciales.** Se fijan en la sala: de forma predeterminada, 500 de comida, 500 de materiales y 200 de oro. *Recursos al azar* (Desactivado, Bajo, Medio, Alto; Medio de forma predeterminada) quita al empezar los yacimientos de piedra y oro propios del mapa y reparte otros nuevos: algunos cerca de la casa señorial de cada jugador y más por todo el mapa, tantos más cuanto más alto sea el ajuste. Desactivado conserva los yacimientos del mapa. Los árboles no cambian nunca. (Para colocar yacimientos en tus propios mapas: [el modo Objetos del editor de mapas](../ui/editor/objects.md#tips).) En la campaña empiezas con lo que conserva tu perfil ([campaña](campaign.md)).

## Las granjas y el suelo <!-- #farms-and-the-ground -->

Una granja toma su fertilidad del suelo sobre el que está, una sola vez, al colocarla:

| Suelo | Granja | Comida por golpe de azada |
|---|---|---|
| fértil | Granja fértil | 1,5 |
| corriente | Granja normal | 1 |
| yermo | Granja árida | 0,5 |

En una granja solo trabaja un campesino a la vez. Mientras trabaja, un granjero aumenta además tu **suministro de comida**, que importa más que la propia comida: consulta [comida, población y consumo](population-and-food.md).

## Llevar y entregar <!-- #carrying-and-delivering -->

- **Carga.** Un campesino lleva como mucho **10** de un solo bien y luego va al lugar más cercano donde pueda entregarlo. El que ha rezado en una iglesia lleva **12** o más, al menos hasta su siguiente día de descanso ([los campesinos y su trabajo](peasants-and-work.md#church-and-maypole)).
- **Adónde.**
  - La **casa señorial** (después torreón, castillo o palacio) y el **[almacén](../buildings/warehouse-stone.md)** pasan los bienes directamente a tus reservas.
  - Una **[aldea](../buildings/village-wood.md)** los guarda en su propio depósito. Después, una [carreta](../units/cart.md) (hasta 500) los lleva a la casa señorial. Una aldea recién terminada pide una carreta a la casa señorial más cercana.
- **Molinos de paso.** Un granjero que, de camino a entregar, pasa a menos de 40 m de un [molino de viento](../buildings/windmill.md) duplica su carga; al leñador le ocurre lo mismo con un [aserradero](../buildings/sawmill.md). Las investigaciones *Molino de viento avanzado* y *Aserradero avanzado* lo aumentan a ×2,5.
- **La comida paga el consumo.** Al entregarla, la comida se reduce en la proporción que come tu ejército. Consulta [el coste del consumo](population-and-food.md#the-upkeep-penalty).

## Oro <!-- #gold -->

- **La minería** da 1 de oro por golpe en un yacimiento de oro.
- **Tiendas.** Un campesino que atiende una tienda convierte materiales en oro: cada ciclo gasta 1 unidad de materiales de tus reservas y produce 0,28 de oro. Con un [banco](../buildings/bank.md) a menos de 60 m de su camino, el oro vale 1,5 veces lo normal. La tienda se detiene cuando se te acaban los materiales.
- **Comercio.** Los [mercaderes](../units/merchant.md) llevan mercancías entre un [puesto comercial](../buildings/trading-post.md) y tu ciudad. Cuanto más lejos esté el puesto del lugar de entrega, más oro da cada viaje.
- **El tributo** de otro jugador llega al instante ([diplomacia](diplomacy.md#tributes)).

## Sacos y pérdidas <!-- #sacks-and-losses -->

- **Sacos.** Cuando se destruye una aldea o una carreta con bienes dentro, estos quedan en el suelo en forma de sacos. Cualquier campesino (o un carro de suministros), tuyo o del enemigo, puede recoger un saco y entregarlo.
- **Residencia destruida.** Todas tus residencias comparten las mismas reservas. Cuando un enemigo destruye una, pierdes tus reservas divididas entre (el número de esas residencias + 1), y el enemigo las gana.

## Dónde verlo <!-- #where-to-see-it -->

La barra superior muestra las tres reservas y la barra de comida; el panel de actividad de los campesinos, encima del minimapa, muestra cuántos hacen cada tarea. Consulta [la barra superior](../ui/hud/top-bar.md) y [la actividad de los campesinos](../ui/hud/peasant-activity.md).

![La barra superior con comida, materiales y oro, y un campesino que lleva madera](shot:mech-resources-topbar)

> **wkbai.** Con las estaciones de wkbai activadas, los campos no dan nada en invierno, y los granjeros que lo pasan a cubierto añaden una pequeña bonificación a la madera y al oro ([estaciones y tiempo](seasons-weather.md), [los campesinos de noche y en invierno](peasant-lodging.md)).
