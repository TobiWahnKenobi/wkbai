---
title: Colocar edificios
order: 60
translation-of: dbfdfb4d87b3
---

# Colocar edificios <!-- #placing-buildings -->

![Un cuartel en el momento de colocarlo: la huella verde, su anillo de alcance](shot:controls-placement-valid)

## Empezar <!-- #starting -->

Selecciona uno o más campesinos (u otros constructores) y haz clic en un edificio del [menú de construcción](../ui/hud/command-panel.md#build-menu), arriba a la izquierda.

## La vista previa <!-- #the-preview -->

El edificio sigue al ratón por el suelo, ajustado a las casillas de 5 m del mapa, y se muestra **tal como quedará terminado**:

- **verde:** puede estar ahí;
- **rojo:** no puede;
- **cuadrados en el suelo:** uno por cada casilla que ocupa, cada uno verde o rojo, para que veas qué casillas estorban;
- **anillos de alcance:** algunos edificios muestran hasta dónde llega lo que hacen.

## Girarlo <!-- #turning-it -->

- **[** lo gira un cuarto de vuelta hacia un lado, **]** hacia el otro.
- Son las dos teclas a la derecha de la P, tenga lo que tenga ahí tu teclado (Ü y + en un teclado alemán).
- Cada edificio que eliges empieza sin girar. Acciones de teclado: [Girar a la izquierda o a la derecha el edificio que se coloca](keys.md#selection-and-orders).

## Colocarlo <!-- #placing-it -->

- **Clic derecho:** se ponen los cimientos y los constructores seleccionados van a levantarlo.
- **Mayús + clic derecho:** los constructores lo añaden a su cola y tú sigues colocando: otro clic derecho pone uno más del mismo tipo.
- **Ctrl + clic derecho:** lo construyen primero, y tú también sigues colocando.
- **Clic izquierdo:** dejas de colocar sin construir nada.

## Por qué no puede ir ahí <!-- #why-it-cant-go-there -->

![Una vista previa en rojo con el recuadro «No se puede construir aquí»](shot:controls-placement-refused)

Donde no se admite, un recuadro rojo oscuro bajo el cursor dice por qué, con las palabras del propio juego:

- el sitio está ocupado (otro edificio, un árbol, una unidad que estorba);
- el terreno no es del tipo adecuado (agua, por ejemplo) o es demasiado empinado;
- se superpone a un edificio vecino;
- debe estar **unido a una ciudad**: los edificios urbanos van dentro de las murallas de una ciudad, la que rodea tu casa señorial, torreón, castillo o palacio, o pegados a ellas;
- debe estar **lejos de cualquier ciudad** (un nuevo centro de aldea);
- un muro nuevo cruzaría una puerta fortificada, o un edificio rural quedaría dentro de las murallas.

## Granjas y suelo fértil <!-- #farms-and-fertile-soil -->

Mientras colocas una granja, una descripción emergente valora el suelo que tiene debajo: árido, normal o fértil, con su fertilidad en porcentaje (de 50 a 150 %). Consulta [Agricultura](help:mechanic/farming).

## Trazar un muro <!-- #laying-a-wall -->

Un muro (empalizada, muro fortificado, muro almenado, muralla) se traza arrastrando:

- **Mantén pulsado el botón derecho** donde empieza el muro, arrastra hasta donde debe acabar y suelta.
- **Recto:** si arrastras a lo largo de una fila o columna de casillas, sale un solo tramo recto.
- **Con esquina:** si te apartas de esa línea al arrastrar, el muro gira una vez, en ángulo recto. El primer tramo sigue el lado más largo de tu arrastre, en el giro se levanta una pieza de esquina y el segundo tramo llega hasta la casilla bajo el cursor.
- **La vista previa** muestra todas las piezas, también la esquina, cada una en verde o rojo. Una pieza roja no se coloca; las demás sí.
- **Los constructores** hacen las piezas en orden, desde el principio, pasando por la esquina, hasta el final. Mayús y Ctrl funcionan como con cualquier edificio.

## Muros alrededor de una ciudad <!-- #walls-round-a-city -->

Cuando un edificio urbano hace crecer una ciudad, la vista previa muestra los postes con estandarte del nuevo tramo de empalizada que lo rodeará, sobre casillas verdes. Los muros antiguos que quedarían dentro de la ciudad desaparecen de la vista previa: se derribarán.

## Una puerta en un muro <!-- #a-gatehouse-in-a-wall -->

Una puerta fortificada se construye en un muro, como en el original:

- **Apunta a tu muro.** Lleva la puerta sobre un tramo recto de tu propio muro. La vista previa salta a la pieza de muro que hay bajo el cursor, aunque el punto del suelo al que apuntas quede una o dos casillas detrás, y orienta la puerta a lo largo del muro.
- **Colócala.** Las piezas de muro que quedan debajo desaparecen de la vista previa; una vez colocada, ya no están, y los extremos del muro se unen a la puerta.
- **Dónde no puede ir:** sobre la esquina de un muro, encima de otra puerta fortificada, atravesada en un tramo de cimientos de muro o en el muro de otro jugador.

> wkbai: la vista previa, los cuadrados de la huella, el recuadro de rechazo y los cuartos de vuelta siguen al original. Que un muro arrastrado gire una vez con una esquina en ángulo recto es propio de wkbai. Las reglas de la ciudad son las del original, leídas de su código.
