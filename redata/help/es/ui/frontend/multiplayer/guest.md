---
title: Unirse a una partida
order: 20
translation-of: ef531a1ae859
---

# Unirse a una partida <!-- #joining-a-game -->

La sala del invitado: lo que ha preparado el anfitrión, el chat y tu puesto en la partida. El anfitrión fija el mapa y las reglas; tú eliges una posición, tu color y tu equipo, y avisas cuando estás listo.

![La sala del invitado](shot:frontend-mpguest)

## Conexión <!-- #connection -->

La línea de arriba: «Conectando con …» mientras se conecta, «Conectado como» y tu nombre una vez dentro o, en rojo, que no hay conexión o que el anfitrión no te ha admitido y por qué (contraseña incorrecta, ninguna plaza libre, mods o versión que no encajan, una partida bloqueada).

## La sala del anfitrión <!-- #the-hosts-lobby -->

El nombre del mapa y después una fila por posición inicial: su número, el jugador, el color, el equipo y «Listo» en cada invitado que lo esté. Tu fila aparece en naranja; el anfitrión y los demás invitados, en verde; los generales IA, en amarillo; las posiciones vacías, en gris.

Al hacer clic en una posición libre (la de un general IA o una vacía), se la pides al anfitrión. Si tomas otra posición, dejas de estar listo.

Bajo la lista: cuánto puede pausar cada jugador en la partida del anfitrión («Cada jugador puede pausar 5 min por cada 30 min de partida» o «En esta partida no se puede pausar»). La velocidad de una partida multijugador es fija. Consulta [Tiempo de pausa](host.md#pause-time).

## El mapa del anfitrión <!-- #the-hosts-map -->

Cuando el anfitrión juega en un mapa que no tienes, o en uno con el mismo nombre pero distinto del tuyo, aparece una pregunta: «Para jugar con este anfitrión tienes que descargar el mapa …», con su tamaño. **Descargar** trae la copia del anfitrión; la línea de arriba a la derecha muestra cuánto ha llegado. **Cancelar** sale de la sala.

La copia descargada se guarda aparte de tus propios mapas (en la carpeta `netmaps` de tu carpeta de usuario) y se usa solo en las partidas en el mapa de ese anfitrión: tu mapa del mismo nombre queda como está. Se conserva para partidas posteriores y para sus grabaciones (los últimos 16 mapas). Su lista se escribe entera, así que si el juego se cierra por un error o se va la luz mientras se escribe, la lista queda como estaba. Hasta que tengas el mapa del anfitrión no puedes decir que estás listo ni ocupar un puesto en una partida en curso, y el anfitrión no puede empezar. Cuando te unes a una partida ya empezada, primero llega la descarga y solo después la partida en su estado actual.

Si el mapa del anfitrión resulta estar dañado al cargar la partida, tu copia de wkbai lo rechaza con un mensaje «Error:» y se cierra; nunca juega en un mapa defectuoso.

## Tu color y tu equipo <!-- #your-colour-and-team -->

En tu fila, un clic en el color pasa al color siguiente y un clic en el equipo, al equipo siguiente (del 1 al 4, o ninguno). Son peticiones: la sala del anfitrión las aplica y las ves un momento después.

## Unirse a una partida en curso <!-- #joining-a-running-game -->

Si la partida ya ha empezado, la lista muestra en su lugar los puestos que puedes ocupar: los bandos que juega un general IA y aquellos cuyo jugador se ha ido. Haz clic en uno para jugarlo. **Ver la partida** (si el anfitrión permite espectadores) te une como espectador; al lado se indica el número de plazas de espectador libres. Cuando los espectadores del anfitrión miran por un [servidor de retransmisión](../../../multiplayer/spectator-relay.md), **Ver por retransmisión** te lleva allí: la partida se muestra con unos minutos de retraso. Si has dado la contraseña de los espectadores y no la de los jugadores, solo puedes mirar. «No hay ningún puesto libre.» significa que solo puedes mirar o que no puedes unirte de ningún modo. Tu copia de wkbai recibe la partida en su estado actual y se pone al día en unos segundos.

## Chat <!-- #chat -->

La mitad derecha de la pantalla: los mensajes de la sala. Escribe en la línea de abajo y pulsa Intro para enviar.

## Alistar ejércitos <!-- #army-enlistment -->

En una partida Valhalla: abre tu panel [Alistar ejércitos](../skirmish/army.md) en lugar del chat; púlsalo otra vez para volver al chat. Tu ejército se envía al anfitrión a medida que lo cambias.

## Listo <!-- #ready -->

Avisa al anfitrión de que estás listo; entonces el botón pone **No preparado**, para retirar el aviso. El anfitrión solo puede empezar cuando todos los invitados están listos.

## Atrás <!-- #back -->

Sale de la sala de la partida. Esc hace lo mismo.

> wkbai: la sala del invitado es propia de wkbai; la del original funcionaba a través de GameSpy.
