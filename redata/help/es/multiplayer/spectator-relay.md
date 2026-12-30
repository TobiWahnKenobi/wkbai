---
title: El servidor de retransmisión
order: 62
parent: options
translation-of: 19e05ce0d9c1
---

# El servidor de retransmisión <!-- #the-spectator-relay -->

Un servidor de retransmisión es un pequeño programa, `wkbai-relay`, que hace llegar una partida a sus espectadores. El anfitrión envía la partida al servidor una sola vez, y el servidor la envía a todos los espectadores, hasta 200. Para la conexión y el equipo del anfitrión, 200 espectadores no suponen más carga que uno.

El servidor muestra la partida **con retraso**: dos minutos, al principio. Así, un jugador no puede abrir una segunda copia de wkbai como espectador, ni preguntar a un amigo que mira, para saber dónde está el enemigo en ese momento.

## Ver una partida por retransmisión <!-- #watching-through-a-relay -->

En la sala del anfitrión, con **Permitir espectadores** activado, el botón que está junto a **como máximo** elige dónde miran los espectadores:

- **Espectadores: como invitados** (al principio): se unen al anfitrión como los invitados, hasta 12. Ven la partida en directo.
- **Espectadores: por retransmisión**: miran en el servidor de retransmisión configurado en [Opciones > En línea](../options/online.md#spectator-relay) del anfitrión, hasta 200, y con **el retraso** elegido. En ese caso, los invitados del anfitrión no pueden mirar; la pantalla de plazas del anfitrión los envía al servidor de retransmisión.

Cuando empieza la partida, el equipo del anfitrión se conecta al servidor de retransmisión y la publica en él. Si no se puede llegar al servidor, la partida sigue sin él y el anfitrión vuelve a intentarlo cada 10 segundos. Si el servidor está lleno, el anfitrión vuelve a intentarlo un minuto después; si el identificador de partida que pide sigue en uso allí (una revancha con el mismo identificador mientras la partida anterior aún termina de emitirse con su retraso), vuelve a intentarlo cuando acabe esa partida; si el servidor rechaza la partida de forma definitiva (una clave incorrecta), el chat del anfitrión dice por qué y la partida continúa sin espectadores. Que el servidor no responda o rechace la partida se dice una sola vez en el chat del anfitrión, no en cada intento (el registro los tiene todos). La partida de los jugadores nunca espera al servidor de retransmisión: ni para encontrarlo ni para despedirse; al final de la partida, el anfitrión espera como máximo 4 segundos a un servidor que no responde.

## El retraso <!-- #the-delay -->

**Retraso: 120 s** (al principio): cuánto tiempo por detrás de los jugadores ven la partida los espectadores. Haz clic para pasar por 0, 30, 60, 120, 180, 300 y 600 segundos. Con 0, los espectadores ven la partida en directo, y la sala avisa de ello.

El equipo del anfitrión retiene la partida ese tiempo antes de enviar nada al servidor. Así, ni siquiera quien lo gestiona ve nunca la partida en directo. Cuando la partida termina, o el anfitrión la deja para volver al menú, el anfitrión envía de golpe los últimos minutos y el servidor los retiene el resto del retraso: los espectadores también ven el final.

## Mirar <!-- #watching -->

Un espectador puede ver una partida de un servidor de retransmisión de tres formas:

- En **Multijugador > Buscar partidas**, selecciona una partida en curso que diga «(retransmisión)» en la columna de jugadores y haz clic en **Ver partida**.
- Únete al anfitrión: la pantalla de plazas muestra **Ver por retransmisión** en lugar de **Ver la partida**.
- Escribe `relay address/game id/host key` (dirección del servidor, identificador de la partida, clave del anfitrión) en **Dirección del anfitrión** (por ejemplo, `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) y haz clic en **Ver (retransmisión)**, o pulsa Intro. El chat del anfitrión muestra la línea completa cuando la partida está en el servidor («para verla, usa ...»): pásala tal cual.

Si la partida tiene contraseña para espectadores, escríbela antes en **Contraseña**. Si el anfitrión envía sus mods a sus invitados (**Mods: el anfitrión envía los suyos**), el servidor de retransmisión los envía también a los espectadores, solo para esa partida, como hace el anfitrión con un invitado. Se omite cualquier archivo que se llame como Windows llama a un dispositivo (`CON`, `NUL`, `COM1.lua` y similares) o cuyo nombre Windows no pueda crear, y de una partida no se aceptan más de 100000 archivos. Tu equipo carga la partida como estaba unos minutos antes y se pone al día. Después continúa al ritmo de la partida, siempre con el retraso elegido. Los espectadores ven todo el mapa y las estadísticas de todos los jugadores, como los demás espectadores. Solo escriben a los otros espectadores del servidor de retransmisión. No pueden dar órdenes: el servidor no pasa al anfitrión nada que venga de un espectador.

Si el servidor de retransmisión no admite a un espectador, el equipo del espectador siempre dice por qué antes de parar: una contraseña incorrecta, que esa partida no está en el servidor (puede que aún no haya empezado), que el anfitrión se ha ausentado un momento, otra versión del juego, que no quedan plazas de espectador, demasiados intentos o conexiones desde una dirección, o que el mapa propio del anfitrión es más grande de lo que guarda el servidor (instala el mapa y vuelve a mirar).

La partida de un espectador se coteja sobre la marcha con la del anfitrión. Si alguna vez difiere («desincronizado con el anfitrión»), haz clic en **Volver a unirse**.

Si se corta la conexión del anfitrión con el servidor de retransmisión, el servidor conserva la partida un minuto, y la partida del anfitrión vuelve a publicarse en él sola. Entonces se pide a los espectadores que vuelvan a unirse («el servidor de retransmisión perdió al anfitrión por un momento»): vuelve a mirarla del mismo modo.

A un espectador cuya conexión es demasiado lenta para seguir la partida se le desconecta y se le dice («tu conexión con el servidor de retransmisión era demasiado lenta para esta partida»).

Lo que envía un servidor de retransmisión tiene límites, para que uno averiado o malintencionado no pueda inundar a un anfitrión ni a un espectador: su saludo, el nombre, el anfitrión y el mapa de la partida y los nombres de los jugadores se cortan a 100 caracteres (el nombre de un mod, a 200), no se aceptan más de 1000 mods, y sus líneas se muestran 300 de una vez y luego 100 por segundo como máximo. Un mapa que se ofrece con una ruta absurdamente larga se omite.

## La clave del anfitrión <!-- #the-hosts-key -->

El equipo del anfitrión crea una clave propia para cada partida y firma con ella sus sumas de comprobación de la partida. Solo el anfitrión tiene esa clave, así que un servidor de retransmisión no puede mostrar a sus espectadores otra partida, ni alterar esta, sin que sus equipos lo noten. El servidor nunca decide qué clave es la del anfitrión: el equipo de un espectador la recibe por otra vía, mediante Buscar partidas, la pantalla de plazas del anfitrión o la última parte de la dirección escrita (`/host key`).

Si el equipo de un espectador descubre que la partida no es la del anfitrión, deja de mostrarla y lo dice («no es la partida del anfitrión»). Si el servidor deja de transmitir las sumas de comprobación firmadas por el anfitrión, también para, al cabo de unos 20 segundos. Escrita sin la parte `/host key`, la dirección sigue funcionando, pero entonces la partida es solo tan fiable como el servidor de retransmisión: el chat lo indica.

## Contraseñas <!-- #passwords -->

El anfitrión tiene dos contraseñas en la pantalla Multijugador:

- **Contraseña**: la que deben dar los jugadores. Vacía: puede jugar cualquiera.
- **Espectadores**: la que deben dar los espectadores (vacía: la misma que Contraseña). Un invitado que da esta, y no la de los jugadores, solo puede mirar: no recibe posición en la sala ni plaza en una partida en curso. Esto funciona en los dos modos.

El servidor de retransmisión nunca recibe la contraseña, solo un valor de comprobación obtenido de ella, y el equipo de un espectador demuestra que la conoce sin enviarla.

## Los ajustes del anfitrión <!-- #the-hosts-settings -->

En [Opciones > En línea](../options/online.md#spectator-relay):

- **Servidor de retransmisión**: la dirección del servidor, con `:port` (el puerto) si no es 1235. Los espectadores la reciben tal como la escribes: con `localhost` o una dirección de tu propia red (como `192.168.1.5`), solo pueden mirar los equipos de esa red, y tu chat lo dice.
- **Clave del servidor de retransmisión**: la clave que te da quien lo gestiona. Un servidor sin clave acepta a cualquier anfitrión.

## Montar un servidor de retransmisión <!-- #running-a-relay -->

`wkbai-relay` funciona en Windows, Linux y macOS y no necesita ningún archivo del juego. En Windows viene con wkbai; para Windows (x64, ARM), Linux (x86_64, arm64; Ubuntu 22.04, Debian 12 o posterior) y macOS (un mismo programa para Apple silicon e Intel, macOS 11 o posterior), el GitHub de wkbai lo compila aparte como una descarga que no necesita instalar nada más (un .zip para Windows y un .tar.gz para Linux y macOS, cada uno con el servidor y sus licencias). Arráncalo con:

```
wkbai-relay --port 1235 --key <a long random text>
```

o pon los ajustes en `relay.json`, en la carpeta desde la que lo arrancas o junto al propio programa (así los encuentra también cuando funciona como servicio):

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB`: el mapa propio del anfitrión más grande que el servidor guarda para los espectadores que no lo tienen; a un espectador al que le falta uno mayor se le dice que lo instale. `maxModMB`: lo mismo para los mods del anfitrión. `maxGameMB`: lo máximo que el servidor guarda del desarrollo de una partida (una partida real necesita unos pocos MB por hora); una partida que envía más termina en el servidor, y a sus espectadores se les dice por qué. `maxTotalMB`: lo máximo que el servidor guarda de todas sus partidas juntas, para que quepa en la memoria del equipo: cuando se han usado 7/8, se rechazan las partidas nuevas («Servidor de retransmisión lleno») hasta que terminen algunas; por encima del límite, un mapa o unos mods nuevos no se guardan (a sus espectadores se les dice que los instalen), y termina la partida de cuyo desarrollo se guarda más.

`snapshotAgeSeconds` (`--snapshot-age`): si un espectador llega cuando la partida que guarda el servidor tiene más tiempo que este, se pide al anfitrión una copia reciente, para que el espectador se ponga al día antes. `hostReturnSeconds` (`--host-return`): cuánto tiempo conserva el servidor una partida cuyo anfitrión ha perdido la conexión, a la espera de que vuelva; después, la partida termina.

`wkbai-relay --help` enumera sus opciones y todos los ajustes de `relay.json`, con su intervalo y su valor predeterminado; rechaza una opción que no conoce, un ajuste de tipo incorrecto o fuera de su intervalo (los límites, 4095 como máximo; los segundos, 86400 como máximo) y un archivo `--config`, o un `relay.json` que tenga al lado, que no pueda leer, y dice por qué. Sus primeras líneas muestran qué servidor es (el commit con el que se compiló) y todos los ajustes con los que funciona, para que veas que se ha leído `relay.json`; `wkbai-relay --version` muestra solo la primera. Si en `relay.json` hay un nombre que no conoce, avisa de ello y lo omite. En macOS, un servidor descargado con un navegador puede quedar bloqueado por ser de un desarrollador no identificado: `xattr -d com.apple.quarantine wkbai-relay` permite ejecutarlo.

Necesita abierto el puerto UDP 1235 (o el que elijas). Da la clave solo a los anfitriones que puedan usar tu servidor; sin clave, cualquiera puede publicar partidas en él. En su consola escribe lo que ocurre: partidas registradas y terminadas, espectadores que llegan y se van, rechazos, espectadores cuya conexión es demasiado lenta para la partida (se les dice) y, una vez por minuto, cada partida con la memoria del servidor que ocupa (junto a `maxGameMB`). Lo que hacen las conexiones de una misma dirección IP (rechazadas, mirando, saliendo) se escribe con `logLinesPerMinute` líneas por minuto como máximo, y lo que hacen las partidas que el servidor aloja para esa dirección, con otras tantas, para que nadie pueda llenarte el disco conectándose una y otra vez; el resto se resume en una línea por minuto. Ctrl+C o Ctrl+Inter lo detienen y, en Windows, también cerrar su ventana: antes avisa a los espectadores de que el servidor de retransmisión se cierra.

`wkbai-relay --new-key` muestra una buena clave (32 letras y cifras aleatorias) para copiarla en `relay.json`; una clave de menos de 16 caracteres funciona, pero el servidor avisa de que se puede adivinar. Pon la clave en `relay.json` y no en la línea de comandos: los demás usuarios de la máquina pueden ver la línea de comandos de un programa, pero no un archivo que solo tú puedes leer.

### Como servicio en Linux <!-- #as-a-service-on-linux -->

Para que arranque con el servidor y vuelva a funcionar si se detiene, dale un usuario propio y una unidad de systemd, `/etc/systemd/system/wkbai-relay.service` (aquí, el programa y su `relay.json` están en `/opt/wkbai-relay`):

```
[Unit]
Description=wkbai spectator relay
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/opt/wkbai-relay/wkbai-relay
User=wkbai-relay
Restart=on-failure

[Install]
WantedBy=multi-user.target
```

```
sudo useradd --system --no-create-home wkbai-relay
sudo chown wkbai-relay /opt/wkbai-relay/relay.json
sudo chmod 600 /opt/wkbai-relay/relay.json
sudo systemctl enable --now wkbai-relay
journalctl -u wkbai-relay -f
```

Encuentra el `relay.json` que tiene al lado. `systemctl stop` avisa a los espectadores de que el servidor de retransmisión se cierra y lo detiene en unos segundos; `journalctl -u wkbai-relay -f` muestra en directo lo que escribe. Con su propio usuario no puede abrir un puerto inferior al 1024; para usar uno, añade `AmbientCapabilities=CAP_NET_BIND_SERVICE` en `[Service]`.

El servidor de retransmisión pide búferes de socket de 4 MB, para que no se pierdan las ráfagas dirigidas a muchos espectadores; Linux concede como máximo `net.core.rmem_max` y `net.core.wmem_max` (a menudo 208 kB), y el servidor lo dice al arrancar. Para permitirlo, pon `net.core.rmem_max = 4194304` y `net.core.wmem_max = 4194304` en `/etc/sysctl.d/90-wkbai-relay.conf` y ejecuta `sudo sysctl --system`.

> wkbai: el servidor de retransmisión es propio de wkbai.
