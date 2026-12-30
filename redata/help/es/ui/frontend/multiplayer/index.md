---
title: Multijugador
order: 55
translation-of: 306fee31b5f6
---

# Multijugador <!-- #multiplayer -->

Juega con otras personas por una red local o por internet. Desde aquí creas una partida nueva en un mapa, abres una partida guardada para continuarla, te unes a una partida por su dirección o eliges una de la lista de partidas ofrecidas.

![La pantalla Multijugador, pestaña Buscar partidas](shot:frontend-multiplayer-games)

## Las pestañas <!-- #the-tabs -->

- **Nueva partida:** crear una partida nueva en un mapa.
- **Cargar partida:** abrir una partida guardada para seguir jugándola.
- **Buscar partidas:** las partidas que ofrecen otros, para unirte a una.

## Nueva partida <!-- #new-game -->

La lista de mapas, como en la [sala de escaramuza](../skirmish/settings.md#the-map-list). Elige uno, escribe tu nombre y pulsa **Crear**.

![La pantalla Multijugador, pestaña Nueva partida](shot:frontend-multiplayer)

## Cargar partida <!-- #load-game -->

Las partidas guardadas. Elige una y pulsa **Crear**: se abre la [sala de la partida guardada](mpload.md), donde decides quién juega con cada jugador guardado.

## Buscar partidas <!-- #find-games -->

Las partidas ofrecidas, agrupadas según dónde se han encontrado: primero la red local y después cada servicio de búsqueda de partidas en línea, con su nombre. Un encabezado indica si un servicio está desactivado, sigue iniciando sesión o ha fallado, y por qué. La lista se actualiza cada cinco segundos. Un servicio en línea necesita un servidor Nakama: consulta [Montar un servidor Nakama](../../../multiplayer/nakama-server.md).

Cada partida muestra:

- **Partida:** su nombre.
- **Mapa:** el mapa en el que se juega.
- **Jugadores:** los jugadores que hay y las plazas que tiene; «+n espect.» cuando se admiten espectadores.
- **Candado:** «bloqueada» cuando necesita contraseña.
- **Mods:** los mods del anfitrión, en verde si los tuyos encajan y en rojo si no. «otra versión» cuando el anfitrión usa otra versión de wkbai.
- **Ping:** lo que tarda un mensaje en ir al anfitrión y volver.
- La última columna: **sala** (aún no ha empezado) o **en curso** (todavía puedes unirte si hay una plaza libre, o mirar).

No puedes unirte a una partida gris; al seleccionarla, el motivo aparece en la parte inferior de la pantalla. Haz doble clic en una partida para unirte.

## Ocultar llenas y Ocultar bloqueadas <!-- #hide-full-and-hide-locked -->

Los dos interruptores redondos sobre la lista quitan de ella las partidas sin plazas libres y las que necesitan contraseña.

## Actualizar <!-- #refresh -->

Busca partidas de inmediato, sin esperar a la siguiente actualización de cada cinco segundos.

## Nombre <!-- #name -->

Tu nombre para los demás jugadores, de hasta 24 caracteres. Se conserva para la próxima vez. Hace falta para crear una partida y para unirse. El anfitrión guarda el nombre de cada invitado sin saltos de línea ni otros caracteres de control y sin espacios en los extremos; un carácter que no sea texto válido (de un cliente defectuoso o ajeno) aparece como «?», tanto en los nombres como en el chat.

## Dirección del anfitrión <!-- #host-address -->

La dirección del equipo al que quieres unirte: un nombre o una dirección IP, con `:port` si el anfitrión no usa el puerto habitual, el 1234 (por ejemplo, `192.168.1.20` o `example.org:1240`). Los espacios se ignoran. Se conserva para la próxima vez; con Intro en este campo te unes.

## Contraseña <!-- #password -->

**Al crear:** la contraseña que deben dar los invitados para unirse (vacía: puede unirse cualquiera). **Al unirte:** la contraseña del anfitrión. Se muestra con asteriscos.

## Crear <!-- #create -->

Crea una partida: en la pestaña Nueva partida se abre la [sala del anfitrión](host.md) con el mapa elegido; en la pestaña Cargar partida, la [sala de la partida guardada](mpload.md). Hace falta un nombre y haber elegido un mapa o una partida guardada. No aparece en la pestaña Buscar partidas.

## Unirse por IP <!-- #join-ip-address -->

Se une a la partida de la dirección del anfitrión; la [sala del invitado](guest.md) se abre y se conecta.

## Unirse <!-- #join-game -->

En la pestaña Buscar partidas: se une a la partida seleccionada (con la contraseña, si la tiene). Está en gris cuando no es posible unirse a la partida.

## Atrás <!-- #back -->

Vuelve al [menú principal](../main.md).

## Consejos <!-- #tips -->

- En una red local, las partidas aparecen solas en Buscar partidas; no hace falta escribir ninguna dirección.
- Para crear una partida por internet sin un servicio de búsqueda de partidas, el puerto 1234 (UDP) tiene que llegar hasta tu equipo, lo que puede exigir redirigirlo en tu router.
- El servicio de búsqueda de partidas en línea se configura en la página de [opciones En línea](../../../options/online.md).

> wkbai: el multijugador del original funcionaba a través de GameSpy, desaparecido hace mucho. El de wkbai tiene su propio juego en red, una lista de partidas locales, búsqueda de partidas en línea opcional, contraseñas, espectadores y la posibilidad de unirse a partidas en curso.
