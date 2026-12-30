---
title: Templo de la Luna
order: 10
translation-of: 33b52d1b0bfd
---

# Templo de la Luna

<!-- gen:icon -->
![Templo de la Luna](game:interface/icons/buildings/blackmass.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Black Mass
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 800 madera, 200 oro |
| Tiempo de construcción | 80 s |
| Solidez (estado del edificio) | 1000 |
| Coste de reparación | 800 madera, 200 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El templo de la Luna entrena archidruidas e investiga [Invocar a los fomorianos](../upgrades/sacrifice-for-the-formorians.md), el [ejército fantasma](../upgrades/ghost-army.md) y el [hechizo de locura](../upgrades/charm-of-madness.md). Convierte tu torreón en el castillo pagano y da acceso al salón de los guerreros, al Arcanum y al Hombre de mimbre.

## Efecto <!-- #what-it-does -->

- **Entrena** archidruidas; investiga los fomorianos, el ejército fantasma y el hechizo de locura (consulta la lista de abajo).
- **Carga.** Acumula poder, 2 cada 1,9 segundos, hasta 300 (unos 5 minutos si parte de cero). El [hechizo de locura](../commands/charm-of-madness.md) gasta los 300.
- **Sacrificios:** mientras haya en curso uno de sus sacrificios, selecciona campesinos y haz clic derecho en el edificio ([Sacrificio al Hombre de mimbre](../commands/wickerman-sacrifice.md)). Cada campesino quemado resta 10 segundos. [Invocar a los fomorianos](../upgrades/sacrifice-for-the-formorians.md) tarda 300 segundos.
- **Castillo pagano:** al terminarlo, tu torreón se convierte en el castillo pagano.

## Defensa <!-- #defence -->

- **Solidez:** 1000.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Arboleda sagrada](temple.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Archidruida](../units/arch-druid.md)
- **Investigaciones aquí:** [Invocar a los fomorianos](../upgrades/sacrifice-for-the-formorians.md), [Ejército fantasma](../upgrades/ghost-army.md), [Hechizo de locura](../upgrades/charm-of-madness.md)
- **Construirlo desbloquea:** [Arcanum](arcanum.md), [Salón de los guerreros](hall-of-warriors.md), [El Hombre de mimbre](wickerman.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Hechizo de locura](../commands/charm-of-madness.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Una vez investigado, el [hechizo de locura](../commands/charm-of-madness.md) se lanza desde el propio edificio.
