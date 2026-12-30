---
title: Barra superior
order: 20
translation-of: 3c82bc8ee07b
---

# Barra superior <!-- #top-bar -->

![La barra superior: siete botones a la izquierda, los recursos a la derecha](shot:hud-top-bar)

La barra que recorre el borde superior tiene dos mitades. Los **botones** están en el extremo izquierdo, los **recursos** en el derecho, y en una pantalla ancha una banda de lacería celta llena el espacio entre ambos.

## Estadísticas y Cronología <!-- #statistics-and-timeline -->

Dos botones propios de wkbai están a la izquierda de los cinco, donde antes había lacería: el riel de los cinco empieza más a la izquierda y los incluye también.

- **Estadísticas** (un gráfico de barras) abre la [ventana de estadísticas](chronicle.md#statistics), como **F6**;
- **Cronología** (un reloj de arena) abre la [cronología](chronicle.md#timeline), como **F7**.

Un botón se ilumina bajo el ratón y sigue **iluminado** mientras su ventana está abierta. Haz clic en él otra vez (o pulsa la tecla) para cerrar la ventana. La descripción emergente indica la tecla, según esté fijada en la [asignación de teclas](help:controls/keys/rebind).

> wkbai: en el original no había estadísticas ni cronología durante la partida; en ese espacio solo había lacería.

## Los cinco botones <!-- #the-five-buttons -->

Los cinco botoncitos del original, de izquierda a derecha. Un botón está **en gris** cuando no se puede usar; hacer clic en uno gris no hace nada (el clic tampoco pasa al campo de batalla). Un botón **parpadea** cuando hay algo nuevo en su ventana, hasta que la abres. Cada descripción emergente dice lo que hace el botón, o por qué está en gris.

### Ajustes <!-- #settings -->

Abre el menú de la partida, como **Esc**: volver a la partida, guardar, cargar, reiniciar, opciones, salir. En un jugador, la partida queda en pausa mientras el menú está abierto. Consulta [el menú de la partida](help:ui/frontend/ingame).

### Objetivos de la misión <!-- #mission-objectives -->

Abre la [ventana de objetivos](text-windows.md#mission-objectives). Solo está iluminado en los niveles que tienen objetivos (los tutoriales); en los demás está en gris. Parpadea cuando se ha añadido un objetivo nuevo que aún no has mirado. Tecla: **O**.

### Diplomacia mundial <!-- #global-diplomacy -->

Abre el informe sobre la relación de cada jugador con todos los demás ([Diplomacia mundial](diplomacy-window.md#global-diplomacy)). Se ilumina cuando tienes una **taberna**.

### Diplomacia <!-- #diplomacy -->

Abre la [ventana Diplomacia](diplomacy-window.md#diplomacy), donde ofreces alianzas o declaras la guerra. Está iluminado si **Permitir diplomacia** estaba activado en la sala y hay al menos otro jugador. Parpadea cuando alguien te hace una oferta.

### Tributos <!-- #tributes -->

Abre la [ventana Tributos](diplomacy-window.md#tributes), para regalar comida, madera y oro. Necesita un **puesto comercial** y, además, que se permita la diplomacia o que la partida tenga equipos.

## Los recursos <!-- #the-resources -->

### Tu color <!-- #your-colour -->

Un pequeño estandarte de tu color de jugador, a la izquierda de los números.

### Población <!-- #population -->

Dos números, uno encima del otro:

- **arriba:** la población que tienes ahora;
- **abajo:** tu límite de población (el Límite de población de la sala, o el del nivel).

Cuando el número de arriba alcanza al de abajo, no puedes entrenar a nadie más hasta que alguien muera o suba el límite.

### Comida, madera y oro <!-- #food-wood-and-gold -->

Lo que tienes en reserva, redondeado a números enteros. Los campesinos lo aumentan cuando entregan en un edificio que admite su carga.

### La barra de comida <!-- #the-food-bar -->

Bajo el número de la comida, una barrita compara lo que come tu gente con lo que pueden alimentar tus granjeros:

- **dos colores, marrón y verde:** la parte marrón es lo que come tu gente; la verde, lo que tus granjas podrían alimentar además;
- **rojo que parpadea:** tu gente come tanto como producen tus granjeros, o más. Construye granjas o pon más campesinos en ellas.

El texto que hay encima se lee *comido / alimentado*, por ejemplo «38/60». Si no hay ninguna granja, no hay barra.

## Línea de velocidad <!-- #game-speed-line -->

Bajo el extremo izquierdo de la barra, una línea muestra la velocidad:

- **«Velocidad 1x»**, «Velocidad 2x», «Velocidad 0,5x»: la velocidad fijada con las teclas **+** y **−** del teclado numérico;
- **«(alcanzada: 1,6x)»** detrás, cuando el equipo no puede mantener esa velocidad en un mapa muy concurrido;
- **«En pausa»** mientras la partida está detenida (**P**).

En una grabación, los [controles de la grabación](replay-controls.md) sustituyen a esta línea.

> wkbai: el original tenía tres velocidades. wkbai duplica o reduce a la mitad la velocidad con cada pulsación, sin límite, y muestra la que alcanza de verdad.

## Línea meteorológica <!-- #weather-line -->

Bajo el extremo derecho de la barra, cuando la partida tiene activados el día y la noche, las estaciones, el tiempo o las mareas (propios de wkbai), una línea los resume, por ejemplo:

«14:20  Invierno (inclemente)  Nieve  −4 °C  Aguas heladas  Campos en barbecho»

- **la hora del día,** con el día y la noche;
- **la estación** («Estación seca» y «Estación lluviosa» en un [clima](../../mechanics/climate.md) monzónico o de selva tropical), con «(suave)» o «(inclemente)» cuando no es normal; **el tiempo** y, con los [tipos de niebla](../../mechanics/seasons-weather.md#the-kinds-of-fog) activados en la sala, también una niebla que cubre algunos lugares («Despejado, niebla matinal», «niebla marina», «nubes en los montes»); **la temperatura**;
- **«Crecida +1,2 m»** o **«Aguas bajas −0,8 m»** cuando los ríos han subido o bajado;
- **«Aguas heladas»** cuando el agua se ha helado lo bastante para caminar sobre ella;
- **«Campos en barbecho»** en invierno;
- **la marea,** en un mapa con mar abierto, por ejemplo «Sube la marea, pleamar en 1,5 h (marea viva)»: si sube o baja, las horas de juego hasta la próxima pleamar o bajamar, y «(marea viva)» o «(marea muerta)» cerca de las mareas más grandes y más pequeñas ([Mareas](../../mechanics/tides.md)).

La línea puede llevar algunas notas más del mismo tipo (por ejemplo, granjeros que pasan el invierno a cubierto). Consulta [Estaciones y tiempo](help:mechanic/seasons-weather) para saber qué efecto tienen.

## Indicador de viento <!-- #wind-gauge -->

Arriba a la derecha, bajo los recursos, cuando la partida tiene activado el [viento](../frontend/skirmish/wind.md) de la sala (propio de wkbai):

- **la esfera** gira con la cámara: su parte superior es hacia donde mira la cámara, y N, E, S y O marcan los lados del mapa (N es la parte superior del minimapa);
- **la flecha** señala hacia dónde sopla el viento, desde donde viene hasta donde va. Es más larga cuanto más fuerte es el viento: verde con viento ligero (hasta unos 5 m/s), amarilla hasta unos 11 m/s y roja con viento más fuerte;
- **bajo la esfera,** de dónde viene y su velocidad, por ejemplo «OSO 7 m/s», y el nombre del viento en la escala de Beaufort, de «calma» a «temporal duro»;
- **su descripción emergente** indica además la velocidad de la racha que sopla en ese momento y lo que hace el viento en la partida.

La opción [Indicador de viento (dirección y fuerza)](help:option/windGauge) lo oculta.
