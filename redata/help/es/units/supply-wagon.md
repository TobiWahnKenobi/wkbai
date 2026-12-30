---
title: Carro de suministros
order: 10
translation-of: 69f1cf69dbd0
---

# Carro de suministros

<!-- gen:icon -->
![Carro de suministros](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 150 madera |
| Consumo de comida | 1 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Velocidad | 3,3 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El carro de suministros es a la vez hospital de campaña y carro de munición. Cura con tu comida a las tropas heridas que lo rodean, rellena sus barras de carga y puede recoger sacos de recursos. Cuesta 100 de comida y 150 de madera, tiene 100 puntos de vida y es lento (velocidad 3,3); como otros carros, no puede entrar en bosques ni en terreno rocoso. Las flechas le hacen poco daño: solo recibe una cuarta parte.

## Habilidades <!-- #abilities -->

- **[Repartir raciones (carro de suministros)](../commands/supply.md):** el carro va hasta un aliado herido y, a partir de ahí, cada segundo cura 5 puntos de vida (unos 8 tras investigar [Cirugía](../upgrades/surgery.md)) a todos los aliados heridos a menos de 30 m. Cada cura te cuesta 1 de comida. Se detiene cuando no queda nadie herido cerca o se te acaba la comida. Se salta las máquinas de asedio, los elementales y otras unidades que no se pueden curar.
- **[Repartir raciones (formación)](../commands/formation-supply.md):** lo mismo para todos los heridos de una de tus formaciones.
- **Reabastecimiento:** tus unidades a menos de 25 m (50 m con [Logística](../upgrades/logistics.md)) reciben 10 de carga adicional cada 5 segundos, con lo que la munición de arqueros, mosqueteros y máquinas de asedio se repone mucho más deprisa. Una unidad con la orden [Reponer munición](../commands/resupply.md) se acerca a menos de 10 m del carro y allí también se cura.
- **[Recoger el saco de recursos](../commands/supply-wagon-pick-up-sack.md):** carga los bienes de los sacos (hasta 800) y los lleva a un almacén.
- **Cuando protege** a una unidad, cura a los aliados heridos a menos de 15 m de ella.

## Fuerte contra <!-- #strong-against -->

- Nada en combate (un golpe de 5).

## Débil contra <!-- #weak-against -->

- **Cualquier soldado**, y sobre todo la caballería. Es presa fácil: figura entre los mejores objetivos de la caballería pesada.
- **Las máquinas de asedio** también lo consideran su mejor objetivo.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Almacén](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Repartir raciones (formación)](../commands/formation-supply.md)
- [Repartir raciones (carro de suministros)](../commands/supply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Recoger el saco de recursos (carro de suministros)](../commands/supply-wagon-pick-up-sack.md)
- [Reponer munición](../commands/resupply.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- En una campaña larga, deja un carro de suministros justo detrás de una formación: así los soldados no tendrán que volver a casa para curarse ni se quedarán sin flechas.
- Vigila tu comida: cada punto de vida curado la consume.
- Protégelo con unos cuantos lanceros; si lo pierdes lejos de casa, el ejército se queda sin curación.
