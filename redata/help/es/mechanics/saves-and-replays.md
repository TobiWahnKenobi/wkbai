---
title: Partidas guardadas y grabaciones
order: 220
translation-of: 5dcc459c965d
---

# Partidas guardadas y grabaciones <!-- #saves-and-replays -->

## Guardar <!-- #saving -->

- **Guardar partida** y **Guardar como** están en el menú de la partida (Esc). Las partidas se guardan en tu propia carpeta (`saved\Save_Games` dentro de `%APPDATA%\wkbai`), nunca en la carpeta del juego.
- Una partida guardada contiene la partida entera: cada unidad y edificio con sus órdenes (las patrullas con sus puntos y el siguiente, el objetivo del punto de reunión de un edificio con el lugar donde se vio por última vez), las reservas y las investigaciones de los jugadores, las relaciones, las ofertas y el estado de la IA. También conserva las marcas de los objetivos en el minimapa y, si un general IA ha relevado a un jugador, qué clase de jugador era antes, para que quien vuelva a ocupar el puesto lo juegue como antes. Una partida cargada sigue tal como estaba: una formación que se está formando o que marcha continúa con cada miembro en su sitio y a su paso; una unidad que espera a que acabe una acción que no se puede interrumpir (un lanzacohetes que se engancha, la subida por una torre de asedio, la mecha de una carreta explosiva) recibe después su siguiente orden; un ataque contra un enemigo inalcanzable se abandona igual; las unidades ociosas siguen activando los scripts que las esperan, quien se entrena se aparta de su muñeco, quien trabaja en su árbol o su campo sigue exactamente como lo habría hecho, una unidad conserva su tamaño (y sus flechas salen de la misma altura), una flecha o un disparo en el aire sigue volando, y un ejército de la IA que ha dejado de perseguir a un enemigo que huye sigue sin molestarlo durante el resto de sus 30 segundos; también se conservan los valores que los scripts del juego guardan para cada jugador acerca de otro. La [visión nocturna](day-night.md#night-sight) sigue siendo tan corta como era, y una [revelación breve](fog-of-war.md#brief-reveals) termina cuando habría terminado; un general IA conserva su carácter y sus ajustes. Si vuelves a guardar una partida cargada, se escribe el mismo archivo. wkbai guarda sus propios añadidos junto al archivo de la partida: los ajustes de la IA, el tiempo y la estación, los disfraces, el historial de las unidades y la cronología. Si había hielo, mareas o corrientes en los ríos, una partida cargada los tiene desde el primer momento, y lo mismo vale para un invitado que se une o vuelve a unirse a una partida en curso.
- **Cargar** (desde el menú principal o el de la partida) devuelve la cámara de cada persona a su posición inicial.
- **Borrar:** la pantalla Cargar partida puede borrar tus propias partidas guardadas; las del juego no se pueden borrar.
- **Multijugador:** solo guarda el anfitrión, y también cada invitado cuando el anfitrión deja una partida en curso ([multijugador](multiplayer.md#the-host)). Una partida guardada conserva los generales IA con los que se jugó.

wkbai guarda las partidas en el formato de texto del original y lee las del original.

## Lo que no se guarda <!-- #not-kept-by-a-save -->

- El plan que la IA tiene en marcha empieza de nuevo después de cargar (sus ciudades, ejércitos y órdenes se mantienen).
- Las ventanas de texto de la partida que estaban abiertas al guardar no vuelven a aparecer.
- Las unidades y los edificios que no existen en los datos del juego (en una partida de un mapa o un mod hecho para otros) se omiten, con todo lo que contienen; el resto de la partida se carga.
- Una partida guardada dañada (falta una línea, un número está fuera de rango) se carga igualmente, sin lo que no se puede leer. Si está tan recortada que ha perdido los datos del juego o el nivel, no se puede jugar: wkbai dice «La partida guardada … está dañada o no es una partida guardada» y se cierra.

## Grabaciones <!-- #recordings -->

> **wkbai.** Grabar partidas y volver a verlas es propio de wkbai.

- Activa **Grabar la partida** en los ajustes de la sala. El anfitrión de una partida multijugador también graba, y en una partida en lockstep lo hacen además todos los invitados. Un invitado también puede grabar por su cuenta las partidas a las que se une ([la opción](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- Una grabación no es una película: guarda el comienzo y cada orden que se dio, de modo que la partida se puede volver a jugar exactamente como fue. Una partida de 25 minutos sin órdenes de personas ocupa unos pocos bytes; una con las tuyas, algo más.
- Como la partida se vuelve a jugar, una grabación hecha con otra versión de wkbai puede transcurrir de otro modo que la partida que grabó. Así ocurre con las grabaciones de la 0.9.2 o anteriores con jugadores IA o disparos: la IA juega ahora de otra forma y los proyectiles aciertan a las unidades mucho más a menudo.
- Las grabaciones se guardan en `saved\Recordings`, una carpeta por partida.
- Si no se puede seguir escribiendo una grabación (por ejemplo, con el disco lleno), termina en la última parte que se escribió entera y la partida continúa; el [registro](../troubleshooting.md#the-log) lo indica. Al verla, la partida llega hasta ese punto. Una grabación que ni siquiera puede empezar no deja nada en la lista.

## Ver una grabación <!-- #watching-a-replay -->

Abre **Cargar partida → Grabaciones** ([controles de la grabación](../ui/hud/replay-controls.md)). La lista muestra el nombre, el mapa, la fecha y la duración de cada una; con *Renombrar* le pones el nombre que quieras.

- Miras como el jugador que grabó, **sin niebla de guerra**, y no puedes dar órdenes.
- **Controles:** pausa y reproducción (P), velocidades de 0,5× a 16× (+ y − del teclado numérico) y un salto hacia delante. Una grabación no puede retroceder.
- **La barra de progreso** marca las batallas de la partida (rojo) y los nuevos asentamientos (blanco); haz clic en una marca para saltar a ella.
- **Avisos** en la parte superior: batallas y asedios, edificios terminados, destruidos o capturados, jugadores derrotados y unidades entrenadas, con marcas en el minimapa. **L** abre la lista completa; haz clic en una entrada para llevar allí la cámara.
- Una grabación dañada se reproduce sin lo que no se puede leer (se omite una orden para una unidad que no existe). Una que no se puede leer en absoluto se rechaza con un mensaje «Error:», y wkbai se cierra.

![Una grabación con sus controles, la barra de progreso y el aviso de una batalla](shot:mech-replay-viewer)
