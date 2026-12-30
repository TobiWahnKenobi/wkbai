---
title: Salón de los guerreros
order: 10
translation-of: 0e8f0bcb3b1d
---

# Salón de los guerreros

<!-- gen:icon -->
![Salón de los guerreros](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 80 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 400 madera, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El salón de los guerreros entrena la infantería pagana: guerreras del alba, cazadoras del alba y guerreros del sol, y más adelante la legión de no muertos. Necesita un templo de la Luna y no se ofrece en la senda imperial.

## Efecto <!-- #what-it-does -->

- **Entrena** a los soldados de a pie paganos (consulta la lista de abajo).
- **Punto de reunión:** ponlo en un [muñeco de entrenamiento](training-dummy.md) y los nuevos guerreros empezarán a entrenarse al momento.

## Defensa <!-- #defence -->

- **Solidez:** 600.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Templo de la Luna](black-mass.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Guerrera del alba](../units/pagan-spearwoman.md), [Cazadora del alba](../units/pagan-archer.md), [Cazadora del sol](../units/pagan-archer-upgrade.md), [Guerrero del sol](../units/pagan-pikeman.md), [Legión de no muertos](../units/undead-legion.md)
- **Construirlo desbloquea:** [Cazadora del alba](../units/pagan-archer.md), [Guerrera del alba](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Necesita el templo de la Luna: protégelo también, pues es el que te da el castillo.
