---
title: Pestaña Jugadores
order: 10
translation-of: 9d20ad93f9a0
---

# Pestaña Jugadores <!-- #players-tab -->

Quién juega en cada posición inicial del mapa: tú, un general IA o nadie. Cada posición tiene además un color y un equipo.

![La pestaña Jugadores con tres generales IA](shot:frontend-skirmish-players)

## Posiciones iniciales <!-- #start-positions -->

La lista de arriba a la izquierda tiene una fila por posición inicial del mapa, numeradas como en el mapa:

- **Tu posición** muestra tu nombre (o «Jugador humano») en naranja.
- **La posición de un general IA** muestra el nombre del general, o «General IA aleatorio» si el juego elige uno al empezar. Si has elegido una [IA Lua o los ministerios](#ai), aparece después entre corchetes.
- **Una posición vacía** muestra en gris «&lt;Plaza de general IA&gt;»: ahí no juega nadie, y los edificios y las unidades de esa posición se retiran al empezar la partida.
- **En el modo Valhalla,** la fila de cada jugador humano muestra además los puntos del ejército que ha reclutado.

Haz clic en una fila para seleccionar esa posición; los botones de debajo y la lista de generales actúan sobre ella. Un mapa nuevo te pone en la primera posición y pone generales IA aleatorios en todas las demás.

## Color <!-- #colour -->

La muestra de cada fila es el color de ese jugador. Un clic en ella pasa al siguiente de los ocho colores. Cada jugador necesita un color propio; si no, Empezar sigue en gris.

## Equipo <!-- #team -->

El número de cada fila es el equipo del jugador: con cada clic pasa por 1, 2, 3, 4 y «-» (sin equipo). Los jugadores de un mismo equipo son aliados entre sí y enemigos de todos los demás. Si no se elige ningún equipo, valen las alianzas del propio mapa. Un jugador sin equipo lucha solo.

## Jugador humano <!-- #human-player -->

Hace tuya la posición seleccionada. Solo puedes tener una posición: la que tenías antes queda vacía.

## Expulsar general IA <!-- #kick-ai-general -->

Vacía la posición del general IA seleccionado.

## Añadir general IA <!-- #add-ai-general -->

Pone un general IA aleatorio en la posición seleccionada, si está vacía o es la tuya.

## Niveles <!-- #tiers -->

Las tres barras sobre la lista de generales eligen qué nivel de general IA muestra: **Recluta** (el más fácil), **Veterano** o **Élite** (el más difícil).

## Generales IA <!-- #ai-generals -->

Los generales del nivel elegido, por su nombre, con **General IA aleatorio** en primer lugar. Un clic pone a ese general en la posición seleccionada (que pasa a ser de la IA si no lo era). La fila del general que ya está elegido ahí aparece resaltada. Tus propios generales del [Editor de generales IA](../general-editor.md) también aparecen en su nivel.

## IA <!-- #ai -->

Cuando está seleccionada una posición de la IA, el botón **IA** bajo la lista de generales muestra qué IA la juega. Un clic pasa a la siguiente:

- **Kingmaker (predeterminado):** el general juega solo con los scripts de IA del propio juego.
- **Ministerios:** la [IA de ministerios](../../../mechanics/ai-opponents.md#the-ministry-ai): el general actúa como un gobierno con departamentos por encima de los scripts.
- **Lua *nombre*** (wkbai trae **Advanced**; los mods pueden añadir más): los scripts Kingmaker siguen desarrollando la economía y decidiendo qué soldados entrenar, pero el script Lua decide dónde y cuándo ataca, defiende y se retira el ejército.
- **Lua *nombre* + Ministerios:** la IA Lua con los ministerios por debajo, a los que lee y dirige.

Cada posición de la IA tiene su propia elección, así que un general puede jugar con los ministerios y otro sin ellos. La lista de jugadores lo muestra tras el nombre: «[Ministerios]», «[Advanced]» o «[Advanced+Min]». Una IA Lua necesita que [IA agresiva](settings.md#aggressive-ai) esté activado.

## Retrato e historia <!-- #portrait-and-story -->

El panel grande muestra el retrato, el nombre y la historia del general que está bajo el ratón en la lista, o los del general de la posición seleccionada. Si la seleccionada es tu posición, muestra tu retrato (consulta Elegir retrato).

## El mapa <!-- #the-map -->

El mapa elegido, abajo a la derecha del panel, con una bandera en cada posición inicial, del color de su jugador y con su número encima. Las posiciones vacías tienen una bandera tenue.

## Cambiar nombre <!-- #rename -->

Da un nombre para esta partida a la posición seleccionada (la tuya o la de un general IA). Se abre un recuadro: escribe el nombre y pulsa **Aceptar** o Intro; **Cancelar** o Esc conserva el anterior. Con un nombre vacío vuelve el nombre propio de la posición.

## Elegir retrato <!-- #select-portrait -->

Con tu posición seleccionada: recorre los retratos que puedes usar. Solo se muestra en esta sala, no en la partida.

> wkbai: la sala del original tiene las mismas posiciones, colores, equipos y niveles, y también Cambiar nombre y Elegir retrato. El mapa con las banderas de inicio y la IA Lua son propios de wkbai.
