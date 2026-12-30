---
title: Casa de los gremios
order: 10
translation-of: f769ea00f5da
---

# Casa de los gremios

<!-- gen:icon -->
![Casa de los gremios](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 600 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La casa de los gremios es el lugar donde la ciudad aprende sus oficios. Investiga mejoras agrícolas, fuertes de madera, flechas incendiarias y las mejoras de los muros, y da acceso a la herrería, el almacén, el molino de viento y el aserradero.

## Efecto <!-- #what-it-does -->

- **Investigación:** agricultura (más suministro de comida por campesino en la granja), el fuerte, las flechas incendiarias y las tres mejoras de los muros (consulta la lista de abajo).
- **Da acceso** a la herrería, el almacén, el molino de viento y el aserradero.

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
- construir: [Aldea](village-wood.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Arnés de caballo](../upgrades/horse-harness.md), [Arado pesado](../upgrades/heavy-plough.md), [Rotación de cultivos](../upgrades/crop-rotation.md), [Fuerte (investigación)](../upgrades/fort-wood.md), [Flechas incendiarias](../upgrades/flaming-arrow.md), [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md), [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md)
- **Construirlo desbloquea:** [Herrería](blacksmith.md), [Aserradero](sawmill.md), [Almacén](warehouse-stone.md), [Molino de viento](windmill.md), [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Constrúyela pronto: casi todos los edificios económicos posteriores la necesitan.
- Los muros se investigan por orden: [Mejora a muro fortificado](../upgrades/stockade-to-unaligned-wall.md), luego [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md) y por último [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md).
