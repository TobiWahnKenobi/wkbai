---
title: Crear una partida
order: 10
translation-of: 20be6c3ceda5
---

# Crear una partida <!-- #hosting-a-game -->

La sala del anfitrión es la [sala de escaramuza](../skirmish/index.md) con los invitados que se han unido, un chat y algunos ajustes más. La partida se ejecuta en el equipo del anfitrión; los equipos de los invitados la muestran y envían sus órdenes.

![La sala del anfitrión con dos invitados](shot:frontend-mphost)

## Los invitados <!-- #the-guests -->

La lista junto a la historia del general, bajo «Jugador (tu nombre, anfitrión)»: todos los invitados que se han unido. Un invitado que ocupa una posición muestra el número de esta y si está **Listo** o **no preparado**; uno sin posición muestra solo su nombre. «Esperando a que se unan jugadores…» significa que aún no ha llegado nadie.

- **Dar un puesto a un invitado:** selecciona una posición en la lista de posiciones iniciales y haz clic en el invitado. Un invitado también puede ocupar una posición libre (la de un general IA o una vacía) desde su propia pantalla.
- **Eliminar:** aparece al final de la fila que está bajo el ratón; un clic desconecta a ese invitado.

## Chat <!-- #chat -->

Debajo de los invitados: los mensajes de la sala. Escribe en la línea de abajo y pulsa Intro para enviar.

## Ofrecer por <!-- #offer-on -->

La fila de abajo a la izquierda: dónde se ofrece la partida. La red local está siempre marcada. Puedes marcar cada servicio de búsqueda de partidas en línea que hayas configurado para que la partida aparezca también allí; si alguno no está listo, muestra su estado, y al pasar el ratón por encima verás más detalles. Si un servicio pierde la conexión, wkbai vuelve a iniciar sesión y a publicar tu partida por su cuenta. Para configurar un servicio: las opciones de [En línea](../../../options/online.md) y [Montar un servidor Nakama](../../../multiplayer/nakama-server.md).

## Jugadores agente en la partida <!-- #agent-players-in-the-game -->

Cuando un invitado (o tú) deja que un programa juegue mediante el control por agente, una línea amarilla abajo da sus nombres, en todas las pestañas. La ven todos los que están en la sala.

## Los ajustes del anfitrión <!-- #the-hosts-settings -->

En la [pestaña Ajustes](../skirmish/settings.md), el anfitrión tiene además estos:

## Bloquear servidor <!-- #lock-server -->

Activado: no pueden unirse más invitados. Los que ya están se quedan. Si vuelves a crear la partida, se desbloquea.

## La IA sustituye a los que se van <!-- #ai-takes-over-players-who-leave -->

Activado al principio: cuando un invitado abandona una partida en curso, un general IA toma el mando de su bando, con « (AI)» tras el nombre. Otro invitado puede ocupar más tarde ese puesto. Desactivado: nadie vuelve a jugar ese bando.

## Permitir espectadores <!-- #allow-spectators -->

Desactivado al principio. Activado: los invitados sin posición pueden ver la partida, y se puede entrar en una partida en curso para mirar. **como máximo** fija cuántos: de 1 a 12, al principio 4 (hasta 200 por retransmisión). Los espectadores ven todo el mapa y leen el chat dirigido a todos los jugadores; lo que escriben llega solo a los demás espectadores.

**Espectadores: como invitados** o **por retransmisión** elige dónde miran: como invitados tuyos, en directo, o en un [servidor de retransmisión](../../../multiplayer/spectator-relay.md), que les muestra la partida más tarde (**Retraso**) y se ocupa de ellos en lugar de tu equipo. La contraseña **Espectadores** de la pantalla Multijugador permite que otros miren sin dejarles jugar ([contraseñas](../../../multiplayer/spectator-relay.md#passwords)).

## Tiempo de pausa <!-- #pause-time -->

**Pausa: 5 min cada uno** y **por cada 30 min** (al principio): cada jugador, también el anfitrión, puede pausar la partida ese número de minutos por cada tantos minutos de partida. Haz clic en cualquiera de los dos botones para recorrer las opciones; **Pausa: desactivada** significa que nadie puede pausar.

- El tiempo se le descuenta a quien ha pausado. Cualquiera puede pulsar P para seguir, y eso no cuesta nada.
- Cuando un jugador agota su tiempo de pausa, la partida sigue sola y ese jugador no puede volver a pausar hasta que empiece el periodo siguiente. El tiempo de partida no corre durante la pausa, así que una pausa larga nunca acorta el periodo.
- Si un jugador se va mientras la partida está en pausa por él, no la deja esperando: la partida sigue enseguida.
- Cuando la partida sigue sola, el chat de todos los jugadores explica por qué («A Anna se le ha agotado el tiempo de pausa (5 min cada 30): la partida continúa», o que Anna ha salido durante la pausa).
- Durante la pausa, la línea bajo el panel superior dice quién ha pausado y cuánto le queda de su tiempo de pausa.
- La velocidad del juego no se puede cambiar en una partida multijugador: se mantiene la normal, y + y − del teclado numérico no hacen nada.

## Mods <!-- #mods -->

Cómo deben ser los mods de los invitados (un clic pasa a la opción siguiente):

- **Mods: misma lógica de juego que el anfitrión** (al principio): los mods que cambian las reglas deben ser los mismos que los tuyos; los que solo cambian el aspecto o los sonidos son libres.
- **Mods: el anfitrión envía los suyos:** un invitado al que le falten tus mods que cambian las reglas recibe de ti sus archivos para esta partida y después vuelve a sus propios mods.
- **Mods: ninguno:** los invitados no pueden tener ningún mod.
- **Mods: solo los del anfitrión:** los invitados solo pueden tener mods que tú tengas activados (o los que indique el ajuste [`modAllowList`](../../../options/config-file.md#modallowlist)).

Si un invitado no cumple, se le rechaza y se le dice el motivo.

## Versiones <!-- #builds -->

Qué wkbai deben usar los invitados (un clic pasa a la opción siguiente):

- **Versiones: cualquiera con esta versión de red:** cualquier wkbai que use la misma versión de red. Es lo mínimo imprescindible: a un invitado con otra versión de red siempre se le rechaza, con el motivo.
- **Versiones: la del anfitrión** (al principio): la misma versión que la tuya, sin modificar.
- **Versiones: idénticas a la del anfitrión:** un programa idéntico al tuyo, comprobado con una prueba cuando el invitado se conecta.

## Jugadores agente <!-- #agent-players -->

**Jugadores agente: permitidos** (al principio) o **no permitidos**: si pueden unirse invitados cuya partida juega un programa mediante el [control por agente](../../../options/agent-control.md).

## Empezar <!-- #start -->

Empieza la partida cuando todos los invitados tienen una posición (o pueden mirar) y están listos; consulta [por qué Empezar está en gris](../skirmish/index.md#why-start-is-grey).

## Atrás <!-- #back -->

Cierra la sala y deja de ofrecer la partida: todos los invitados quedan desconectados. Esc hace lo mismo.

## Consejos <!-- #tips -->

- El modo trucos nunca está disponible en multijugador.
- Una partida multijugador guardada se abre desde la pestaña Cargar partida de la pantalla Multijugador; consulta [la sala de la partida guardada](mpload.md).

> wkbai: Bloquear servidor es del original. Los espectadores, el relevo por la IA, la entrada en partidas en curso y las comprobaciones de mods y versiones son propios de wkbai.
