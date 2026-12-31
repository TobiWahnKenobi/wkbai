---
title: Barcos
order: 115
translation-of: 2d65ccaad1b8
---

# Barcos <!-- #ships -->

## Puertos solo sin generales IA <!-- #docks-only-without-ai-generals -->

El [puerto](../buildings/dock-wood.md) aparece en tu menú de construcción solo si en la partida **no juega ningún general IA**: en partidas multijugador entre personas o en una escaramuza en la que estás solo en el mapa. La IA del original no sabía usar barcos, así que los datos del juego los quitan cuando ella juega. Un puerto requiere una [aldea](../buildings/village-wood.md).

> wkbai: sus IA usan barcos por su cuenta ([la IA en el mar](ai-opponents.md#the-ai-at-sea)); tu botón del puerto sigue la regla de los datos del juego.

## Los barcos <!-- #boats -->

El puerto construye:

| Barco | Función |
|---|---|
| [Coca](../units/cog.md) | transporte de tropas y rutas de suministro |
| [Corsario](../units/arrow-boat.md) | dispara virotes contra barcos y costas |
| [Brulote](../units/fire-boat.md) | buque de guerra que dispara como el corsario |
| [Carraca](../units/mangonel-boat.md) | lanza piedras (requiere una armería o un Arcanum) |
| [Galeaza](../units/bombard-boat.md) | dispara balas de cañón (no con una catedral ni con un Templo de la Luna) |

- Los barcos solo navegan por el agua y el terreno no los frena.
- Un barco dañado se repara en un puerto ([Reparar (en el puerto)](../commands/docking.md)).
- Con las mareas de la sala activadas, un barco con menos de 0,8 m de agua encalla hasta que vuelve la marea ([barcos encallados](tides.md#boats-aground)).

## La navegación y el viento <!-- #sailing-and-the-wind -->

Con el [viento](../ui/frontend/skirmish/wind.md) de la sala y sus **Efectos en la partida** activados (propios de wkbai), el viento cambia la velocidad de un barco según su rumbo. Los barcos llevan velas cuadras y remos, así que corren más con el viento de popa y menos con el viento de proa:

| Rumbo | Viento de 8 m/s | Viento de 16 m/s o más |
|---|---|---|
| Viento de popa | +25 % | +50 % |
| Viento de través | +12 % | +24 % |
| Contra el viento | −35 % | −65 % |

Un barco nunca baja del 35 % de su velocidad ni pasa del 160 %. El [indicador de viento](../ui/hud/top-bar.md#wind-gauge) muestra hacia dónde sopla: su flecha apunta adonde va el viento. Todo esto funciona con o sin las estaciones.

> wkbai: en el original no hay viento, y los barcos mantienen su velocidad en cualquier rumbo.

## Transportar tropas <!-- #carrying-troops -->

- Una coca lleva una **carga de 40**. Cada pasajero pesa lo suyo: los soldados de a pie y los campesinos, 1; la mayoría de los jinetes, 2; las carretas, los carros, los arietes, las bombardas y los lanzacohetes, 5; unas pocas unidades grandes, 3 o 4; y las criaturas más grandes, de 10 a 15.
- Selecciona las tropas y haz clic derecho en la coca ([Subir a bordo](../commands/board-vessel.md)), o haz que la coca [las recoja](../commands/pick-up-passenger.md): navegará hasta el punto de la orilla más cercano a ellas.
- [Desembarcar](../commands/unload-passengers.md) las deja en tierra en el lugar más cercano donde puedan estar.
- Los pasajeros siguen contando para tu población y siguen comiendo. Si la coca se hunde, se hunden con ella.

## Rutas de suministro <!-- #supply-routes -->

Una coca puede llevar mercancías de un puerto a otro ([Establecer una línea de suministro por mar](../commands/set-up-oversea-supply-route.md)), como hacen las carretas por tierra ([Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md)). [Borrar línea de suministro](../commands/clear-supply-route.md) le pone fin.

![Una coca embarca hombres de armas en un puerto](shot:mech-naval-cog)
