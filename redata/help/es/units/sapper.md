---
title: Zapador
order: 10
translation-of: 873e65f8e7b7
---

# Zapador

<!-- gen:icon -->
![Zapador](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 150 comida, 25 oro |
| Consumo de comida | 1 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Daño a edificios | 20 por golpe |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El zapador es el ingeniero del ejército. Construye máquinas de asedio ([arietes](battering-ram.md), [torres de asedio](siege-tower.md), [trabuquetes](trebuchet.md), [lanzacohetes](rocket-launcher.md)), [cercas de estacas](../buildings/palings.md) de madera, [muñecos de entrenamiento](../buildings/training-dummy.md) y minas explosivas, y repara máquinas sobre el terreno. Cuesta 150 de comida y 25 de oro en la [armería](../buildings/armoury-stone.md) y tiene 100 puntos de vida; sus propios golpes hacen 20 de daño a la solidez de los edificios.

## Habilidades <!-- #abilities -->

- **Mina explosiva:** tras investigar [Mina explosiva](../upgrades/explosive-mine.md) (100 de oro en la armería), cada zapador puede colocar una [mina](../buildings/explosive-mine.md), gratis y en medio segundo. Si coloca otra, la anterior desaparece, y si el zapador muere, también desaparece su mina.
- **[Mina explosiva](../commands/detonate-mine.md) (detonar):** el zapador enciende una mecha que llega hasta la mina. La explosión alcanza a todas las unidades y edificios a menos de 30 m, de cualquier bando, y les quita hasta 480 puntos de vida y 300 de solidez en el centro, menos cuanto más lejos. Después el zapador puede colocar otra.
- **[Desactivar](../commands/defuse-mine.md):** 5 segundos junto a cualquier mina bastan para retirarla.
- **[Reparar (unidad)](../commands/repair-character.md):** arregla máquinas de asedio, carretas y barcos, 3 puntos de vida cada vez por 1 de madera.
- **[Reparar (zapador)](../commands/sapper-repair.md):** acelera la construcción de tus cercas de estacas.
- **Las cercas de estacas** (20 de madera, 5 segundos de construcción) son una valla que ninguna unidad puede cruzar. Tus arqueros no retroceden ante el enemigo si tienen delante una cerca de estacas.

## Fuerte contra <!-- #strong-against -->

- **Muros y edificios**, gracias a las máquinas que construye y a sus minas.
- **Tropas apiñadas** que pasan por encima de una mina.

## Débil contra <!-- #weak-against -->

- **Cualquier soldado:** tiene 100 puntos de vida y armadura 5.
- **Tus propias tropas** cerca de su mina: la explosión no perdona a nadie.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construye:** [Mina explosiva](../buildings/explosive-mine.md), [Muñeco de entrenamiento](../buildings/training-dummy.md), [Cerca de estacas](../buildings/palings.md), [Ariete](battering-ram.md), [Torre de asedio](siege-tower.md), [Trabuquete](trebuchet.md), [Lanzacohetes](rocket-launcher.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Mina explosiva](../commands/detonate-mine.md)
- [Desactivar](../commands/defuse-mine.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Reparar (unidad)](../commands/repair-character.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Construir](../commands/build.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Reparar (zapador)](../commands/sapper-repair.md)
- [Terminar el edificio](../commands/finish-building.md)
- [Terminar el muro](../commands/finish-wall.md)
- [Reparar el muro](../commands/repair-wall.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Lleva zapadores con el ejército: las máquinas de asedio se construyen sobre el terreno, cerca de los muros que quieres derribar.
- Coloca una mina en una puerta o en un paso estrecho, aleja a tus hombres más de 30 m y hazla estallar cuando el enemigo esté encima.
- Rodea a tus arqueros con cercas de estacas para que la caballería no pueda alcanzarlos.
