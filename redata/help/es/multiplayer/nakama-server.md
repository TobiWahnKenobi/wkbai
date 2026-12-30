---
title: Montar un servidor Nakama
order: 61
parent: options
translation-of: f07ced25494c
---

# Montar un servidor Nakama <!-- #hosting-a-nakama-server -->

Esta guía te enseña paso a paso a poner en marcha tu propio servidor de lista de partidas para jugar a wkbai en línea. Solo lo necesitas si quieres que jugadores de fuera de tu red local encuentren las partidas de los demás en [Buscar partidas](../ui/frontend/multiplayer/index.md#find-games). Las partidas de tu red local se encuentran sin ningún servidor.

wkbai no trae ningún servidor oficial. Cualquiera puede alojar uno, para sí mismo, para sus amigos o para toda una comunidad. Cada jugador introduce luego su dirección en la página [En línea](../options/online.md) de las opciones.

## Qué hace el servidor <!-- #what-the-server-does -->

wkbai usa Nakama, un servidor de juegos de Heroic Labs. Nakama es software libre con la licencia Apache-2.0. wkbai no lo incluye: lo descargas de Heroic Labs al seguir esta guía.

El servidor hace tres cosas:

- **Inicio de sesión:** cada wkbai inicia sesión con un identificador aleatorio que crea la primera vez (se guarda en `matchmaking.json`, en tu carpeta de usuario, `%APPDATA%\wkbai`). Nakama crea una cuenta para él. No hay registro ni contraseña.
- **La lista de partidas:** quien crea una partida escribe su anuncio en el servidor (nombre, mapa, jugadores, bloqueo, mods, versión y direcciones de red) y lo vuelve a escribir cada 20 segundos. Buscar partidas omite un anuncio que no se ha escrito en 60 segundos, porque su anfitrión ya no está.
- **Encuentro y relé:** cuando te unes, los dos equipos intercambian primero sus direcciones a través del servidor e intentan conectarse directamente. Si no lo consiguen en unos 9 segundos, el tráfico de la partida pasa por el servidor (el relé).

wkbai no necesita nada especial en el servidor: ni módulo de servidor, ni scripts, ni clasificaciones; solo el propio Nakama con unos pocos ajustes. El código fuente de wkbai trae una configuración ya preparada, la carpeta `server`. Esta guía usa esa carpeta. El archivo `SOURCE.txt`, junto a `wkbai.exe`, dice dónde conseguir el código fuente de wkbai.

## Elige dónde se ejecuta <!-- #choose-where-it-runs -->

| | Un servidor alquilado (VPS) | Tu propio PC |
|---|---|---|
| Bueno para | un servidor que usa mucha gente, siempre encendido | probarlo, unos pocos amigos, una fiesta LAN por internet |
| Coste | una pequeña cuota mensual (1 CPU y de 1 a 2 GB de memoria bastan de sobra) | nada, pero tu PC tiene que estar encendido |
| Dirección | un nombre de dominio, con HTTPS | tu dirección de internet y un puerto, sin HTTPS |
| Necesita | un servidor Linux y un nombre de dominio | Docker Desktop y un puerto abierto en tu router |

Si solo quieres ver cómo funciona, empieza con [tu propio PC](#way-b-on-your-own-windows-pc). Para un servidor del que dependen otras personas, usa [un servidor alquilado](#way-a-on-a-rented-server).

## Opción A: en un servidor alquilado <!-- #way-a-on-a-rented-server -->

Esto pone en marcha Nakama, su base de datos (PostgreSQL), Caddy (un servidor web que obtiene un certificado HTTPS gratuito de Let's Encrypt) y, si quieres, un servidor STUN. Todos se ejecutan en Docker.

### 1. Alquila un servidor y un nombre <!-- #1-rent-a-server-and-a-name -->

1. Alquila un servidor Linux pequeño en cualquier empresa de alojamiento. Estos pasos dan por hecho que usas Ubuntu 24.04 LTS (64 bits). Apunta su dirección IP pública.
2. Consigue un nombre de dominio, o un subdominio de uno que ya tengas, por ejemplo `games.example.org`.
3. En los ajustes DNS de tu dominio, añade para ese nombre un **registro A** que apunte a la dirección IP del servidor (y un registro AAAA si el servidor tiene dirección IPv6). Puede pasar un rato hasta que el nombre funcione en todas partes.

### 2. Instala Docker <!-- #2-install-docker -->

Entra en el servidor por SSH y ejecuta el script de instalación de Docker, tal como lo muestra la documentación de Docker:

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

Comprueba que funciona:

```sh
sudo docker run hello-world
```

Muestra un breve saludo de Docker. El script instala también Docker Compose (`docker compose`). En los pasos siguientes, pon `sudo` delante de `docker`, a menos que hayas añadido tu usuario al grupo `docker`.

### 3. Abre el cortafuegos <!-- #3-open-the-firewall -->

El servidor necesita tener estos puertos abiertos a internet:

| Puerto | Para qué |
|---|---|
| TCP 22 | SSH, para que puedas seguir entrando |
| TCP 80 | Caddy, para obtener y renovar el certificado |
| TCP 443 | HTTPS: el inicio de sesión de wkbai, la lista de partidas y la conexión en tiempo real |
| UDP 3478 | el servidor STUN, si lo usas (paso 6) |

Con el cortafuegos del propio Ubuntu:

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

Muchas empresas de alojamiento tienen además un cortafuegos en su panel de control web. Abre allí los mismos puertos.

No abras nunca 7350, 7351 ni 5432 en este servidor: los puertos de Nakama y la base de datos se quedan dentro, y solo Caddy habla con internet. Consulta [Los puertos](#the-ports).

### 4. Consigue la carpeta server <!-- #4-get-the-server-folder -->

Copia en el servidor la carpeta `server` del código fuente de wkbai, por ejemplo con `git`:

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

O copia la carpeta con cualquier herramienta de transferencia de archivos (SFTP, `scp`) y entra en ella con `cd`. Contiene:

- `docker-compose.yml`: los cuatro programas y cómo arrancan;
- `nakama.yml`: los ajustes de Nakama para wkbai;
- `Caddyfile`: HTTPS para tu dominio;
- `make_env.py`: escribe tus claves;
- `README.md`: la misma instalación, en breve.

### 5. Crea tus claves <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

Usa tu propio nombre de dominio. Esto escribe al lado un archivo `.env` con tu dominio y claves aleatorias nuevas para todo lo que en Nakama tiene un valor predeterminado (consulta [Las claves](#the-keys)). Muestra lo que deben introducir los jugadores:

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

Guarda bien `.env` y haz una copia en otro sitio. Si lo pierdes y creas claves nuevas, todos los jugadores tendrán que introducir la nueva clave del servidor. `make_env.py` nunca sobrescribe un `.env` que ya existe.

### 6. Arráncalo <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

La primera línea arranca Nakama, PostgreSQL y Caddy. La segunda arranca además el servidor STUN (coturn, solo STUN). Es opcional, pero recomendable: dice a los jugadores cuál es su dirección pública, algo que necesitan la mayoría de las conexiones directas entre redes domésticas. Si no tienes uno propio, los jugadores usan uno público.

Observa cómo arranca Nakama:

```sh
docker compose logs -f nakama
```

Está listo cuando el registro dice `Startup done`. Pulsa Ctrl+C para dejar de mirar; el servidor sigue funcionando. Los contenedores vuelven a arrancar solos cuando se reinicia el servidor.

### 7. Compruébalo desde fuera <!-- #7-check-it-from-outside -->

Desde cualquier equipo:

```sh
curl https://games.example.org/healthcheck
```

La respuesta es `{}`. También puedes abrir esa dirección en un navegador. Si falla, consulta [Problemas](#problems).

### 8. Díselo a los jugadores <!-- #8-tell-the-players -->

Da a tus jugadores las dos líneas que mostró `make_env.py` y la dirección STUN, si la pusiste en marcha (`games.example.org:3478`). La clave del servidor está en los ajustes de cada jugador, así que no es ningún secreto: puedes publicarla junto con la dirección. Después, [configura wkbai](#set-up-wkbai).

## Opción B: en tu propio PC con Windows <!-- #way-b-on-your-own-windows-pc -->

Esto ejecuta Nakama y su base de datos con Docker Desktop en tu PC. Juegas en el mismo PC como siempre.

### 1. Instala Docker Desktop <!-- #1-install-docker-desktop -->

1. Descarga Docker Desktop para Windows de docker.com e instálalo. Usa WSL 2; deja que el instalador lo active si te lo pide, y reinicia cuando te lo indique.
2. Inicia Docker Desktop y espera a que diga que el motor está en marcha.
3. Abre PowerShell y comprueba:

   ```
   docker run hello-world
   ```

### 2. Crea una carpeta con los archivos <!-- #2-make-a-folder-with-the-files -->

1. Copia la carpeta `server` del código fuente de wkbai en una carpeta tuya, por ejemplo `C:\nakama`. De ella necesitas `nakama.yml` y `make_env.py`.
2. Crea las claves. Aquí vale cualquier nombre con un punto; la instalación en casa no lo usa, y puedes pasar por alto la línea `https://` que muestra:

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   Para esto hace falta Python (de python.org o de la Microsoft Store). Sin Python, escribe tú mismo el archivo `.env` en el Bloc de notas, con los mismos nombres que en [Las claves](#the-keys) y un valor aleatorio largo para cada uno, hecho solo de letras, cifras, `-` y `_`:

   ```
   POSTGRES_PASSWORD=...
   SERVER_KEY=...
   SESSION_KEY=...
   REFRESH_KEY=...
   CONSOLE_USER=admin
   CONSOLE_PASSWORD=...
   CONSOLE_SIGNING_KEY=...
   HTTP_KEY=...
   ```

3. En la misma carpeta, crea un archivo `docker-compose.home.yml` con este texto. Es la configuración de la carpeta `server` sin Caddy ni STUN, con el puerto de Nakama abierto en tu PC:

   ```yaml
   # Nakama for wkbai on a home PC (no HTTPS): docker compose -f docker-compose.home.yml up -d
   services:
     postgres:
       image: postgres:16-alpine
       restart: unless-stopped
       environment:
         POSTGRES_DB: nakama
         POSTGRES_PASSWORD: ${POSTGRES_PASSWORD:?run make_env.py first}
       volumes:
         - postgres:/var/lib/postgresql/data
       healthcheck:
         test: ["CMD", "pg_isready", "-U", "postgres", "-d", "nakama"]
         interval: 5s
         timeout: 5s
         retries: 10

     nakama:
       image: heroiclabs/nakama:3.41.0
       restart: unless-stopped
       depends_on:
         postgres:
           condition: service_healthy
       entrypoint:
         - /bin/sh
         - -ec
         - >
           /nakama/nakama migrate up --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama" &&
           exec /nakama/nakama --config /nakama/data/wkbai.yml
           --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama"
           --socket.server_key "${SERVER_KEY:?}"
           --session.encryption_key "${SESSION_KEY:?}"
           --session.refresh_encryption_key "${REFRESH_KEY:?}"
           --console.username "${CONSOLE_USER:?}"
           --console.password "${CONSOLE_PASSWORD:?}"
           --console.signing_key "${CONSOLE_SIGNING_KEY:?}"
           --runtime.http_key "${HTTP_KEY:?}"
       volumes:
         - ./nakama.yml:/nakama/data/wkbai.yml:ro
       ports:
         - "7350:7350"            # wkbai's port
         - "127.0.0.1:7351:7351"  # the console, this PC only
       healthcheck:
         test: ["CMD", "/nakama/nakama", "healthcheck"]
         interval: 10s
         timeout: 5s
         retries: 5

   volumes:
     postgres:
   ```

   El archivo de ejemplo de la propia Heroic Labs abre el puerto de la base de datos y la consola a toda tu red; este no.

### 3. Arráncalo <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

Espera a que aparezca `Startup done` y pulsa Ctrl+C. Abre `http://127.0.0.1:7350/healthcheck` en tu navegador: muestra `{}`.

Si el registro dice que Nakama no puede leer su archivo de configuración, escribe la ruta completa del archivo en la línea de `volumes` como lo muestra la guía de Docker de Heroic Labs para Windows, por ejemplo `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`.

### 4. Deja entrar a tus amigos <!-- #4-let-your-friends-in -->

En tu propio PC, wkbai llega al servidor en `http://127.0.0.1:7350`. Los jugadores de otros lugares necesitan una entrada a través de tu router:

1. En los ajustes de tu router, reenvía el **puerto TCP 7350** a la dirección local de tu PC (por ejemplo, `192.168.1.20`). Busca «reenvío de puertos» («port forwarding») en el manual de tu router.
2. Permite las conexiones TCP 7350 entrantes en el Firewall de Windows Defender si te lo pregunta, o añade una regla de entrada para ellas.
3. Averigua tu dirección pública de internet (te la muestra cualquier sitio web de los de «cuál es mi IP»). Tus amigos introducen `http://<that address>:7350`, con esa dirección, como **Servidor Nakama**.
4. La mayoría de las conexiones domésticas reciben de vez en cuando una dirección pública nueva. Con un nombre DNS dinámico gratuito, un mismo nombre apunta siempre a ella.

Reenvía solo 7350. No reenvíes nunca 7351 (la consola).

Esta opción no tiene HTTPS: el token de inicio de sesión viaja por internet sin cifrar. Entre amigos no importa; para un servidor público, usa [un servidor alquilado](#way-a-on-a-rented-server).

Algunos proveedores de internet comparten una dirección pública entre muchos clientes (CGNAT). En ese caso, el reenvío de puertos no puede funcionar: si la dirección que tu router muestra como propia no es la misma que muestran los sitios web, estás detrás de una de ellas. Usa entonces un servidor alquilado.

## Configurar wkbai <!-- #set-up-wkbai -->

Cada jugador, también el dueño del servidor, hace esto una vez:

1. Abre **Opciones** y ve a la página **En línea**.
2. **Servidor Nakama:** la dirección, por ejemplo `https://games.example.org` (servidor alquilado), `http://203.0.113.5:7350` (el PC de casa de alguien) o `http://127.0.0.1:7350` (el servidor está en este PC). Siempre con `https://` o `http://`, y con el puerto si no es el habitual.
3. **Clave del servidor Nakama:** la `SERVER_KEY` del archivo `.env` del servidor.
4. **Su nombre en la lista de partidas:** cualquier nombre, de hasta 40 caracteres, para el encabezado de las partidas de este servidor en Buscar partidas, por ejemplo el nombre de tu comunidad. Vacío: «Nakama».
5. **Partidas a través del servidor Nakama:** déjalo en **Si falla la directa**.
6. **Servidor STUN (dirección pública):** `games.example.org:3478` si el servidor tiene en marcha el servidor STUN; si no, déjalo vacío.
7. Pulsa **Aceptar**. wkbai inicia sesión enseguida.

[En línea](../options/online.md) explica cada uno de estos ajustes. Se guardan en `wkconfig.json`, donde tienen este aspecto:

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## Comprueba que funciona <!-- #check-that-it-works -->

1. Abre **Multijugador** y la pestaña **Buscar partidas**. Debajo de las partidas de la red local hay un encabezado con el nombre de tu servidor. Mientras wkbai inicia sesión, dice «(iniciando sesión)». Cuando está listo y nadie ha creado una partida, dice «(no hay partidas)». Si dice «(ha fallado: ...)», consulta [Problemas](#problems).
2. Crea una partida: elige un mapa en la pestaña **Nueva partida** y pulsa **Crear**. En la sala del anfitrión, marca tu servidor en la fila [Ofrecer por](../ui/frontend/multiplayer/host.md#offer-on). Un servidor que no está listo aparece ahí en gris y muestra su estado; deja el ratón encima para leer el motivo.
3. En otro equipo (con los mismos ajustes), la partida aparece bajo el encabezado de tu servidor en unos segundos. Tu propia partida nunca sale en tu propia lista.
4. Únete a ella. Lo primero que se intenta es una conexión directa; si no se establece en unos 9 segundos, wkbai pasa solo al relé.

wkbai inicia sesión al arrancar y cada vez que cambias un ajuste en la página En línea y pulsas Aceptar. Si el inicio de sesión falla, por ejemplo porque el servidor aún no estaba en marcha, vuelve a intentarlo cada 15 segundos más o menos mientras Buscar partidas esté abierta o mientras ofrezcas una partida en ese servidor. Si se pierde la conexión, vuelve a intentarlo solo, estés donde estés en wkbai, hasta que el servidor responda.

wkbai escribe además lo que ocurre en su consola, en líneas que empiezan por `Matchmaking: Nakama` (por ejemplo, `signed in at ...` o `sign-in failed: ...`).

## Problemas <!-- #problems -->

| Lo que muestra Buscar partidas | Qué significa | Qué hacer |
|---|---|---|
| (desactivado: no hay ningún servidor configurado ...) | El campo **Servidor Nakama** está vacío. | Introduce la dirección y pulsa Aceptar. |
| (ha fallado: ... no responde) | wkbai no puede llegar a la dirección. | Comprueba la dirección, `http` o `https`, y el puerto. ¿Está en marcha el servidor (`docker compose ps`)? ¿Está abierto el puerto en el cortafuegos, en el panel del alojamiento o en el router? ¿Responde `/healthcheck` en un navegador? |
| (ha fallado: el servidor rechazó el inicio de sesión (...)) | El servidor respondió, pero no aceptó la clave. | Introduce exactamente la `SERVER_KEY` del servidor, sin espacios. Un campo vacío equivale a `defaultkey`, que un servidor instalado de esta forma no acepta. |
| (ha fallado: no se entendió la respuesta del servidor al inicio de sesión) | En esa dirección respondió algo que no es Nakama, por ejemplo una página web. | Comprueba la dirección; si usas tu propio proxy inverso, comprueba que lo pasa todo al puerto 7350 de Nakama. |
| (ha fallado: la conexión en tiempo real: ...) | El inicio de sesión funcionó, pero la conexión en tiempo real (un WebSocket en `/ws`) no. | Un proxy inverso o un cortafuegos que bloquea los WebSockets. El Caddy de la carpeta `server` los deja pasar. |
| (ha fallado: se ha perdido la conexión con el servidor) | El servidor se detuvo o se cortó la red. | Espera: wkbai vuelve a iniciar sesión solo, con un intento cada 15 segundos, y vuelve a anunciar allí la partida que hayas creado. Si continúa, revisa el servidor. |
| Las partidas aparecen y luego desaparecen | El anfitrión se detuvo o perdió la conexión con el servidor: los anuncios que no se han escrito en 60 segundos se omiten. Cuenta el reloj del servidor, así que un reloj mal puesto en el PC de un jugador no importa. | Pregunta al anfitrión. Si sigue ofreciendo la partida, esta vuelve a aparecer cuando su wkbai haya iniciado sesión de nuevo. |
| Unirse siempre acaba fallando al cabo de un rato | No hay conexión directa, y el relé está desactivado o no responde. | Pon **Partidas a través del servidor Nakama** en **Si falla la directa** o **Siempre** en el PC que se une. |
| Una partida está en gris, «otra versión» | El anfitrión usa otra versión de wkbai. | Los dos jugadores necesitan la misma versión. |

Unirse es más rápido, y el servidor carga con menos, cuando funciona la conexión directa. Ayudan estas cosas:

- un servidor STUN (el tuyo o el público predeterminado), para que cada lado conozca su dirección pública;
- reenviar en el router del anfitrión el puerto UDP 1234, el propio del juego ([hostPort](../options/config-file.md#hostport)), al PC del anfitrión. No es obligatorio: wkbai se abre paso solo en la mayoría de los routers.

## Los puertos <!-- #the-ports -->

| Puerto | Programa | ¿Abierto a internet? |
|---|---|---|
| TCP 7350 | Nakama: inicio de sesión, lista de partidas y conexión en tiempo real (HTTP y WebSocket). El único puerto de Nakama que usa wkbai. | PC de casa: sí, reenvíalo. Servidor alquilado: no, Caddy le reenvía el tráfico. |
| TCP 443, TCP 80 | Caddy: HTTPS delante de 7350, y el certificado | Servidor alquilado: sí |
| UDP 3478 | el servidor STUN (coturn) | sí, si lo usas |
| TCP 7351 | la consola de Nakama | nunca |
| TCP 7349 | la API gRPC de Nakama (wkbai no la usa) | no; la carpeta `server` no lo publica |
| TCP 5432 | la base de datos | nunca |

## Las claves <!-- #the-keys -->

Un servidor Nakama nuevo arranca con claves predeterminadas que todo el mundo conoce. La guía de configuración de Heroic Labs dice que hay que cambiarlas antes de abrirlo al público. `make_env.py` escribe en `.env` un valor aleatorio nuevo para cada una, y `docker-compose.yml` se los pasa a Nakama:

| En `.env` | Ajuste de Nakama | Predeterminado | Qué es |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | La clave que envía cada cliente para iniciar sesión. Los jugadores la introducen como **Clave del servidor Nakama**. No es secreta. |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | Firma los tokens de sesión de los jugadores. Secreta. |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | Firma los tokens de renovación. Secreta. |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | Tu acceso a la consola. Secretos. |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | Firma los inicios de sesión en la consola. Secreta. |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | Para llamadas entre servidores; wkbai no la usa, pero no debe quedarse en su valor predeterminado. Secreta. |
| `POSTGRES_PASSWORD` | la contraseña de la base de datos | | Solo la usa Nakama. Secreta. |

Cambiar más tarde una clave secreta no hace daño: los jugadores simplemente vuelven a iniciar sesión. Si cambias `SERVER_KEY`, todos los jugadores deben introducir la nueva.

## Los ajustes de nakama.yml <!-- #the-settings-in-nakamayml -->

El `nakama.yml` de la carpeta `server` cambia para wkbai algunos valores predeterminados de Nakama. Mantenlos:

- **`session.token_expiry_sec: 3600`:** una sesión dura una hora; wkbai vuelve a iniciar sesión antes de que termine.
- **`socket.max_message_size_bytes: 8192`:** una partida que pasa por el relé envía mensajes de unos 3,3 KB. El límite predeterminado de Nakama es de 4096 bytes.
- **`socket.outgoing_queue_size: 256`:** cuántos mensajes pueden esperar a un jugador lento antes de que Nakama lo desconecte. Una partida que pasa por el relé envía mucho al empezar. El propio wkbai tiene como máximo 32 mensajes de juego a la vez en camino hacia un jugador y espera a que hayan llegado, así que un invitado con una conexión lenta no queda desconectado; solo tarda más en unirse.

## HTTPS <!-- #https -->

wkbai admite direcciones `https://`. En ese caso usa también, por sí solo, un WebSocket cifrado (`wss://`) para la conexión en tiempo real; no hay que ajustar nada más. Usa el HTTPS del propio Windows, así que el certificado debe ser uno en el que Windows confíe, como los de Let's Encrypt. Un certificado autofirmado se rechaza.

- El Caddy de la carpeta `server` se encarga de todo esto.
- Con tu propio proxy inverso (nginx, Apache, Traefik), reenvíalo todo al puerto 7350 de Nakama, incluido el cambio a WebSocket en `/ws`.
- Nakama también puede servir HTTPS por sí mismo (`socket.ssl_certificate` y `socket.ssl_private_key`), pero la guía de configuración de Heroic Labs no lo recomienda para un servidor en producción.

## La consola <!-- #the-console -->

Nakama tiene una consola web donde ves las cuentas y los anuncios guardados y puedes expulsar una cuenta. Solo es accesible en el propio servidor (puerto 7351).

- **En tu propio PC:** abre `http://127.0.0.1:7351`.
- **En un servidor alquilado:** abre un túnel SSH desde tu PC y luego abre `http://127.0.0.1:7351` en tu PC:

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

Entra con `CONSOLE_USER` y `CONSOLE_PASSWORD` de `.env`. Mientras alguien tiene creada una partida, su anuncio es un objeto de almacenamiento de la colección `wkbai_games`.

## Actualizar <!-- #updating -->

1. Lee las notas de la nueva versión en la página de Nakama en GitHub (github.com/heroiclabs/nakama/releases).
2. Haz una [copia de seguridad](#backups).
3. En `docker-compose.yml` (o `docker-compose.home.yml`), cambia la versión de `image: heroiclabs/nakama:3.41.0` por la nueva.
4. Reinicia con la nueva versión:

   ```sh
   docker compose pull
   docker compose up -d
   ```

   (con `-f docker-compose.home.yml` en un PC de casa). La base de datos se actualiza en cada arranque (`nakama migrate up`), antes de que Nakama se inicie.

wkbai se probó con Nakama 3.41.0, la versión de la carpeta `server`. La guía de Docker de Heroic Labs muestra la 3.37.0, y ya hay versiones más nuevas (la 3.42.0 en el momento de escribir esto). wkbai usa solo las funciones básicas de Nakama (inicio de sesión por dispositivo, almacenamiento, partidas a través del relé), que una versión 3.x más nueva debería conservar, pero haz pruebas antes de cambiar un servidor que usan otras personas.

Los demás programas se actualizan igual: `postgres:16-alpine` y `caddy:2` reciben correcciones con `docker compose pull`. No cambies la versión principal de PostgreSQL (16) con una base de datos ya llena sin trasladar tú mismo los datos.

## Copias de seguridad <!-- #backups -->

Todo está en la base de datos: las cuentas y los anuncios actuales. Nada de eso es valioso, porque los jugadores obtienen una cuenta nueva al volver a iniciar sesión. Lo que importa es `.env`, así que guarda una copia.

Para guardar la base de datos de todos modos:

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` lo detiene todo y conserva los datos.
- `docker compose down -v` borra además la base de datos. Úsalo solo para empezar de cero.

## Sobre la base de datos <!-- #about-the-database -->

Heroic Labs admite oficialmente CockroachDB, y Nakama funciona con cualquier base de datos compatible con PostgreSQL. Su guía de Docker usa PostgreSQL, igual que la carpeta `server` de wkbai (PostgreSQL 16). Para un servidor de lista de partidas, PostgreSQL es todo lo que necesitas.

## Conviene saber <!-- #things-to-know -->

- **Costes:** la lista de partidas en sí es diminuta: una pequeña escritura por partida creada cada 20 segundos, y una petición de la lista cada pocos segundos por cada jugador que mira Buscar partidas. Una partida que pasa por el relé lleva todo su tráfico, unos 120 KB al empezar y luego un flujo constante, así que lo que más ahorra es un servidor STUN que permita conectar directamente la mayoría de las partidas.
- **Las direcciones son visibles:** un anuncio contiene la dirección pública y las direcciones de red local del anfitrión, como en cualquier lista de partidas en línea. Las ven todos los que usan el servidor.
- **Sin moderación:** cualquiera que tenga la clave del servidor puede iniciar sesión y anunciar partidas. Cada cuenta solo puede escribir su propio anuncio, pero son posibles los anuncios basura. Puedes expulsar una cuenta en la consola.
- **Un servidor a la vez:** wkbai muestra las partidas de un solo servidor Nakama. Los jugadores que quieran encontrarse deben usar el mismo servidor.

> wkbai: el juego en línea del original funcionaba con GameSpy, que ya no existe. Este servidor es el sustituto propio de wkbai. wkbai no está afiliado a Heroic Labs.
