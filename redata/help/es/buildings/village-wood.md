---
title: Aldea
order: 10
translation-of: 1cc0c5d39027
---

# Aldea

<!-- gen:icon -->
![Aldea](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera |
| Tiempo de construcción | 30 s |
| Solidez (estado del edificio) | 400 |
| Coste de reparación | 300 madera |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La aldea es un pequeño asentamiento de campesinos lejos de la casa señorial. Entrena campesinos y carretas, recibe las mercancías recogidas en los alrededores y las envía a casa en carreta. La mayoría de los demás edificios necesitan antes una aldea.

## Efecto <!-- #what-it-does -->

- **Almacén:** los campesinos que trabajan cerca entregan aquí en vez de volver andando a casa. Las mercancías se quedan en el almacén propio de la aldea.
- **Carreta:** cuando está terminada, la casa señorial más cercana le envía gratis una [carreta](../units/cart.md). La carreta lleva hasta 500 de una vez a tus reservas ([carga y entrega](../mechanics/resources.md#carrying-and-delivering)).
- **Entrena** campesinos y carretas.
- **Pérdidas:** si la destruyen con mercancías dentro, estas quedan en el suelo en sacos que pueden recoger los campesinos de cualquiera.
- **Línea de suministro:** [Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md) fija una ruta de carretas.

## Defensa <!-- #defence -->

- **Solidez:** 400.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 15 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** construir: [Castillo imperial](castle-celestial.md), construir: [Castillo pagano](castle-pagan.md), construir: [Castillo renacentista](castle-tech.md), construir: [Torreón imperial](keep-celestial.md), construir: [Torreón pagano](keep-pagan.md), construir: [Torreón renacentista](keep-tech.md), construir: [Casa señorial](manor.md), construir: [Palacio imperial](palace-celestial.md), construir: [Palacio pagano](palace-pagan.md), construir: [Palacio renacentista](palace-tech.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Campesino](../units/peasant.md), [Carreta](../units/cart.md)
- **Construirlo desbloquea:** [Cuartel](barracks-stone.md), [Iglesia](church-stone.md), [Puerto](dock-wood.md), [Casa de los gremios](guildhall-stone.md), [Árbol de mayo](maypole.md), [Tienda](shop-stone.md), [Establo](stables.md), [Granja normal](standard-farm.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Establecer una línea de suministro por tierra](../commands/set-up-overland-supply-route.md)
- [Borrar línea de suministro](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Construye aldeas junto a buenas tierras de cultivo, bosques o minas para ahorrar camino.
- Las carretas llevan las mercancías de la aldea a tus reservas: protege el camino.
- No dejes que una aldea se llene lejos de casa: si cae, el enemigo se queda con lo que guarda.
- Da acceso a la granja, el cuartel, el establo, la iglesia, el árbol de mayo, la casa de los gremios, la tienda y el puerto.
