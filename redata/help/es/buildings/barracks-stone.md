---
title: Cuartel
order: 10
translation-of: d4eb925cfa12
---

# Cuartel

<!-- gen:icon -->
![Cuartel](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 50 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 200 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El cuartel entrena soldados de a pie: arqueros y lanceros desde el principio, y después hombres de armas, piqueros imperiales, arqueros imperiales y mosqueteros a medida que los investigas. También da acceso a la armería, el muñeco de entrenamiento, la torre de vigilancia y el fuerte.

## Efecto <!-- #what-it-does -->

- **Entrena** soldados de a pie, uno tras otro según su cola (consulta la lista de abajo).
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).
- **Punto de reunión:** ponlo en un [muñeco de entrenamiento](training-dummy.md) y los nuevos reclutas empezarán a entrenarse al momento.

## Defensa <!-- #defence -->

- **Solidez:** 600.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 2,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Arquero](../units/archer.md), [Lancero](../units/spearman.md), [Hombre de armas](../units/pikeman.md), [Arquero imperial](../units/celestial-archer.md), [Piquero imperial](../units/man-at-arms.md), [Mosquetero](../units/gunner.md), [Mosquetero con bayoneta](../units/gunner-bayonet.md)
- **Construirlo desbloquea:** [Armería](armoury-stone.md), [Fuerte](fort-wood.md), [Muñeco de entrenamiento](training-dummy.md), [Torre de vigilancia](watch-tower.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Constrúyelo pronto: unos pocos arqueros y lanceros disuaden a los primeros saqueadores.
- Ponlo donde combatan tus arqueros: les repone las flechas.
- Con dos o tres muñecos de entrenamiento al lado, todos los reclutas adquieren algo de experiencia.
