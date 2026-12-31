---
title: Granja
order: 10
translation-of: 2d881a4eab21
---

# Granja

<!-- gen:icon -->
![Granja](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Envía a un [campesino](../units/peasant.md) a trabajar un campo para obtener comida. Haz clic derecho en una granja; el cursor muestra el símbolo de comida. Un granjero también aumenta tu suministro de comida, que decide lo grande que puede ser el ejército que alimentas.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** una granja tuya o de un aliado en la que no trabaje nadie. Un granjero por granja: si está ocupada, busca la granja libre tuya más cercana a la que pueda llegar, y desiste si no hay ninguna.
- **Rendimiento:** cada golpe de azada da comida según el suelo de la granja: 1,5 en una granja fértil, 1 en una [granja normal](../buildings/standard-farm.md) y 0,5 en una granja árida. Su carga está completa con 10.
- **Molino de viento:** si hay un [molino de viento](../buildings/windmill.md) tuyo o de un aliado a menos de 40 m en el camino a casa, para en él 6 segundos y su carga cuenta el doble (×2,5 con [Molino de viento avanzado](../upgrades/advanced-windmill.md)).
- **Árbol de mayo:** en su día de descanso (cada séptimo viaje), un granjero que baila en un [árbol de mayo](../buildings/maypole.md) a menos de 50 m cultiva desde entonces 1,5 veces más rápido (1,8 con la [Fiesta de Beltane](../upgrades/festival-of-beltane.md), 2,2 con la [Fiesta de Samhain](../upgrades/festival-of-samhain.md), 2,5 con las [Bendiciones de la Diosa](../upgrades/sacrifice-for-fertility.md)). Si en cambio reza en una iglesia, pierde ese efecto ([la iglesia y el árbol de mayo](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Suministro de comida:** mientras cultiva, cada granjero mantiene 4 de comida del consumo del ejército (6 con [Arado pesado](../upgrades/heavy-plough.md), 10 con [Arnés de caballo](../upgrades/horse-harness.md), 15 con [Rotación de cultivos](../upgrades/crop-rotation.md)). Véase [comida, población y consumo](../mechanics/population-and-food.md).
- **Consumo en la entrega:** una parte de cada carga se va en alimentar a tu ejército: la misma proporción de tu suministro de comida que ocupa su consumo ([la penalización por consumo](../mechanics/population-and-food.md#the-upkeep-penalty)).
- **Límites:** una unidad [poseída](possess.md) no puede recibir la orden.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

## Consejos <!-- #tips -->

- Cuando se termina una granja, uno de sus constructores empieza a cultivarla por sí solo.
- Los granjeros importan más por el suministro que dan que por la comida en sí: ten suficientes trabajando antes de formar un ejército.
- El suelo fértil da el triple de comida que el estéril; coloca las granjas donde el suelo sea bueno ([las granjas y el suelo](../mechanics/resources.md#farms-and-the-ground)).
