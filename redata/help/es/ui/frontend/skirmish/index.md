---
title: Sala de escaramuza
order: 50
translation-of: e59c020da9d3
---

# Sala de escaramuza <!-- #skirmish-lobby -->

Prepara una partida en cualquier mapa contra generales IA: quién juega en cada posición inicial, el mapa y las reglas y (propio de wkbai) el día y la noche, las estaciones, el tiempo y el viento. Después pulsa Empezar.

Esta misma sala, con una lista de invitados y un chat, es la sala del anfitrión de una [partida multijugador](../multiplayer/host.md).

![La sala de escaramuza, pestaña Jugadores](shot:frontend-skirmish-players)

## Las pestañas <!-- #the-tabs -->

- **[Jugadores](players.md):** las posiciones iniciales: tú, generales IA o nadie, con colores y equipos.
- **[Ajustes](settings.md):** el mapa, los recursos iniciales, el modo de juego y los interruptores de las reglas.
- **[Estaciones y tiempo](weather.md):** el día y la noche, las estaciones, el tiempo, el cielo y la corriente de los ríos.
- **[Viento y mareas](wind.md):** la dirección y la fuerza del viento, si influye en la partida y el flujo y reflujo del mar.
- **[Alistar ejércitos](army.md):** solo en el modo Valhalla: las compañías con las que empieza tu ejército.

## Empezar <!-- #start -->

Empieza la partida con esta configuración. Está en gris mientras algo lo impida; el motivo aparece al lado en rojo.

## Por qué Empezar está en gris <!-- #why-start-is-grey -->

- **No has elegido ningún mapa:** elige uno en la [pestaña Ajustes](settings.md#the-map-list).
- **Generales IA en un mapa de islas:** la IA no sabe jugar en «Tres islas» ni en «Cuatro islas»; pon jugadores humanos en sus posiciones, déjalas vacías o elige otro mapa.
- **Dos jugadores con el mismo color:** cada jugador necesita un color propio; haz clic en un color en la [pestaña Jugadores](players.md#colour) para cambiarlo.
- **Valhalla sin ejército:** en el modo Valhalla, cada jugador humano debe reclutar un ejército en la [pestaña Alistar ejércitos](army.md).
- **Ninguna posición humana:** una de las posiciones tiene que ser tuya.
- En multijugador, además: un invitado que no está listo o una posición ocupada por un invitado que se ha ido.

## Preguntas al empezar <!-- #questions-at-the-start -->

Algunas configuraciones se permiten, pero antes se te pregunta:

- **Un solo jugador:** empezar sin ningún rival.
- **Todos en el mismo equipo:** nadie contra quien luchar.
- **Demasiados invitados** (multijugador): los invitados sin posición que superen el número de espectadores permitidos quedan fuera al empezar la partida.

## Atrás <!-- #back -->

Vuelve al [menú principal](../main.md). Esc hace lo mismo. La sala conserva su configuración para la próxima vez que la abras, hasta que cierres wkbai.

## Consejos <!-- #tips -->

- La sala recuerda el último mapa que elegiste; un mapa nuevo vuelve a preparar sus posiciones (tú en la primera, generales IA aleatorios en las demás).
- Pasa el ratón por encima de un general IA de la lista para leer su historia antes de elegirlo.

> wkbai: las comprobaciones previas al comienzo son las del original, en su mismo orden. Estaciones y tiempo, la IA Lua, la IA de ministerios, IA agresiva y Grabar la partida son propios de wkbai.
