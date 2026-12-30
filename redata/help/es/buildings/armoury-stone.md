---
title: Armería
order: 10
translation-of: 48c1c23307fa
---

# Armería

<!-- gen:icon -->
![Armería](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 70 s |
| Solidez (estado del edificio) | 800 |
| Coste de reparación | 300 madera, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La armería entrena zapadores y máquinas de asedio (mangoneles, bombardas, carretas explosivas y, en la senda imperial, elefantes de guerra). Necesita un cuartel.

## Efecto <!-- #what-it-does -->

- **Entrena** zapadores y máquinas de asedio (consulta la lista de abajo).
- **Investigación:** [Mina explosiva](../upgrades/explosive-mine.md), que permite a los zapadores enterrar [minas explosivas](explosive-mine.md).
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).

## Defensa <!-- #defence -->

- **Solidez:** 800.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Cuartel](barracks-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Zapador](../units/sapper.md), [Mangonel](../units/mangonel.md), [Bombarda](../units/bombard.md), [Elefante de guerra imperial](../units/war-elephant.md), [Carreta explosiva](../units/explosive-cart.md)
- **Investigaciones aquí:** [Mina explosiva](../upgrades/explosive-mine.md)
- **Construirlo desbloquea:** [Carraca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar zapadores](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Entrena aquí zapadores para construir arietes, torres de asedio y trabuquetes en el campo de batalla.
- Las máquinas de asedio que se quedan a su lado reponen la munición.
- Investiga aquí la [mina explosiva](../upgrades/explosive-mine.md).
