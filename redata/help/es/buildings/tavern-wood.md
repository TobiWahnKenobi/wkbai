---
title: Taberna
order: 10
translation-of: e369d7f7075f
---

# Taberna

<!-- gen:icon -->
![Taberna](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 200 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La taberna contrata mercenarios (solo oro, sin consumo de comida) y espías. Necesita una tienda.

## Efecto <!-- #what-it-does -->

- **Contrata** mercenarios y espías (consulta la lista de abajo). Los mercenarios no consumen comida.
- **Diplomacia:** mientras tengas una taberna, puedes abrir la ventana Diplomacia mundial: las relaciones de todos con todos ([diplomacia](../mechanics/diplomacy.md#the-windows)).

## Defensa <!-- #defence -->

- **Solidez:** 200.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Tienda](shop-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Mercenario](../units/mercenary.md), [Espía](../units/spy.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar espías](../commands/spy-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Contrata mercenarios cuando tus granjas no puedan alimentar a más soldados.
