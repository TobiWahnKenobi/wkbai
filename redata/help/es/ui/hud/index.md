---
title: La pantalla de juego
order: 10
translation-of: b824286c97cd
---

# La pantalla de juego <!-- #the-in-game-screen -->

![La pantalla completa en una escaramuza, con un campesino seleccionado](shot:hud-overview)

El campo de batalla ocupa toda la ventana. La interfaz se reparte por los bordes, de modo que el centro queda libre para la vista.

## Las partes <!-- #the-parts -->

| Dónde | Qué | Página |
|---|---|---|
| A lo largo del borde superior | **La barra superior.** A la izquierda: Ajustes, Objetivos de la misión, Diplomacia mundial, Diplomacia y Tributos. A la derecha: tu color, la población, la comida, la madera y el oro. | [Barra superior](top-bar.md) |
| Bajo la barra superior, a la izquierda | **La línea de velocidad:** la velocidad del juego o «En pausa». | [Barra superior](top-bar.md#game-speed-line) |
| Bajo la barra superior, a la derecha | **La línea meteorológica:** la hora del día, la estación, el tiempo y la temperatura, si están activados. | [Barra superior](top-bar.md#weather-line) |
| Arriba a la derecha, bajo los recursos | **El indicador de viento:** de dónde viene el viento y con qué fuerza, si hay viento en la partida. | [Barra superior](top-bar.md#wind-gauge) |
| Bajo la barra superior, en el centro | **Avisos:** noticias diplomáticas y tributos, en el color del jugador correspondiente. | [Chat y avisos](chat.md#notices) |
| Arriba a la izquierda | **El menú de construcción** (con un constructor seleccionado) o **los botones de entrenamiento e investigación** (con un edificio seleccionado). | [Botones de órdenes](command-panel.md) |
| Abajo a la izquierda | **El panel de selección:** la unidad o el edificio seleccionado girando en su ventana, sus puntos de vida, su nombre y sus valores, con los botones de órdenes alrededor del borde. | [Panel de selección](selection-panel.md) |
| Abajo a la izquierda, en el panel de selección | **El selector de formación** (con una formación seleccionada). | [Botones de órdenes](command-panel.md#formation-buttons) |
| Abajo a la derecha | **El minimapa** con sus cuatro botones y, encima, los tubos de **actividad de los campesinos**. | [Minimapa](minimap.md), [Actividad de los campesinos](peasant-activity.md) |
| A la izquierda, a una décima parte de la altura desde arriba | **Líneas de chat** (multijugador). | [Chat y avisos](chat.md) |
| En el campo de batalla | Anillos de vida, barras de vida de los edificios, nombres de héroes, círculos de alcance, banderas de órdenes. | [En el campo de batalla](world-markers.md) |
| En cualquier parte | **Ventanas:** textos e instrucciones del juego, objetivos de la misión, las ventanas de diplomacia, las estadísticas y la cronología. | [Ventanas de texto](text-windows.md), [Ventanas de diplomacia](diplomacy-window.md), [Estadísticas y cronología](chronicle.md) |

El propio puntero del ratón cambia según lo que haría un clic derecho: consulta [Cursores](cursors.md).

## Descripciones emergentes <!-- #tooltips -->

Deja el ratón un momento sobre cualquier botón y una descripción emergente te dirá su nombre. Los botones de órdenes explican por qué no se pueden usar en ese momento (por ejemplo, que falta oro), con las palabras de los datos del juego.

## Ocultar la interfaz <!-- #hiding-the-interface -->

**F3** (acción de teclado [Mostrar u ocultar la interfaz](../../controls/keys.md#windows-and-tools)) oculta la barra superior, los dos paneles inferiores, el minimapa, los botones de órdenes, las barras de vida y los nombres de los héroes. Púlsala otra vez para que vuelvan. Las ventanas abiertas, como las estadísticas, se quedan. Sirve para hacer capturas de pantalla o contemplar una batalla.

## Cuando la interfaz está bloqueada <!-- #when-the-interface-is-locked -->

Durante algunas escenas de la campaña y de los tutoriales (una introducción, un final), el script del nivel desactiva la interfaz:

- desaparecen la barra superior y los paneles;
- el juego no atiende a clics ni teclas, así que no puedes seleccionar, dar órdenes ni mover la cámara;
- **Esc** sigue abriendo el menú de la partida, y la ventana de la propia escena sigue admitiendo clics, de modo que su botón Aceptar te devuelve la interfaz.

Una grabación nunca se bloquea.

## Fotogramas por segundo <!-- #frames-per-second -->

Con **Mostrar los fps** activado ([opción](help:option/showFps)), un pequeño recuadro oscuro bajo la línea de velocidad muestra los fotogramas por segundo y el tiempo por fotograma («60 FPS 16,40 ms (p99 18,20)»). La segunda cifra es el tiempo medio por fotograma; p99 es el tiempo de los fotogramas más lentos.

## Control por agente <!-- #agent-control -->

Cuando un jugador tiene activado el control por agente, todos los jugadores ven un rótulo dorado arriba en el centro: «[AGENTE] Control por agente activado para:» y los nombres. Consulta [Herramientas de desarrollo y trucos](../../controls/developer-tools.md#agent-control).

## Tamaño de la pantalla <!-- #screen-size -->

La interfaz está pensada para una ventana de 1024 píxeles de ancho o más. En una ventana más estrecha, la barra superior se encoge para caber. **Tamaño de la interfaz**, en las opciones, cambia la escala de toda la interfaz para pantallas de alta resolución.

> wkbai: se conserva la disposición del original, con añadidos propios de wkbai: la línea de velocidad y la meteorológica, los nombres de las unidades y sus enemigos abatidos, el retrato que gira, las barras de vida de los edificios y las cifras en color de la actividad de los campesinos.
