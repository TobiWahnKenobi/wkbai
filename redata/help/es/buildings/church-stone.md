---
title: Iglesia
order: 10
translation-of: 154c2afb317b
---

# Iglesia

<!-- gen:icon -->
![Iglesia](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 250 madera |
| Tiempo de construcción | 40 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 275 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La iglesia es el primer edificio imperial: entrena sacerdotes y permite que campesinos y soldados se refugien dentro. Al construirla entras en la senda imperial: los edificios y las unidades paganos dejan de ofrecerse.

## Efecto <!-- #what-it-does -->

- **Rezo.** Cada siete entregas, el campesino descansa; en el camino de vuelta visita una iglesia tuya o de un aliado que esté a menos de 50 m, reza y desde entonces lleva 12 en vez de 10 ([iglesia y árbol de mayo](../mechanics/peasants-and-work.md#church-and-maypole)). Al seleccionar la iglesia se ven los 50 m.
- **Devoción.** Destina a ella un [sacerdote](../units/priest.md), un [obispo](../units/bishop.md) o un [inquisidor](../units/inquisitor.md) con [Rezar](../commands/pray-at-church.md): los campesinos que recen allí llevarán 13, 14 o 15.
- **Refugio:** 20 plazas para tus unidades. Desde ella no disparan. Los campesinos corren hasta aquí cuando tocas la campana, si es el edificio con sitio más cercano.
- **Entrena** sacerdotes.

## Defensa <!-- #defence -->

- **Solidez:** 500.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 7,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Sacerdote](../units/priest.md)
- **Construirlo desbloquea:** [Monasterio](monastery.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Sacar la guarnición](../commands/ungarrison.md)
- [Sacar a los defensores cuerpo a cuerpo](../commands/ungarrison-hand-to-hand-units.md)
- [Localizar sacerdotes](../commands/priest-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Piénsalo antes de construirla: cierra la senda pagana para el resto de la partida.
- Constrúyela cerca de donde trabajan tus campesinos, para que pasen por ella en su día de descanso.
- Un obispo que reza allí supone dos mercancías más por viaje para cada campesino que la visita.
- Da acceso al monasterio.
