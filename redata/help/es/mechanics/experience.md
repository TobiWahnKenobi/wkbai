---
title: Experiencia
order: 80
translation-of: 9a70a898a59f
---

# Experiencia <!-- #experience -->

Las unidades mejoran luchando. Cada unidad tiene un valor de **experiencia** que empieza en 0 y crece hasta el máximo de su tipo. El panel de selección lo muestra como un arco de 16 segmentos alrededor del retrato de la unidad ([panel de selección](../ui/hud/selection-panel.md)).

## Cómo se gana <!-- #how-it-is-gained -->

| Acción | Experiencia ganada |
|---|---|
| un golpe cuerpo a cuerpo que acierta | 0,008 |
| una flecha o jabalina disparada | 0,016 |
| una bala disparada | 0,008 |
| un disparo de máquina de asedio, una flecha incendiaria, metralla, un cohete | 0,02 |
| un golpe a un [muñeco de entrenamiento](../buildings/training-dummy.md) | 0,0025 |

El **máximo** es 0,75 para las tropas sencillas del principio (lanceros, arqueros, lanzadores de jabalina, exploradores, mercenarios y similares), 1 para la mayoría de las demás y 1,15 para unas pocas grandes unidades y héroes. Al llegar al máximo se deja de ganar.

## Efecto <!-- #what-it-does -->

- **Cuerpo a cuerpo:** la experiencia añade esa parte del ataque de la unidad a cada golpe. Con 0,75, un golpe causa un 75 % más antes de la armadura; con 1, el doble.
- **Proyectiles:** la experiencia hace que los disparos caigan más cerca del blanco. Con toda la experiencia, la dispersión de un arquero a la distancia máxima baja de 3 m a 2,25 m; la de un mangonel o un trabuquete se reduce a la mitad. No aumenta el daño del proyectil.
- **En formación**, cada miembro lucha con su propia experiencia o con la media de la formación, la que sea mayor ([formaciones](formations.md)).

## Muñeco de entrenamiento <!-- #training-dummy -->

Un [muñeco de entrenamiento](../buildings/training-dummy.md) (disponible cuando tienes un cuartel) permite que los soldados ganen experiencia sin combatir:

- **De cuatro en cuatro.** Un muñeco tiene cuatro puestos, dos delante y dos detrás. Una quinta unidad enviada allí va al muñeco más cercano con un puesto libre a menos de 350 m, o espera.
- **Solo hasta la mitad.** El entrenamiento se detiene en la mitad de la experiencia máxima de la unidad; el resto hay que ganarlo en combate.
- Usa [Entrenarse](../commands/train.md), o fija el punto de reunión de un cuartel en un muñeco para que los nuevos reclutas se entrenen enseguida.

![El arco de experiencia del panel de selección, de un caballero veterano](shot:mech-experience-arc)

> **wkbai.** wkbai cuenta además las bajas y la edad de cada unidad, le pone nombre y convierte en héroes a los mejores combatientes: consulta [historial de unidades y héroes](unit-history.md). Eso no cambia su forma de luchar.
