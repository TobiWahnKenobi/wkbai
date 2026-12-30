---
title: Extraer piedra
order: 10
translation-of: cb998b80a763
---

# Extraer piedra

<!-- gen:icon -->
![Extraer piedra](game:interface/icons/sic_mine.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Envía [campesinos](../units/peasant.md) a cortar piedra en un afloramiento de piedra. Haz clic derecho en el afloramiento; el cursor muestra el símbolo de extraer. La piedra no se guarda como recurso propio: cada piedra entregada suma 2 de materiales.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** un afloramiento al que todavía le quede piedra. No tiene botón: la orden se da con un clic derecho.
- **Velocidad:** 1 de piedra por golpe de pico. La carga está completa con 10 de piedra, que dan 20 de materiales al entregarla.
- **El afloramiento:** va menguando a medida que se extrae y desaparece cuando se agota. El minero pasa entonces al afloramiento más cercano en un radio de 30 m alrededor del anterior o, si no lo hay, en un radio de 70 m alrededor de él mismo.
- **De vuelta a casa:** como cualquier recolector, la lleva a la residencia, el [almacén](../buildings/warehouse-stone.md) o la [aldea](../buildings/village-wood.md) más cercanos que tengas ([Entregar recursos](deliver-resources-to-deliverable-building.md)). La piedra no recibe ninguna bonificación por molino.
- **Día de descanso:** cada siete viajes, una visita a una iglesia cercana ([la iglesia y el árbol de mayo](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Límites:** una unidad [poseída](possess.md) no puede recibir la orden.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->
