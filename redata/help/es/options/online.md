---
title: En línea
order: 60
translation-of: f817e56c6665
---

# En línea <!-- #online -->

Búsqueda de partidas en línea: un servidor en el que las partidas creadas aparecen en una lista visible para todos, de modo que jugadores de fuera de tu red local puedan encontrarlas y unirse a ellas en [Multijugador > Buscar partidas](../ui/frontend/multiplayer/index.md#find-games). wkbai usa un servidor Nakama (software libre de Heroic Labs), que cualquiera puede montar; no trae ninguno oficial incorporado. Las partidas de tu red local se encuentran sin nada de esto.

Para montar tu propio servidor, sigue la guía [Montar un servidor Nakama](../multiplayer/nakama-server.md). Para usar el de otra persona, pídele la dirección y la clave e introdúcelas aquí.

Los cambios surten efecto al pulsar Aceptar: wkbai vuelve a iniciar sesión con los nuevos ajustes. Mientras seas anfitrión o invitado de una partida a través del servidor, surten efecto cuando esa partida termina.

![La página En línea](shot:options-online)

## Servidor Nakama <!-- #nakama-server -->

La dirección del servidor, con `https://` o `http://` y el puerto si no es el habitual. Por ejemplo:

- `https://games.example.org`: un servidor con HTTPS en el puerto habitual;
- `http://203.0.113.5:7350`: un servidor en el equipo de alguien, en su casa (7350 es el puerto propio de Nakama);
- `http://127.0.0.1:7350`: un servidor en este equipo.

Vacío (predeterminado): la búsqueda de partidas en línea está desactivada, y Buscar partidas lo indica. **Clave del servidor Nakama**, **Su nombre en la lista de partidas** y **Partidas a través del servidor Nakama** aparecen en gris hasta que haya un servidor.

wkbai inicia sesión al arrancar y cada vez que cambias estos ajustes. Si se pierde la conexión con el servidor, vuelve a iniciar sesión por sí solo (lo intenta cada 15 segundos) y publica de nuevo allí la partida de la que eres anfitrión. Los jugadores conectados a través del servidor tienen que volver a unirse; los conectados directamente siguen jugando. Si falla el inicio de sesión, Buscar partidas muestra el motivo bajo el encabezado del servidor; en [Problemas](../multiplayer/nakama-server.md#problems) se explican los mensajes.

## Clave del servidor Nakama <!-- #nakama-server-key -->

La clave del servidor (`socket.server_key` en Nakama), que te da su dueño. Escríbela exactamente igual. Vacío: `defaultkey`, la clave con la que arranca un servidor Nakama nuevo; un servidor montado como indica la [guía](../multiplayer/nakama-server.md#the-keys) tiene la suya. La clave solo dice qué servidor es; no es una contraseña, y todos los jugadores de ese servidor tienen la misma.

## Su nombre en la lista de partidas <!-- #its-name-in-the-game-list -->

El encabezado bajo el que aparecen las partidas del servidor en Buscar partidas, y el nombre del servidor en la fila [Ofrecer por](../ui/frontend/multiplayer/host.md#offer-on) del anfitrión, hasta 40 caracteres. Solo lo ves tú, así que elige el que quieras, por ejemplo el de tu comunidad. Vacío: «Nakama».

## Partidas a través del servidor Nakama <!-- #games-through-the-nakama-server -->

Por dónde pasa el tráfico de red de una partida una vez que la has encontrado:

- **Si falla la directa** (predeterminado): los equipos se conectan directamente; si no lo consiguen en unos nueve segundos (algunos routers lo bloquean), el tráfico de la partida pasa por el servidor Nakama.
- **Siempre:** siempre a través del servidor. Más lento, pero funciona detrás de cualquier router.
- **Nunca:** solo directamente. Si no se logra una conexión directa, no es posible unirse.

El ajuste del anfitrión no importa aquí: decide el del jugador que se une. Las partidas que pasan por el servidor le cargan todo su tráfico, así que su dueño puede pedirte que dejes **Si falla la directa**.

## Servidor STUN (dirección pública) <!-- #stun-server-public-address -->

Un servidor que le dice a tu equipo cuál es su dirección pública en internet, para que el otro jugador pueda llegar a él directamente: `host:port`. Vacío: `stun.l.google.com:19302`. Escribe `none` para no usar ninguno. Solo se le consulta cuando creas una partida a través del servidor Nakama o te unes a una.

Un servidor montado con la [guía](../multiplayer/nakama-server.md#6-start-it) puede tener su propio servidor STUN: escribe entonces su nombre con el puerto 3478, por ejemplo `games.example.org:3478`. Sin una dirección pública, las conexiones directas entre dos redes domésticas rara vez funcionan, y la partida pasa por el relé.

## Crear partidas en lockstep <!-- #host-games-in-lockstep -->

En pantalla se llama «Crear partidas en lockstep (cada equipo calcula la partida)». Activado (predeterminado): en las partidas que creas, cada equipo calcula la partida a partir de las órdenes que tú retransmites, y las partidas se comparan sobre la marcha ([el anfitrión](../mechanics/multiplayer.md#the-host)). Usa más o menos una séptima parte del tráfico. Desactivado: la partida se calcula solo en tu equipo y se envía a los invitados, como hacían las versiones anteriores de wkbai. Se aplica a las partidas que creas; cuando te unes a una, decide el ajuste del anfitrión.

## Grabar las partidas multijugador a las que me uno (lockstep) <!-- #record-the-multiplayer-games-i-join-lockstep -->

Activado: cada partida en lockstep a la que te unes se graba en tu equipo, en `saved\Recordings`, aunque el anfitrión no grabe. Desactivado (predeterminado): solo grabas cuando lo hace el anfitrión ([grabaciones](../mechanics/saves-and-replays.md#recordings)). Una partida a la que te unes tarde se graba desde el momento en que entraste.

## Servidor de retransmisión <!-- #spectator-relay -->

La dirección del [servidor de retransmisión](../multiplayer/spectator-relay.md) al que las partidas que creas envían a sus espectadores cuando la sala dice **Espectadores: por retransmisión**: `host` o `host:port` (el puerto propio del servidor de retransmisión es 1235). Vacío (predeterminado): ninguno, y los espectadores solo pueden mirar como invitados tuyos.

## Clave del servidor de retransmisión <!-- #spectator-relay-key -->

La clave que te da quien gestiona el servidor de retransmisión, mostrada con asteriscos. Vacío: ninguna, para un servidor que acepta a cualquier anfitrión. Un servidor de retransmisión con clave rechaza a los anfitriones que dan una equivocada; tu sala te lo dice entonces.

## Consejos <!-- #tips -->

- Los ajustes se guardan en el archivo de ajustes, en `matchmaking` (los del servidor de retransmisión, en `spectatorRelay` y `spectatorRelayKey`).
- Tener tu propio servidor Nakama: [Montar un servidor Nakama](../multiplayer/nakama-server.md), paso a paso.

> wkbai: el juego en línea del original pasaba por GameSpy, que ya no existe. Este es propio de wkbai.
