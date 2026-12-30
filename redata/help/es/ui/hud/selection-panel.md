---
title: Panel de selección
order: 30
translation-of: 23a471581f1c
---

# Panel de selección <!-- #selection-panel -->

![El panel de selección con un lancero seleccionado](shot:hud-selection-panel-soldier)

El panel redondo de la esquina inferior izquierda muestra la **primera** unidad o el primer edificio de la selección. Si seleccionas una formación tuya, el [selector de formación](command-panel.md#formation-buttons) con sus cuatro formas ocupa la ventana, como en el juego original; con él solo se muestra la línea de la formación [encima del panel](#over-the-panel). En una grabación, donde el selector no admite órdenes, y con la formación de otro jugador, una formación de un solo tipo muestra a uno de sus miembros (su imagen, sus puntos de vida y sus valores), y una formación de varios tipos, una figura de cada tipo, una junto a otra y algo superpuestas, todas girando. Sin nada seleccionado, muestra **lo que haya bajo el ratón**, tuyo o del enemigo, así que puedes evaluar a un soldado enemigo con solo señalarlo.

Los [botones de órdenes](command-panel.md#knuckle-buttons) de la selección rodean el borde del panel.

## El retrato <!-- #the-portrait -->

La ventana del panel muestra la unidad o el edificio como un pequeño modelo 3D que gira despacio (una vuelta cada 12 segundos) en el centro del rosetón de vidrio. Un soldado se centra por su cuerpo, para que una lanza larga o un estandarte no lo desplacen. La propia ventana está dibujada como una vidriera.

> wkbai: el retrato y el vidrio necesitan los gráficos mejorados; con el renderizador básico, la ventana muestra solo la ilustración del panel.

## Puntos de vida <!-- #hit-points -->

Bajo el corazón: **puntos de vida actuales / puntos de vida máximos**, por ejemplo «45/60». En un edificio son su solidez, que baja a medida que se daña y arde.

## Nombre, edad y enemigos abatidos <!-- #name-age-and-kills -->

wkbai pone nombre a los soldados cuyo historial guarda:

- **el nombre,** bajo la imagen de la unidad en la ventana, con una sombra para que se lea sobre el vidrio. Un **héroe** lleva el nombre en dorado y, debajo, «al nacer, ...» con su nombre de nacimiento;
- bajo los puntos de vida, **su edad y sus enemigos abatidos**: «Edad: 4:12, 7 abatidos +2». La edad va en minutos de juego; en días si están activados el día y la noche, o en años (a partir de 25) con las estaciones. «+2» cuenta los edificios que ha destruido.

La edad es siempre la edad completa de la unidad: una partida guardada la conserva. Una unidad de una partida guardada antes de que wkbai llevara estos historiales cuenta como nacida al empezar la partida.

Los campesinos no tienen historial. Consulta [Historial de las unidades y héroes](help:mechanic/unit-history).

## Experiencia <!-- #experience -->

La experiencia de un soldado llena un **arco de 16 segmentos iluminados** alrededor del lado derecho de la ventana. Cada segmento representa una decimosexta parte de la experiencia máxima que puede ganar.

## Las filas de valores <!-- #the-stat-rows -->

Las filas de la izquierda, cada una con un icono y un número, dependen de lo que se muestre:

| Se muestra | Filas |
|---|---|
| **Un soldado** | Escudo: su armadura frontal. Espada: su daño cuerpo a cuerpo (se omite en una unidad que solo dispara). Arco: su daño a distancia, si lo tiene. |
| **Un mercader** | Las mercancías y el oro que lleva. |
| **Un campesino o una carreta** | La comida, la madera, el oro y la piedra que lleva. |
| **Un edificio** | Solo los puntos de vida. |

**Mejoras:** cuando tu investigación de armaduras o armas aumenta el valor de un soldado, el número muestra su parte: «8+2» son 8 propios y 2 de la mejora.

## Encima del panel <!-- #over-the-panel -->

Una línea corta justo encima del panel:

- **una formación** (o uno de sus miembros): «Formación: 212 abatidos · héroes: Sigurd the Valiant»;
- **varias unidades seleccionadas:** la que más enemigos ha abatido, «Mejor unidad: Sigurd the Valiant, 64 abatidos».

## Lo que no muestra <!-- #what-it-doesnt-show -->

Un enemigo disfrazado (un espía vestido como uno de tus campesinos) no muestra nada: el panel lo delataría.

![El panel con un campesino que lleva madera](shot:hud-selection-panel-peasant)
