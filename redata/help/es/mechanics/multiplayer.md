---
title: Multijugador
order: 210
translation-of: cc8760a46149
---

# Multijugador <!-- #multiplayer -->

Las reglas de una partida multijugador son las de una escaramuza. Esta página explica lo que cambia cuando juegas con otras personas. Cómo crear una partida o unirse a ella se explica en [las pantallas del modo multijugador](help:ui/frontend/multiplayer).

## El anfitrión <!-- #the-host -->

- **Todos los equipos calculan la partida** (lockstep, activado de forma predeterminada: [Crear partidas en lockstep](../options/online.md#host-games-in-lockstep)). Las órdenes de todos van al anfitrión, que las reenvía por turnos a cada equipo con una fracción de segundo de antelación, de modo que todos las ejecutan en el mismo momento y obtienen la misma partida. Esto genera poco tráfico: alrededor de 1 kB por segundo en una partida de seis con generales IA.
- **La comprobación:** cada pocos pasos, el anfitrión compara su partida con la de cada invitado. El invitado cuya partida no coincide sale de ella (un general IA lleva su bando) y puede [volver a unirse](#during-the-game) enseguida; los demás siguen jugando.
- **Con la opción desactivada,** la partida se calcula solo en el equipo del anfitrión; los demás le envían sus órdenes y reciben lo que ocurre (de 7 a 9 kB por segundo en la misma partida).
- **Si el anfitrión se va** con la partida en curso, la partida termina y cada invitado la guarda (`saved\Save_Games\Host left <date time>.sav`). Uno de ellos puede crear una partida con ese archivo desde el menú Multijugador, y los demás se unen de nuevo. Si el anfitrión deja una partida que ya ha acabado, simplemente termina.
- **Hasta 8 jugadores,** entre personas y generales IA.
- **Cada jugador manda solo en su bando:** un invitado no puede dar órdenes a las unidades y los edificios de otro jugador, ni borrarlos, ni construir con ellos.
- **Guarda el anfitrión** (y los invitados cuando el anfitrión se va). Al cargar una partida multijugador guardada se abre su sala: cada jugador guardado pasa al invitado del mismo nombre o lo asigna el anfitrión; los que nadie ocupa los llevan generales IA.
- **Los generales IA del anfitrión:** los generales que el anfitrión ha creado en el [Editor de generales IA](help:ui/frontend/generaleditor) se envían a todos los invitados para la partida (los archivos del invitado no cambian). Una partida guardada los conserva, así que al cargarla se juega con los mismos generales que al principio, incluso en un equipo que no los tenga. El archivo de un general de más de 4 MB (uno editado ocupa unos pocos kB) no se envía; el registro del anfitrión lo nombra y los invitados usan el suyo.
- **El modo trucos** nunca está disponible con invitados.

## Antes de empezar <!-- #before-the-start -->

- Cada persona debe elegir un color que nadie más tenga y pulsar Listo.
- Los equipos y las opciones Permitir diplomacia y Reconocimiento en equipo deciden las relaciones ([diplomacia](diplomacy.md)).
- **Los puertos** solo aparecen si no juega ningún general IA ([barcos](naval.md)).
- **Contraseña** y **Bloquear servidor** dejan fuera a los desconocidos: un servidor bloqueado rechaza a nuevos invitados; los que ya están dentro se quedan.

## Durante la partida <!-- #during-the-game -->

- **Chat:** Intro (o Tab) abre una línea para todos; Tab dentro de la línea la cambia para que la lean solo tus aliados ([Chat](../ui/hud/chat.md#typing-a-message)).
- **Si un jugador se va:** con *La IA sustituye a los que se van* (activado de forma predeterminada), un general IA al azar toma el mando de su ciudad y su ejército, y se avisa a todos. Si no, su bando se queda parado.
- **Unirse a una partida en curso:** un invitado que se conecta más tarde puede ocupar el lugar de un jugador que lleva la IA (o cuyo jugador humano se fue), o mirar. Recibe la partida tal como está y se pone al día en unos segundos.
- **Empezar juntos:** el reloj no corre hasta que el anfitrión y todos los invitados que juegan han cargado el mapa, así que la partida empieza a su hora de inicio para todos. El anfitrión espera a su propia pantalla el tiempo que haga falta, y después a un invitado hasta 3 minutos.
- **Esperas:** cuando el equipo o la conexión de un invitado retiene la partida más de un segundo, todos ven «En espera: <nombre>…» con los segundos. Al cabo de un minuto, ese invitado sale de la partida, igual que uno cuya partida no coincide. Un invitado que no recibe nada del anfitrión ve «Esperando al anfitrión…». Si el equipo de un invitado no envía nada en absoluto durante 15 segundos de partida, el anfitrión lo da por perdido.
- **Expulsado o sin conexión:** un invitado al que se ha sacado de la partida, o que ha perdido la conexión, ve una ventana con el motivo y los botones **Volver a unirse** (a la misma partida) y **Menú principal**. Si la partida se ha detenido para todos, solo ofrece **Menú principal**.
- **Los espectadores** (si el anfitrión los admite, hasta un número fijado) ven todo el mapa y las estadísticas de todos los jugadores, pero no pueden actuar. El anfitrión puede enviarlos a un [servidor de retransmisión](../multiplayer/spectator-relay.md), que les muestra la partida con unos minutos de retraso, para que lo que ven no pueda ayudar a ningún jugador. Leen los mensajes dirigidos a todos los jugadores (no a los aliados); los suyos solo llegan a los demás espectadores ([Chat de los espectadores](../ui/hud/chat.md#spectators-chat)).
- **El anfitrión comprueba las órdenes de los invitados:** se rechaza una orden hacia un lugar que no puede estar en el mapa (un movimiento, un edificio, una patrulla, un punto de reunión), así como un punto de reunión dirigido a una unidad o un edificio que no existe. Si un invitado envía muchos más mensajes de los que puede enviar un jugador, se descarta el exceso; las ráfagas cortas, como dar una orden a una gran selección, no son problema. Un invitado solo puede responder a las ventanas de texto de la partida que se le han mostrado, y cortar solo los recorridos de cámara que ha visto. En cualquier caso, todos los equipos juegan lo mismo.
- **Valen las opciones del anfitrión:** una opción que cambia cómo se juega, como [Formaciones mixtas mejoradas](../options/controls/mouse.md#improved-mixed-formations), es para todos los invitados la del anfitrión. El ajuste propio del invitado no cambia y vuelve a valer en sus propias partidas.
- **Los jugadores derrotados** pueden quedarse a mirar; entonces lo ven todo, y sus mensajes solo llegan a otros que miran, así que no pueden contar a los jugadores lo que ven.

## Mods y versiones <!-- #mods-and-versions -->

- Todos deben usar un wkbai compatible. El anfitrión elige el grado de exigencia: la misma versión de red, la misma compilación (predeterminado) o una copia idéntica. La versión de red debe coincidir siempre, y cambia cuando las partidas del wkbai antiguo y del nuevo ya no transcurrirían igual; a un invitado con otra se le rechaza y se le dicen las dos versiones. Ha cambiado desde la 0.9.2, así que este wkbai no puede jugar en línea con la 0.9.2 ni con versiones anteriores. La regla más sencilla: que todos instalen la misma versión publicada.
- **El mapa:** un invitado que no tiene el mapa del anfitrión (una de las carpetas de mapa propias de wkbai), o que tiene otro distinto con el mismo nombre, descarga en la sala la copia del anfitrión; así todos los equipos juegan en el mismo mapa. Consulta [unirse a una partida](../ui/frontend/multiplayer/guest.md#the-hosts-map). La primera vez que un equipo carga una partida genera las [transiciones del suelo](../ui/editor/map-format.md#generated-transitions), lo que puede tardar un rato, con un contador en la pantalla de carga; mientras tanto, los invitados siguen conectados al anfitrión.
- **Los mods que cambian las reglas** (los datos del juego, mapas, niveles) deben coincidir con los del anfitrión, a no ser que este envíe los suyos a los invitados para la partida. Los mods que solo cambian el aspecto o los sonidos son libres. El anfitrión también puede no admitir mods, o admitir solo los suyos. Consulta [mods](mods.md#mods-in-multiplayer). Se omite cualquier archivo de mod, IA o mapa enviado cuyo nombre sea el que Windows da a un dispositivo (`CON`, `NUL`, `COM1.lua` y similares), y los mods de un anfitrión no pueden pasar de 100000 archivos.

> **wkbai.** El servicio GameSpy del original desapareció hace mucho; wkbai tiene su propio servicio de búsqueda de partidas y su propio protocolo de red, así que no puede jugar contra el juego original. El lockstep, la entrada en partidas en curso, los espectadores, el relevo por la IA y la comprobación de versiones son propios de wkbai.

![Una sala multijugador con dos personas y un general IA](shot:mech-multiplayer-lobby)
