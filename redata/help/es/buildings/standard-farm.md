---
title: Granja normal
order: 10
translation-of: 4dd7492659b8
---

# Granja normal

<!-- gen:icon -->
![Granja normal](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 50 madera |
| Tiempo de construcción | 15 s |
| Solidez (estado del edificio) | 100 |
| Coste de reparación | 50 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

De la granja sale tu comida. Los campesinos trabajan sus campos; todos los soldados comen, así que el número de campesinos en las granjas decide lo grande que puede ser tu ejército. La tierra fértil da más; la árida, menos.

## Efecto <!-- #what-it-does -->

- **Un solo campesino.** En cada granja trabaja un único campesino a la vez; el segundo se va a la granja libre más cercana.
- **Decide el suelo.** En suelo fértil se convierte en una granja fértil (1,5 de comida por golpe de azada); en suelo árido, en una granja árida (0,5) ([las granjas y el suelo](../mechanics/resources.md#farms-and-the-ground)).
- **Suministro de comida.** Cada campesino que trabaja en una granja cubre 4 del consumo de comida de tu ejército, y más con las investigaciones agrícolas ([suministro de comida](../mechanics/population-and-food.md#the-food-support)).
- **Molinos.** Un [molino de viento](windmill.md) a menos de 40 m del camino a casa del campesino duplica su carga. Al seleccionar una granja se ve el radio de tus molinos de viento.
- **Las flechas le pasan por encima**: no detiene los proyectiles.

## Defensa <!-- #defence -->

- **Solidez:** 100. Los campos son fáciles de quemar y fáciles de reponer.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 20 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldea](village-wood.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Vigila tu consumo de comida: si una unidad nueva te fuera a dejar en números rojos, el juego la rechaza o te avisa.
- Con las investigaciones agrícolas de la casa de los gremios ([arado pesado](../upgrades/heavy-plough.md), [arnés de caballo](../upgrades/horse-harness.md), [rotación de cultivos](../upgrades/crop-rotation.md)), cada campesino en la granja alimenta a más soldados.
