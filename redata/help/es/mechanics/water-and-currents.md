---
title: Corrientes de los ríos y natación
order: 105
translation-of: 2836684c9c3f
---

# Corrientes de los ríos y natación <!-- #river-currents-and-swimming -->

> **wkbai.** Las corrientes de los ríos son propias de wkbai; en el original, el agua solo detiene a las unidades o las deja vadear. Vienen con las estaciones: la opción **Corriente de los ríos** de la [pestaña Estaciones y tiempo](../ui/frontend/skirmish/weather.md#river-currents) de la sala (activada al principio) aparece en cuanto se activa Estaciones y tiempo. Decide el anfitrión, y la partida las calcula igual para todos los jugadores, sean cuales sean sus ajustes gráficos.

El agua en movimiento empuja a las unidades que están en ella. Donde es profunda o rápida, las daña, y ellas nadan hasta la orilla. La corriente es la que ves: los ríos fluyen por su cauce, más deprisa con lluvia e inundaciones. El agua helada no tiene corriente.

## Lo profunda que es el agua <!-- #how-deep-the-water-is -->

- **Poco profunda:** hasta 0,75 m. Las unidades siguen andando por ella; solo las empuja el agua rápida.
- **Normal:** de 0,75 a 1,5 m, lo más hondo a lo que llegan las unidades terrestres.
- **Inundación:** toda el agua, y las tierras inundadas, mientras los ríos hayan subido 0,3 m o más ([inundaciones](seasons-weather.md#floods)).

## Lo rápido que corre el agua <!-- #how-fast-the-water-flows -->

- **Lenta:** la mayor parte del agua vadeable con buen tiempo.
- **Normal:** la misma agua con lluvia y lluvia fuerte, que la aceleran, más cuanto más sube.
- **Rápida:** los tramos más rápidos de un río con lluvia e inundaciones.

El autor de un mapa también puede fijar la velocidad de un río (consulta [la velocidad de los cursos de agua](../ui/editor/water.md#waterway-speeds)); el tiempo la acelera después del mismo modo.

## Qué hace la corriente <!-- #what-it-does -->

Una vez por segundo, cada unidad que está en agua en movimiento es empujada en el sentido de la corriente y puede perder parte de sus puntos de vida:

| Agua | Lenta | Normal | Rápida |
|---|---|---|---|
| Poco profunda | nada | nada | la empuja 0,4 m por segundo |
| Normal | la empuja 0,5 m/s | la empuja 1 m/s, 0,5 % por segundo | la empuja 1,8 m/s, 1,5 % por segundo |
| Inundación | la empuja 0,6 m/s, 3 % por segundo | la empuja 1,2 m/s, 3 % por segundo | la empuja 2 m/s, 3 % por segundo |

- Un 0,5 % por segundo mata a una unidad en unos 3 minutos; un 1,5 %, en más o menos un minuto; un 3 %, en unos 30 segundos. Los no muertos pierden el doble.
- Las tierras inundadas con profundidad suficiente para ahogar a las unidades las siguen ahogando como antes ([inundaciones](seasons-weather.md#floods)); la corriente no añade nada más.

## Nadar <!-- #swimming -->

- **Las unidades salen a nado.** Una unidad arrastrada por el agua nada a la mitad de su velocidad, a la que se suma la corriente: hacia donde se dirigía, o hasta la orilla más cercana si no tenía ninguna orden. Una vez en tierra firme, sigue con lo suyo.
- **En aguas poco profundas** la corriente no derriba a las unidades; siguen andando.
- **Las formaciones, los barcos y los edificios** no son arrastrados. Los miembros de una formación sí sufren daño.
- **Los que nadan se dibujan en la superficie del agua** dando brazadas: el cuerpo inclinado hacia delante con la cabeza en alto, las piernas batiendo y los brazos tirando. Las unidades con túnica se inclinan menos; las montadas nadan en horizontal mientras las patas del caballo reman; la horda aullante se hunde hasta las cabezas. wkbai crea estos movimientos a partir de la forma de andar de cada unidad (el explorador tiene el suyo en los archivos del juego, y si un mod o un modelo HD trae su propia animación de nado, se usa esa).

## A quién le va de otro modo <!-- #who-fares-differently -->

- **Las máquinas de guerra** (arietes, bombardas, trabuquetes, mangoneles, torres de asedio, carretas, el gusano de la muerte y similares) no saben nadar. Donde el agua es lo bastante profunda o está lo bastante crecida para arrastrarlas, se hunden: pierden un 15 % por segundo mientras la corriente las arrastra a un tercio de su velocidad. En aguas poco profundas solo las arrastra un poco.
- **Las criaturas enormes** (el Behemot, los elementales grandes, el demonio araña) van a la deriva con la corriente, pero no pueden salir a nado, y sufren daño como cualquiera.
- **El Arcángel y Abadón** caminan por el lecho del río sin inmutarse: el agua ni los arrastra ni los daña. Tampoco se ahogan ya en las inundaciones ni caen por el hielo que se derrite, estén las corrientes activadas o no.

## Las rutas y la IA <!-- #paths-and-the-ai -->

- **Las rutas** rodean el agua peligrosa cuando pueden: el camino de una unidad terrestre evita el agua que la arrastraría o la dañaría, más cuanto más peligrosa es. Un río helado no tiene corriente, así que las rutas pasan directamente sobre su hielo.
- **Los generales IA** sacan a sus unidades del agua que las daña, y a las máquinas de guerra del agua que las arrastraría, hasta la tierra firme más cercana.

## Ajustes <!-- #settings -->

- **Corriente de los ríos** (sala): si está desactivada, o sin las estaciones, no ocurre nada de esto.
- **Movimientos de nado:** `"madeSwimAnimations": false` en `wkconfig.json` ([ajustes sin menú](../options/config-file.md#madeswimanimations)) impide que wkbai cree los movimientos; quien nada usa entonces su forma de andar, a menor velocidad.
