---
title: Chat y avisos
order: 60
translation-of: b284559e6567
---

# Chat y avisos <!-- #chat-and-notices -->

![Líneas de chat a la izquierda, con la línea de escritura abierta](shot:hud-chat)

## Chat <!-- #chat -->

En una partida multijugador, los últimos mensajes aparecen a la izquierda de la pantalla, bajo la velocidad del juego, en dorado claro sobre una franja tenue: hasta ocho líneas, cada una con el nombre del remitente delante («Anna: ¿listos?»). Ese nombre lo pone el propio anfitrión, así que nadie puede escribir en nombre de otro jugador: si Ben escribe «Anna: me rindo», se lee «Ben: Anna: me rindo». Una línea se desvanece 15 segundos después de llegar. En un jugador no hay chat.

### Escribir un mensaje <!-- #typing-a-message -->

1. Pulsa **Tab** o **Intro** (acción de teclado [Chat](../../controls/keys.md#game)). Se abre una línea «Decir:» bajo los mensajes, y todos los mensajes recientes vuelven a verse mientras está abierta.
2. Escribe el mensaje.
3. **Tab** cambia a quién va dirigido: «Decir:» es para todos los jugadores; «A los aliados:» (en azul), solo para los jugadores aliados contigo. La elección se conserva para tu próximo mensaje.
4. **Intro** lo envía; **Esc** cierra la línea sin enviar nada.

Mientras la línea está abierta, el juego no atiende a ninguna tecla: la W y las demás letras van al texto.

Un mensaje admite unas 200 letras (menos con acentos y otros alfabetos). Puedes enviar cinco seguidos y después uno por segundo: el anfitrión descarta los que pasen de ahí y te dice «(Demasiadas líneas a la vez: espera un momento.)».

Un mensaje a los aliados aparece en azul claro, con «(a los aliados)» tras el nombre del remitente, y solo en las pantallas del remitente y de los jugadores que son sus aliados en ese momento. No lo ven los espectadores, ni tampoco los jugadores derrotados que se quedan a mirar (mientras los demás siguen jugando, lo que escribe quien mira llega solo a los demás que miran).

### El chat de los espectadores <!-- #spectators-chat -->

Los espectadores leen los mensajes para todos los jugadores (no los dirigidos a los aliados), pero lo que escribe un espectador llega solo a los demás espectadores. Su línea pone «A los espectadores:» (Tab no la cambia) y sus mensajes aparecen en gris claro con «(espectadores)» tras el nombre. El anfitrión los pasa del equipo de un espectador a los de los demás: nunca llegan al equipo de un jugador ni se guardan en las grabaciones. Los espectadores que miran por un [servidor de retransmisión](../../multiplayer/spectator-relay.md) escriben solo a los demás espectadores de ese servidor.

## Avisos <!-- #notices -->

Las noticias diplomáticas aparecen en el centro de la pantalla, bajo la barra superior, en el color del jugador al que se refieren: una oferta recibida o retirada, un cambio de relación, un tributo recibido. Cada aviso dura 8 segundos y se desvanece en otros dos.

## Mensajes de los generales IA <!-- #messages-from-ai-generals -->

Los generales IA te escriben: amenazas, exigencias, ofertas. Sus mensajes llegan en una ventana con marco, con el retrato del general y su nombre en su color. Se muestran de uno en uno; pulsa **Aceptar** para ver el siguiente. Consulta [Ventanas de texto](text-windows.md#ai-generals-messages).
