---
title: Cargar partida
order: 30
translation-of: ba703abaa134
---

# Cargar partida <!-- #load-game -->

Abre una partida guardada o reproduce una grabada. Se llega desde el [menú principal](main.md) y desde el [menú de la partida](ingame-menu.md).

![Cargar partida con la lista de partidas guardadas](shot:frontend-load)

## Las pestañas <!-- #the-tabs -->

- **Escaramuza:** todas las partidas guardadas: las que has guardado tú y los escenarios guardados que trae el juego (como «Torreón de Marjoria»).
- **Campaña** y **Multijugador:** de momento en gris. Las partidas guardadas aún no se clasifican por modos, así que están todas en Escaramuza.
- **Grabaciones:** las partidas grabadas, más abajo.

## La lista <!-- #the-list -->

Una fila por partida guardada, por nombre. Haz clic en una para seleccionarla; un doble clic la carga enseguida. La rueda del ratón desplaza la lista; si hay más partidas de las que caben, también lo hace la barra de desplazamiento de la derecha.

## Grabaciones <!-- #replays -->

Las partidas grabadas con **Grabar la partida** en la [pestaña Ajustes](skirmish/settings.md#record-game) de la sala de escaramuza, de la más reciente a la más antigua, en cuatro columnas:

- **Nombre:** el nombre de la grabación (al principio, el mapa, la fecha y la hora).
- **Mapa:** el mapa en el que se jugó.
- **Fecha:** cuándo.
- **Duración:** cuánto duró la partida.

Una grabación vuelve a jugar toda la partida dentro del propio juego, tal como ocurrió, sin niebla de guerra. Mientras se reproduce puedes pausarla, cambiar su velocidad y saltar hacia delante; consulta [ver una grabación](help:ui/hud/replay).

![La pestaña Grabaciones](shot:frontend-load-replays)

## Cargar <!-- #load -->

Carga la partida guardada seleccionada o inicia la grabación seleccionada. Un doble clic en una fila hace lo mismo.

## Renombrar <!-- #rename -->

Solo en la pestaña Grabaciones: da un nombre nuevo a la grabación seleccionada. Se abre un recuadro con el nombre para que lo cambies; **Aceptar** (o Intro) guarda el nombre nuevo, **Cancelar** (o Esc) lo deja como estaba. Solo cambia el nombre que se muestra, no la carpeta de la grabación.

## Eliminar <!-- #delete -->

Elimina la partida guardada seleccionada, después de preguntarte. Solo puedes eliminar las que has guardado tú; las partidas y los niveles del propio juego no se pueden eliminar, y para ellos el botón sigue en gris. Los archivos que acompañan a la partida guardada se borran con ella.

## Empezar en pausa <!-- #start-paused -->

El ajuste a la derecha de Atrás, desactivado al principio. Activado: una partida guardada o una grabación espera una vez cargada. La partida guardada muestra el tiempo, el viento y la marea con que se guardó, y continúa cuando pulsas la tecla de pausa (P). La grabación empieza con su propia [tecla de pausa](../../controls/keys.md#replays) (también P al principio) o con el botón de reproducir; un salto hacia delante la hace avanzar y la deja en pausa. Es el mismo ajuste que en la sala de escaramuza: consulta [Empezar en pausa](skirmish/settings.md#start-paused).

## Atrás <!-- #back -->

Vuelve a la pantalla de la que venías. Esc hace lo mismo.

## Consejos <!-- #tips -->

- Tus partidas guardadas están en tu carpeta de usuario, `%APPDATA%\wkbai\saved\Save_Games`, nunca en la carpeta del juego.
- Una partida multijugador guardada se continúa desde [Multijugador > Cargar partida](multiplayer/index.md#load-game), no desde aquí, para que los demás jugadores puedan volver a ocupar sus puestos.

> wkbai: las grabaciones son propias de wkbai. Las partidas se guardan en el formato de texto del juego original.
