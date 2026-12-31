---
title: Herramientas de desarrollo y trucos
order: 90
translation-of: dbccd16ab578
---

# Herramientas de desarrollo y trucos <!-- #developer-and-cheat-tools -->

Estas ventanas son para creadores de mods, probadores y curiosos. Muestran el estado de toda la partida y pueden cambiarlo, así que son **teclas de trucos**: solo funcionan

- en partidas de **un jugador**,
- no en una grabación,
- con **Modo trucos** activado en los ajustes de la escaramuza, o en un nivel abierto para editarlo.

En los demás casos las teclas no hacen nada. Son simples ventanas de herramientas: puedes moverlas y cambiar su tamaño. Como el [editor de mapas](#map-editor), aparecen en el [idioma](help:option/language) que hayas elegido, allí donde ese idioma tiene sus textos. Los nombres que vienen de los archivos del propio juego (objetos, propiedades, órdenes) se quedan como están en ellos.

## Ventana del servidor (Ctrl+F1) <!-- #server-window-ctrlf1 -->

Acción de teclado [Ventana del servidor](keys.md#cheat-keys-cheat-mode-only). La partida tal como la lleva el servidor, es decir, la verdadera, con niebla de guerra o sin ella:

- **Mensajes del servidor:** lo que ha comunicado el servidor.
- **Árbol de objetos (servidor):** todos los objetos de la partida, jugador por jugador.
- **Propiedades de objetos (servidor):** el objeto elegido en el árbol: sus valores (items), sus objetos asociados, sus órdenes y sus tareas.
- **Más ventanas**, por ejemplo las casillas del mapa.

Mientras está abierta, la ventana del servidor ocupa la pantalla en lugar del juego. **Ctrl+F1** la cierra siempre. (F1 sola abre la ayuda.)

## Depurador (F2) <!-- #debugger-f2 -->

Acción de teclado [Depurador](keys.md#cheat-keys-cheat-mode-only). La partida tal como la ve tu pantalla:

- **Mensajes del cliente**, **Árbol de objetos (cliente)** y **Propiedades de objetos (cliente)**, como arriba, para lo que sabe tu cliente. Un clic izquierdo en el campo de batalla elige el objeto que está bajo el ratón.
- **Cámara:** dónde está y adónde mira.
- **Colocar:** elige cualquier objeto de los datos del juego y ponlo para cualquier jugador.
- **Diagnóstico** y **Órdenes:** sus pestañas dan órdenes, crean unidades y levantan edificios.
- **Depuración de la interfaz del cliente:** los objetos dibujados, los fotogramas por segundo y los tiempos por fotograma, **Modo desarrollador** (selecciona cualquier cosa, muestra los objetos auxiliares del editor), el terreno activado o desactivado, la dirección del sol y el relieve del terreno.
- **Pruebas de ambiente** (en Depuración de la interfaz del cliente): elige **Incendio pequeño**, **Incendio grande (ruge)** o **Caída de un rayo** y haz clic en el mapa para provocarlo ahí (un clic derecho o Esc deja la herramienta; solo para el anfitrión y con los trucos activados); truenos por delante de la cámara a 0,3, 1, 2,5 o 6 km, sin rayo; los sonidos de animales y de aldea a petición (gaviota, búho, lobo, pájaro carpintero, pato, oveja, el romper de una ola, el crepitar de un fuego, la tala de leña, una campana de iglesia); y **Suena ahora**, lo que reproduce el [ambiente](../options/ambience.md) en este momento.

## Panel del entorno (F9) <!-- #environment-panel-f9 -->

Acción de teclado [Panel del entorno](keys.md#cheat-keys-cheat-mode-only). El día y la noche, las estaciones y el tiempo de wkbai tal como están ahora (la hora, la estación, el tiempo, la temperatura, las nubes, la lluvia, la nieve, la humedad, el hielo, el nivel del agua, la luna), con controles para cambiarlos en el acto. La dureza de una estación que fijes aquí (por ejemplo, un invierno duro) se aplica enseguida al año en curso, no solo a partir del próximo. **Tipos de niebla** activa o desactiva los [tipos de niebla](../mechanics/seasons-weather.md#the-kinds-of-fog) (con las estaciones activadas), y cuatro controles deslizantes debajo mantienen a una intensidad fija el tiempo de niebla, la niebla matinal, la niebla marina y las nubes en las colinas; del todo a la izquierda, vuelve a decidir el tiempo. Con las estaciones activadas, **Nubosidad** fija cuántas nubes hay, y **Bancos de nubes**, con qué desigualdad se reparten ([bancos y claros](../options/graphics/sky-weather.md#clouds)): 0 % es un cielo uniforme, 100 % la intensidad habitual y 200 % la máxima. **Base de las nubes** fija a qué altura están las nubes bajas (de 100 a 400 m), y **Desarrollo de las nubes**, cuánto crecen a lo alto (del 25 % al 200 % de lo habitual con ese tiempo; las nubes de tormenta conservan su propia altura). **Tiempo siguiente** muestra el tiempo que sigue a este (**Aún no sorteado** mientras está por decidir) y te deja elegirlo, en una partida con un [clima](../mechanics/climate.md); **Velos por delante** fija cuánto hay en el cielo de las nubes altas que llegan [antes de la lluvia](../options/graphics/sky-weather.md#clouds). Al mover un control deslizante, su valor queda fijo para todos los jugadores y se guarda con la partida; el botón de al lado (**Al azar**, **Según el aire**, **Según la hora** o **Según el tiempo**) vuelve a dejarlo en manos del tiempo. El viento puede venir de cualquiera de los 16 rumbos de la brújula. Abajo del todo, la [marea](../mechanics/tides.md): su nivel actual, si sube o baja, lo cerca que está de la marea viva y las horas que faltan para la próxima pleamar y bajamar; **Mareas** la activa o desactiva, y **Amplitud en costa abierta** fija para la partida la amplitud de la marea viva en una costa abierta.

## Tiempos de fotograma <!-- #frame-timings -->

**Ctrl+F12** (acción de teclado [Tiempos de fotograma](keys.md#windows-and-tools), sin necesidad de trucos): cuánto ha tardado cada fotograma en el procesador y en la tarjeta gráfica durante los últimos segundos, y la parte que corresponde a cada fase del fotograma. Sirve para averiguar qué frena un mapa grande.

La línea bajo las gráficas dice cómo llegan los tiempos de la tarjeta gráfica:

- **«Tiempos de GPU con 2 fotogramas de retraso»**: cuánto después de la imagen llegan; unos pocos fotogramas es lo normal. Cuando no ha llegado ninguno en más de 60 fotogramas, la línea se vuelve naranja: **«Sin tiempos de GPU nuevos desde hace ... fotogramas»**.
- **«... de ... fotogramas medidos»**: de cuántos fotogramas se tienen los tiempos de la tarjeta.
- **«omitidos, la GPU va demasiado retrasada»**: fotogramas sin tiempos, porque a la tarjeta aún le quedaban demasiados fotogramas anteriores por terminar.
- **«ilegibles»**: fotogramas cuyos tiempos la tarjeta no ha devuelto.
- **«pasadas por encima del límite»**: fases de un fotograma que se quedan sin tiempo de la tarjeta porque el fotograma tiene demasiadas o dibuja esa fase muchas veces. Una fase que nunca ha recibido ninguno muestra «-» en la tabla.

Las tres últimas solo aparecen cuando hay casos.

## Editor de mapas <!-- #map-editor -->

**F8** (acción de teclado [Editor de mapas](keys.md#windows-and-tools)) abre el editor de mapas sobre el nivel en curso, en partidas de un jugador y en un nivel abierto para editarlo (menú principal, Editores, Editor de mapas). Consulta [el editor de mapas](help:ui/editor).

## Control por agente <!-- #agent-control -->

wkbai puede dejar que un programa (un «agente», como un asistente de IA) juegue a través de la pantalla, si se activa en **Opciones > Control por agente**. Mientras está activado:

- la pantalla del propio agente tiene un rótulo y un marco, y todos los jugadores ven «[AGENTE] Control por agente activado para:» con los nombres en la parte superior de la pantalla;
- **Ctrl+Alt+F12** (acción de teclado [Control por agente: tomar el mando](keys.md#game)) le quita al agente el ratón y el teclado; púlsala otra vez para devolvérselos.

Consulta [Control por agente](help:option/agentControl).

