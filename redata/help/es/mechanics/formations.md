---
title: Formaciones
order: 90
translation-of: b14d96dd7a54
---

# Formaciones <!-- #formations -->

Ocho o más soldados de un mismo tipo pueden formar un bloque. Una formación se mueve unida, lucha unida y reparte los golpes que recibe. Cómo dar la orden se explica en [la orden Formar](../commands/formation.md); esta página trata de las reglas.

## Formar <!-- #forming-up -->

- **Al menos 8** unidades. En una formación se pueden mezclar infantería y caballería, arqueros y piqueros ([formaciones mixtas](#mixed-formations)).
- **Cuatro formas:** línea, columna, círculo y cuña. La cuña es solo para unidades pesadas.
- **Unirse:** más unidades del tipo pueden [unirse](../commands/join-formation.md) a una formación, que se recompone con ellas.
- **Disolverse:** una formación que baja de **8** miembros se deshace en unidades sueltas.

| Forma | Cómo se coloca |
|---|---|
| **Línea** | al menos dos filas, de hasta 12 cada una |
| **Columna** | unas diez filas de fondo, estrecha |
| **Cuña** | uno en la punta, luego 2, 3, 4 ... |
| **Círculo** | anillos que miran hacia fuera; el radio del anillo exterior es de 12 m o más |

## Bonificaciones <!-- #bonuses -->

Una formación multiplica el ataque y la armadura de sus miembros y cambia la velocidad a la que marchan:

| Forma | Ataque | Armadura | Velocidad (a pie / a caballo) | Reparte un golpe con | Daño total recibido |
|---|---|---|---|---|---|
| Línea | ×1,2 | ×1,2 | −10 % / −10 % | los 5 más cercanos | 60 % |
| Columna | ×0,7 | ×0,5 | +40 % / ±0 | los 2 más cercanos | 20 % |
| Cuña | ×1,5 | ×0,5 | ±0 / +10 % | los 4 más cercanos | 40 % |
| Círculo | ×1,0 | ×1,5 | ±0 / ±0 | los 8 más cercanos | 80 % |

- **Una armadura por encima de 1 protege más:** la armadura se resta del ataque, así que una armadura de ×1,5 quita a cada golpe la mitad más.
- **Daño compartido.** Un golpe de más de 4 puntos de vida a un miembro formado no lo encaja solo ese miembro: la parte indicada se reparte por igual entre los miembros más cercanos, incluido el golpeado. Una línea que recibe un golpe de 10 pierde 6 puntos de vida en total, 1,2 cada uno entre 5 hombres. Una formación que aún no está formada (que todavía se está colocando) no reparte.
- **El primer golpe de la cuña** causa el triple de daño, una vez por cada orden de cuña.
- **La infantería pesada en círculo** sufre un 30 % menos por los proyectiles, y un círculo responde a los ataques desde cualquier lado.
- **La experiencia** es la media de la formación para todos los que están por debajo de ella ([experiencia](experience.md)).

## Luchar <!-- #fighting -->

- **Con la orden de atacar**, una formación marcha en bloque hacia su objetivo y ataca en cuanto llega: cada miembro elige una víctima a menos de 40 m y va a por ella, a caballo o a pie si aún no la tiene a su alcance. A cada miembro que todavía no tiene víctima propia se le asigna una, así que lucha toda la formación, tanto en línea o columna como en cuña, no solo los primeros en llegar al contacto. Cada 2,5 segundos se llama a los rezagados que están a más de 30 m, y cuando termina el combate, el bloque se recompone donde está.
- **Sin orden**, una formación de combate cuerpo a cuerpo no carga contra lo que se acerca. Reacciona a los golpes:
  - un golpe en el **frente** de un miembro (o en cualquier parte de un círculo) hace que toda la formación responda;
  - un golpe en el **flanco o la retaguardia** de un miembro hace que ese miembro deje la formación y luche solo; a los 5 segundos, el resto de la formación se suma también al combate. El miembro vuelve a la formación cuando queda inactivo.
- **Las formaciones de tiro** disparan desde sus puestos y nunca salen del bloque para disparar. Mientras están paradas, disparan a todo lo que tienen a su alcance y no hacen caso de No disparar. Si las atacan cuerpo a cuerpo, responden.
- **La carga de una cuña** funciona igual: los jinetes de la punta golpean primero y los demás se suman en unos segundos, también cuando la cuña tiene la orden de moverse a través del enemigo.
- **Cabalgar entre el enemigo:** un jinete que acaba entre soldados enemigos, por ejemplo después de que una cuña atraviese una línea de lanzadores de jabalina u otros hostigadores, lucha contra ellos en vez de quedarse parado en medio.
- **Tras cambiar de formación**, la formación cuenta como inactiva en cuanto se ha colocado, así que los arqueros y otras tropas de tiro que la integran vuelven a disparar a los enemigos que ven.
- **Las tropas ligeras en formación no hostigan.**
- **Los miembros malheridos** (con el 15 % de sus puntos de vida o menos) se van y corren a casa.
- No hay moral: una formación no huye en desbandada.

## Moverse <!-- #moving -->

- Una formación marcha a tres cuartos del paso de su miembro más lento, para que los rezagados puedan alcanzarla.
- Un **círculo** no puede moverse. No acepta órdenes de marchar, seguir, proteger ni atacar: cambia antes su forma. Solo lucha contra enemigos a menos de 8 m.
- En terreno accidentado, algunos miembros pueden perder su puesto un rato y luego alcanzar al resto.

## Formaciones mixtas <!-- #mixed-formations -->

En el original, una formación mixta tomaba la separación de la primera unidad que hubiera y colocaba a cada miembro donde estuviera en ese momento, así que los arqueros acababan en la primera fila y los caballeros se apretaban contra los lanceros.

Con las **Formaciones mixtas mejoradas** de wkbai (activadas de forma predeterminada, [la opción](../options/controls/mouse.md#improved-mixed-formations)):

- la separación entre los puestos se adapta al miembro más ancho, pero nunca a más de 25 m del centro, para que los extremos sigan en el combate;
- en una línea, una columna o una cuña, los jinetes ocupan los lados, las tropas de combate cuerpo a cuerpo, las filas delanteras, y los arqueros y mosqueteros, la retaguardia;
- si la formación tiene un objetivo a su alcance se decide para cada clase de miembro, y cuando la formación recibe la orden de luchar, sus arqueros y mosqueteros disparan en vez de desenvainar la espada.

En ambos casos, el miembro más lento marca el paso de la formación.

![Una línea de hombres de armas resistiendo a la caballería, con un círculo detrás](shot:mech-formations-line-orb)

> **wkbai.** En versiones anteriores de wkbai solo luchaban los tres primeros miembros de una formación mientras los demás miraban; ahora luchan todos, como en el original.
