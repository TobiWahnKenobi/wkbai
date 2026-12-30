---
title: Recoger materiales
order: 10
translation-of: 1f10e4cf3e27
---

# Recoger materiales

<!-- gen:icon -->
![Recoger materiales](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Envía a los [campesinos](../units/peasant.md) a cortar leña, que se convierte en tus materiales. Haz clic derecho en un árbol; el cursor muestra el símbolo de talar.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** un árbol al que le quede madera y que tenga menos de cinco leñadores.
- **Velocidad:** 1 de madera por hachazo y un hachazo cada 2 segundos. Un campesino completa su carga de 10 en unos 20 segundos.
- **Los árboles se agotan:** un árbol sin madera desaparece. El leñador pasa entonces al árbol más cercano con sitio para él, a menos de 25 m de donde estaba talando.
- **De vuelta a casa:** con la carga completa, camina hasta tu [casa señorial](../buildings/manor.md) (o torreón, castillo o palacio), tu [almacén](../buildings/warehouse-stone.md) o tu [aldea](../buildings/village-wood.md) más cercanos y vuelve a por más ([Entregar recursos](deliver-resources-to-deliverable-building.md)).
- **Aserradero:** si hay de camino un [aserradero](../buildings/sawmill.md) tuyo o de un aliado a menos de 40 m, para en él 6 segundos y su carga cuenta el doble (×2,5 con [Aserradero avanzado](../upgrades/advanced-sawmill.md)).
- **Día de descanso:** cada séptimo viaje visita una iglesia o un árbol de mayo cercanos, si los hay ([la iglesia y el árbol de mayo](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Límites:** como máximo cinco leñadores por árbol. Una unidad [poseída](possess.md) no puede recibir la orden.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

## Consejos <!-- #tips -->

- Los bosques cercanos a una aldea o a la casa señorial ahorran camino; un aserradero en la linde del bosque duplica cada carga.
- Si pones el punto de reunión de un edificio en un árbol, sus nuevos campesinos van directos a trabajar allí.
