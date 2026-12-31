---
title: Pestaña Ajustes
order: 20
translation-of: a504bd2dd240
---

# Pestaña Ajustes <!-- #settings-tab -->

El mapa y las reglas de la partida. Los valores empiezan siendo los predeterminados del juego original, salvo que Sin niebla de guerra está desactivado.

![La pestaña Ajustes en modo estándar](shot:frontend-skirmish-settings)

## Vista previa del mapa <!-- #map-preview -->

La imagen del mapa elegido, arriba a la izquierda. Un mapa sin imagen muestra su nombre en su lugar.

## Filtro de jugadores <!-- #players-filter -->

**Todos** muestra todos los mapas; los botones redondos del **2** al **8** muestran solo los mapas para ese número de jugadores. El mapa elegido sigue seleccionado si aún está en la lista filtrada.

## La lista de mapas <!-- #the-map-list -->

Los mapas que puedes jugar, como «Cuatro picos (2)»: el nombre y después el número de posiciones iniciales. Primero están los mapas de escaramuza, luego las provincias de la campaña Kingmaker como mapas de escaramuza y después los mapas guardados con el [editor de mapas](../map-editor.md) y otras [carpetas de mapa](../../editor/map-format.md), con sus propios nombres (solo con Todos). Un mapa llamado «N Player ...» aparece en cambio entre los mapas de escaramuza ([Un nombre para Escaramuza](../../editor/saving.md#name-it-for-skirmish)). Una carpeta de mapa puede traer su propio día, sus estaciones y su tiempo, con los que empieza la partida en lugar de los ajustes de la [pestaña Estaciones y tiempo](weather.md) que hayas dejado en sus valores predeterminados ([el día y el tiempo propios del mapa](../../editor/map-format.md#the-maps-own-day-and-weather)). Haz clic en un mapa para elegirlo; la [pestaña Jugadores](players.md) vuelve a preparar sus posiciones. Un mapa cuyo nombre no empieza por «N Player» tiene una posición por cada inicio que contenga.

**Preparando el mapa:** una carpeta de mapa nueva o que ha cambiado se compila primero ([la carpeta build](../../editor/map-format.md#the-build-folder)). Una ventana «Preparando el mapa», con una barra de progreso y la fase actual, cubre la sala hasta que termina: unos 40 segundos en un mapa grande, una vez tras cada cambio. Mientras tanto, el juego no se bloquea.

## Comida, madera y oro iniciales <!-- #start-food-wood-and-gold -->

Con cuánto de cada recurso empieza cada jugador (solo en modo estándar). De 0 a 100 000; al principio 500 de comida, 500 de madera y 200 de oro. **-** y **+** avanzan en pasos de 100 (el oro, de 50); mantén pulsado un botón para ir más deprisa, y Mayús para avanzar diez veces más por paso.

## Límite de población <!-- #population-limit -->

El máximo de población (campesinos y soldados) que puede tener cada jugador: de 10 a 10 000, al principio 200, en pasos de 10 (100 con Mayús). Solo en modo estándar.

## Recursos al azar <!-- #randomise-resource -->

Si la piedra y el oro del mapa se quedan donde los puso su autor. **Desactivado:** se quedan. **Bajo**, **Medio** (al principio) o **Alto:** se quitan y se vuelven a colocar al azar, cerca de cada casa señorial y por todo el mapa, en esa cantidad. Un clic pasa al siguiente.

## Modo estándar y modo Valhalla <!-- #standard-mode-and-valhalla-mode -->

Los dos tipos de partida:

- **MODO ESTÁNDAR:** cada jugador empieza con una ciudad y desarrolla una economía y un ejército.
- **MODO VALHALLA:** cada jugador empieza con una casa señorial y un ejército comprado con puntos de recursos en la [pestaña Alistar ejércitos](army.md). Capturar banderas y conservarlas da puntos de victoria; gana el primer jugador que alcanza el límite, y pierde quien se queda sin unidades. Los controles de recursos dejan paso a los cinco propios de Valhalla.

## Puntos de recursos <!-- #resource-points -->

Solo Valhalla: los puntos que tiene cada jugador para reclutar un ejército. De 0 a 100 000, al principio 2500, en pasos de 250.

## Límite de puntos de victoria <!-- #victory-point-limit -->

Solo Valhalla: los puntos de victoria con los que se gana la partida. Cada bandera suma puntos cada segundo a quien la tiene. De 1000 a 1 000 000, al principio 10 000, en pasos de 1000.

## Comida del modo Valhalla <!-- #valhalla-mode-food -->

Solo Valhalla: la comida que tiene cada jugador para alimentar al ejército. De 0 a 1 000 000, al principio 20 000, en pasos de 1000.

## Vidas por unidad <!-- #unit-lives -->

Solo Valhalla: cuántas veces vuelve una unidad caída. 0 es **Infinitas**, el valor predeterminado; si no, de 1 a 100.

## Banderas capturables <!-- #capturable-flags -->

Solo Valhalla: cuántas banderas se colocan en el mapa para disputárselas. De 0 a 20, al principio 4.

## Equipos juntos <!-- #team-placement -->

Si has elegido equipos en la pestaña Jugadores, los compañeros de equipo empiezan en posiciones vecinas alrededor del mapa, en vez de donde los puso la lista. Cada jugador conserva su color. Desactivado al principio.

## Empezar en pausa <!-- #start-paused -->

Propio de wkbai, desactivado al principio, solo en un jugador. Activado: la partida espera una vez cargada, y en la pantalla se lee «La partida está en pausa. Pulsa P para empezar.» (con tu propia [tecla de pausa](../../../controls/keys.md#game), si la has cambiado). Hasta que pulses la tecla, la IA, las unidades, el tiempo y el reloj están parados. Mientras tanto puedes mirar a tu alrededor y dar órdenes; tus unidades se ponen en marcha en cuanto empieza la partida, pero el precio de una unidad que entrenas se cobra al momento.

Es un solo ajuste para todas las partidas de un jugador: las escaramuzas, la [campaña](../campaign-map.md#start-paused), los [tutoriales](../tutorial.md#start-paused), las [partidas guardadas y las grabaciones](../load.md#start-paused) y un nivel reiniciado. Está en cada una de esas pantallas y se guarda al momento para todas las partidas siguientes. Las partidas multijugador, los breves niveles cinemáticos de una campaña y el editor de mapas no esperan nunca.

## Pieza del rey <!-- #king-piece -->

Solo en modo estándar. Cada jugador recibe un rey delante de su casa señorial, con un estandarte; si tu rey muere, pierdes. Desactivado al principio.

## Sin niebla de guerra <!-- #clear-fog-of-war -->

Activado: todo el mapa es visible para todos durante toda la partida. Desactivado (el valor predeterminado de wkbai): solo ves lo que ven tus unidades y edificios, y lo que ya has explorado queda oscurecido. Consulta [niebla de guerra](help:mechanic/fog-of-war).

## Permitir diplomacia <!-- #allow-diplomacy -->

Activado, sin equipos elegidos: los jugadores pueden cambiar sus relaciones durante la partida (ofrecer alianzas, hacer la paz, declarar la guerra). Con equipos elegidos, los equipos no cambian en toda la partida, esté activado o no, y los compañeros pueden enviarse tributos. Consulta [diplomacia](help:mechanic/diplomacy).

## Reconocimiento en equipo <!-- #team-reconnaissance -->

Activado: todos los jugadores empiezan con la investigación que permite a los aliados ver lo que ven las unidades de los demás.

## Tribus bárbaras <!-- #barbarian-tribes -->

Activado: aparecen una o dos chozas bárbaras en lugares al azar a los que se puede llegar desde una casa señorial. Los bárbaros son un jugador propio, hostil a todos. La guardia de una aldea sale de su círculo de chozas para combatir a los enemigos que se acercan, y sus saqueadores parten del borde de la aldea.

## IA agresiva <!-- #aggressive-ai -->

Propio de wkbai, activado al principio: los generales IA mantienen menos campesinos y atacan en cuanto pueden permitirse un ejército. Desactivado, juegan tal como los hacen jugar los scripts del original. Una [IA Lua](players.md#ai) lo necesita activado.

## Campesinos gratis para la IA <!-- #free-peasants-for-the-ai -->

Propio de wkbai, activado al principio (en modo estándar, con IA agresiva activado): cada general IA recibe 50 de comida, el precio de un campesino, cada 30 segundos durante los primeros 20 minutos. Todos reciben lo mismo, 2000 de comida en total; los jugadores humanos no reciben nada. Desactivado, los generales IA empiezan en las mismas condiciones que tú. En ambos casos, una IA a la que le queden menos de 4 campesinos y muy poca comida para entrenar otro recibe la comida para el siguiente. Una partida guardada antes de que wkbai tuviera este ajuste continúa sin los campesinos gratis.

## Grabar la partida <!-- #record-game -->

Propio de wkbai, desactivado al principio: la partida se graba para volver a verla desde [Cargar partida > Grabaciones](../load.md#replays). Una grabación contiene solo la configuración y las órdenes dadas, así que ocupa poco.

## En multijugador <!-- #in-multiplayer -->

La sala del anfitrión tiene más ajustes en esta pestaña; consulta [la sala del anfitrión](../multiplayer/host.md#the-hosts-settings): Bloquear servidor, La IA sustituye a los que se van, Permitir espectadores y las reglas sobre los mods, las versiones y los jugadores agente de los invitados.

> wkbai: están aquí todos los interruptores y controles del original, con los mismos valores predeterminados salvo Sin niebla de guerra, que wkbai deja desactivado.
