---
title: Aserradero
order: 10
translation-of: ab7a6f89d118
---

# Aserradero

<!-- gen:icon -->
![Aserradero](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 25 oro |
| Tiempo de construcción | 50 s |
| Solidez (estado del edificio) | 400 |
| Coste de reparación | 300 madera, 25 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El aserradero mejora tu producción de madera y, como el molino de viento, convierte tu casa señorial en el torreón renacentista.

## Efecto <!-- #what-it-does -->

- **Duplica la madera.** Un leñador que pasa a menos de 40 m del aserradero cuando va a entregar duplica su carga; ×2,5 con el [aserradero avanzado](../upgrades/advanced-sawmill.md). Al seleccionar el aserradero se ven los 40 m. El trabajador pasa primero por él, y eso lleva tiempo, así que en conjunto la producción crece alrededor de una cuarta parte (con el aserradero a 30 m del almacén).
- **Torreón renacentista:** el primer molino de viento o aserradero que terminas convierte tu casa señorial en el torreón renacentista.
- El campesino que lo construye se pone enseguida a talar el árbol más cercano.

## Defensa <!-- #defence -->

- **Solidez:** 400.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Casa de los gremios](guildhall-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construirlo desbloquea:** [Observatorio](observatory.md), [Fuerte (investigación)](../upgrades/fort-wood.md), [Caballería pesada: Barda de malla](../upgrades/heavy-cavalry-mail-barding.md), [Infantería pesada: Cota de malla](../upgrades/heavy-infantry-chainmail.md), [Infantería pesada: Acero forjado en capas](../upgrades/heavy-infantry-pattern-welded-blade.md), [Arnés de caballo](../upgrades/horse-harness.md), [Caballería ligera: Barda de malla](../upgrades/light-cavalry-mail-barding.md), [Caballería ligera: Armas con punta de acero](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infantería ligera: Armadura de cuero endurecido](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Investiga el [aserradero avanzado](../upgrades/advanced-sawmill.md) en la universidad para obtener más.
- Constrúyelo entre el bosque y el lugar donde entregan los leñadores.
