---
title: Minimapa
order: 50
translation-of: a2500c757276
---

# Minimapa <!-- #minimap -->

![El panel del minimapa, con sus cuatro botones en arco y un punto rojo de alerta](shot:hud-minimap)

El panel redondo de la esquina inferior derecha contiene un mapa de toda la zona jugable, con el norte arriba.

## Qué muestra <!-- #what-it-shows -->

- **El terreno:** la imagen propia del mapa. Con el tiempo activado, también se ven en él la nieve y el hielo.
- **La niebla de guerra:** donde no ve ninguna de tus unidades, el mapa está más oscuro (con la niebla de guerra activada; consulta [Niebla de guerra](help:mechanic/fog-of-war)).
- **Las unidades y los edificios,** como cuadraditos del color de su jugador; los edificios son más grandes. Los árboles y otros recursos neutrales son de color verde oscuro; un bosque se ve como una mancha verde oscura, un punto por cada punto del minimapa, blanca cuando los árboles están nevados.
- **Los enemigos en la niebla:** las unidades enemigas que no puedes ver no se muestran; los edificios enemigos aparecen donde los viste por última vez.
- **Un enemigo disfrazado** aparece en tu propio color, tal como lo ves tú.

Un mapa que no es cuadrado se coloca en el centro del cuadrado, con franjas oscuras a los lados, como en el original.

## El marcador de la cámara <!-- #the-camera-marker -->

Una flecha blanca está donde está la cámara y señala hacia donde mira.

## Mover la cámara <!-- #moving-the-camera -->

- **Haz clic** en el minimapa: la cámara va a mirar ese punto. Se desliza hasta allí en un tercio de segundo, más o menos; con **Ajuste automático de cámara** activado ([opción](help:option/cameraSnapping)) salta al instante.
- **Mantén pulsado y arrastra** en el minimapa: la cámara sigue al ratón.
- Un clic en las franjas oscuras de un mapa no cuadrado va al borde más cercano.

Un clic en el minimapa nunca selecciona ni ordena nada.

## Los cuatro botones <!-- #the-four-buttons -->

Los cuatro arcos que rodean el mapa son botones. Un arco con el **borde verde** está activado.

| Arco | Botón | Qué hace |
|---|---|---|
| Izquierdo | **Unidades militares** | Muestra u oculta los soldados en el mapa. |
| Inferior | **Unidades civiles** | Muestra u oculta los campesinos y otros civiles. |
| Derecho | **Recursos** | Muestra u oculta los árboles, las minas y otros recursos. |
| Superior | **Actividad de los campesinos** | Abre los tubos de [actividad de los campesinos](peasant-activity.md) sobre el minimapa. Cada clic avanza un paso: cerrado, el tubo de los campesinos ociosos, los cinco tubos, cerrado. |

Los datos del juego determinan a qué grupo pertenece cada cosa. Ocultar un grupo solo despeja el mapa; en la partida no cambia nada.

## Señales <!-- #pings -->

Un **anillo blanco que se encoge** sobre un lugar durante un segundo y medio muestra adónde te acaba de llevar una tecla: una [tecla de selección](../../controls/selection.md#selection-keys) (V, I, B...) o **Inicio** (la última alerta).

## Alertas <!-- #alerts -->

Los datos del juego te avisan en el minimapa:

- **un cuadrado que parpadea:** algo que ocurre en ese lugar durante unos segundos, por ejemplo, una de tus unidades atacada (rojo);
- **círculos que se cierran:** anillos que se encogen uno tras otro sobre un lugar, por ejemplo, un edificio en llamas (naranja) o algo avistado por un explorador o una torre (verde).

El color lo elige el script: rojo, naranja, verde, amarillo, blanco, azul o el color de un jugador. **Inicio** lleva la cámara por turno a los cuatro últimos lugares de alerta, empezando por el más reciente.

> wkbai: se conservan las dos alertas por script del original; no se midieron su tamaño y su velocidad exactos en el minimapa del original.

## Marcadores de objetivos <!-- #objective-markers -->

En los tutoriales y algunos niveles de la campaña, un **anillo dorado que palpita** marca el lugar al que se refiere un objetivo, o sigue a la unidad de la que trata.

## En una grabación <!-- #in-a-replay -->

Una grabación marca sus sucesos en el minimapa durante un rato con los iconos del propio juego: espadas cruzadas para una batalla, una máquina de asedio, una espada para una incursión, un edificio para un asentamiento nuevo, un fuego que titila para un edificio destruido, una cruz roja que parpadea para un jugador derrotado. El icono de un combate palpita mientras este dura. Consulta [Controles de la grabación](replay-controls.md).
