---
title: Catedral
order: 10
translation-of: f969fdbe079a
---

# Catedral

<!-- gen:icon -->
![Catedral](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera, 150 oro |
| Tiempo de construcción | 200 s |
| Solidez (estado del edificio) | 1000 |
| Coste de reparación | 600 madera, 150 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La catedral entrena obispos e inquisidores e investiga el [Escudo de Dios](../upgrades/masonry.md), la [cirugía](../upgrades/surgery.md), la [cruzada](../upgrades/crusade.md) y la [ballesta](../upgrades/crossbow.md). Convierte tu torreón en el castillo imperial.

## Efecto <!-- #what-it-does -->

- **Devoción.** Tras la [cruzada](../upgrades/crusade.md), cada catedral acumula devoción: 1,4 cada 1,9 segundos (unos 44 por minuto). Antes de la cruzada no la gana por sí sola, pero los religiosos que [rezan](../commands/pray-for-righteousness.md) pueden llenarla hasta 100. Guarda 400 después de la cruzada, 1000 tras la [caza de brujas](../upgrades/malleus-maleficarum.md) y 1200 una vez construida la [estatua del Arcángel](michael-statue.md).
- **Actos de Dios.** Los [obispos](../units/bishop.md) gastan la devoción de todas tus catedrales juntas: [Visiones](../commands/inflict-vision.md) 100, [Propagar la peste](../commands/inflict-plague.md) 300, [Infligir ceguera](../commands/inflict-blindness.md) 400, [Provocar terremoto](../commands/inflict-earthquake.md) 900 (tras la caza de brujas), [Lanzar rayo](../commands/inflict-lightning.md) 700 (con la estatua). En la [página del obispo](../units/bishop.md) están todos.
- **Castillo imperial:** al terminarla, tu torreón se convierte en el castillo imperial.

## Defensa <!-- #defence -->

- **Solidez:** 1000.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** a prueba de fuego. Las flechas incendiarias no consiguen prenderle fuego, pero un espía incendiario, el fuego griego y los rayos sí pueden.
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Monasterio](monastery.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Obispo](../units/bishop.md), [Inquisidor](../units/inquisitor.md)
- **Investigaciones aquí:** [Escudo de Dios](../upgrades/masonry.md), [Cirugía](../upgrades/surgery.md), [Cruzada](../upgrades/crusade.md), [Ballesta](../upgrades/crossbow.md)
- **Construirlo desbloquea:** [Obispo](../units/bishop.md), [Scriptorium](scriptorium.md), [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md), [Mejora a santo capítulo](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar obispos](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- La cruzada da acceso a la estatua del Arcángel y a los primeros Actos de Dios.
- Una catedral guarda 400 de devoción: construye más para ahorrar para los grandes actos.
- Con la [ballesta](../upgrades/crossbow.md) disparan todos los que están en tus fuertes y torres.
