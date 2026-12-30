---
title: Universidad
order: 10
translation-of: 0d1e66fdfd24
---

# Universidad

<!-- gen:icon -->
![Universidad](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 1000 madera, 400 oro |
| Tiempo de construcción | 200 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 1000 madera, 400 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La universidad es el centro de investigación renacentista: bombardas, cohetes de guerra, espionaje, la bayoneta y los molinos avanzados. Es cara (1000 de madera, 400 de oro) y no aparece en las sendas puras.

## Efecto <!-- #what-it-does -->

- **Investigación:** la bombarda, los cohetes de guerra, el espionaje, la bayoneta y los molinos avanzados (consulta la lista de abajo).
- **Palacio renacentista:** al terminarla, tu castillo se convierte en el palacio renacentista.

## Defensa <!-- #defence -->

- **Solidez:** 500.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](observatory.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](michael-statue.md) o [El Hombre de mimbre](wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Molino de viento avanzado](../upgrades/advanced-windmill.md), [Aserradero avanzado](../upgrades/advanced-sawmill.md), [Bombarda (investigación)](../upgrades/gunpowder.md), [Cohetes de guerra](../upgrades/rocketry.md), [Espionaje](../upgrades/espionage.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
- **Construirlo desbloquea:** [Mosquetero](../units/gunner.md), [Rotación de cultivos](../upgrades/crop-rotation.md), [Caballería pesada: Barda de placas](../upgrades/heavy-cavalry-plate-barding.md), [Infantería pesada: Armadura de placas](../upgrades/heavy-infantry-plate-armour.md), [Infantería pesada: Acero templado](../upgrades/heavy-infantry-tempered-steel-blade.md), [Caballería ligera: Armas perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md), [Caballería ligera: Barda de placas](../upgrades/light-cavalry-plate-barding.md), [Infantería ligera: Armas perforantes](../upgrades/light-infantry-armour-piercing-weapon.md), [Infantería ligera: Armadura de anillas](../upgrades/light-infantry-ringmail-armour.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Al construirla obtienes acceso inmediato a los [mosqueteros](../units/gunner.md). Las bombardas y las galeazas necesitan la [investigación de la bombarda](../upgrades/gunpowder.md).
- Al terminarla, además, tu castillo se convierte en el palacio renacentista.
