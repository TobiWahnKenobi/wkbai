---
title: Círculo de piedras
order: 10
translation-of: 9362dd3c3945
---

# Círculo de piedras

<!-- gen:icon -->
![Círculo de piedras](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 madera |
| Tiempo de construcción | 40 s |
| Solidez (estado del edificio) | 300 |
| Coste de reparación | 375 madera, 75 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El círculo de piedras es el lugar de poder de los paganos y lo construye una suma sacerdotisa. De él surgen la horda aullante, los súcubos, los demonios araña, las bestias fomorianas, los gusanos de la muerte y el Behemot.

## Efecto <!-- #what-it-does -->

- **Lo construye** solo una [suma sacerdotisa](../units/high-priestess.md).
- **Engendra** a las criaturas paganas (consulta la lista de abajo).

## Defensa <!-- #defence -->

- **Solidez:** 300. Es débil: escóndelo detrás de tu ciudad.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Suma sacerdotisa](../units/high-priestess.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Arboleda sagrada](temple.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Horda aullante](../units/gibbering-horde.md), [Súcubo](../units/succubus.md), [Demonio araña](../units/horde-spewer.md), [Bestia fomoriana](../units/rock-thrower.md), [Gusano de la muerte](../units/infernal-engine.md), [Behemot](../units/behemoth.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar súcubos](../commands/succubi-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Entrena primero una suma sacerdotisa en la arboleda sagrada: solo ella puede construirlo.
