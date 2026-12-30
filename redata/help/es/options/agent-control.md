---
title: Control por agente
order: 70
translation-of: cfb1105b2d2f
---

# Control por agente <!-- #agent-control -->

Permite que un programa de este equipo, por ejemplo un asistente de IA o un script de pruebas, juegue a wkbai igual que tú: mueve el cursor, hace clic y pulsa teclas, y el juego lo convierte en órdenes exactamente como hace contigo. Nunca da órdenes al juego de otra manera. Desactivado de forma predeterminada.

Cuando el control por agente está activado, todos pueden verlo: «[AGENTE]» detrás del nombre del jugador en la sala, una línea bajo la sala y bajo la barra superior de la partida que dice quién lo tiene activado, una línea en el chat cuando se activa o se desactiva y, en tu propia pantalla, un aviso y el cursor dibujado con la etiqueta «AGENTE». Un anfitrión puede rechazar a estos jugadores (consulta [Jugadores agente](../ui/frontend/multiplayer/host.md#agent-players)).

![La página «Control por agente»](shot:options-agent)

## Control por agente <!-- #agent-control -->

En pantalla se llama «Control por agente (un programa de este equipo juega por ti)». Activado: wkbai espera a un programa de este equipo en el puerto de abajo. Desactivado (predeterminado): nada puede conectarse. Se aplica al pulsar Aceptar.

Mientras el programa tiene el mando, tu ratón y tu teclado no responden en la ventana del juego, salvo **Ctrl+Alt+F12** ([`agentTakeOver`](help:key/agentTakeOver)), que te devuelve el mando; púlsalo otra vez para dárselo de nuevo al programa.

## Su puerto <!-- #its-port -->

En pantalla se llama «Su puerto (solo 127.0.0.1)»: el puerto de red al que se conecta el programa, de 1024 a 65535. Vacío: 7790. Solo pueden conectarse programas de este mismo equipo.

## Límite humano: acciones por minuto <!-- #human-limit-actions-per-minute -->

En pantalla se llama «Límite humano: acciones por minuto (vacío: ninguno)»: como máximo este número de acciones por minuto (hasta 2000), para que el programa no juegue más rápido de lo que podría una persona. Una acción es pulsar un botón del ratón o una tecla (que no sea Ctrl, Mayús ni Alt). Vacío: sin límite.

## Modificar un mapa <!-- #changing-a-map -->

Donde funcionan los trucos (el editor de mapas, un jugador con el modo de trucos activado, las ejecuciones de prueba), un programa también puede modificar el mapa mediante el control por agente: elevar, bajar, allanar y suavizar el terreno o trazar una rampa, pintar el suelo, añadir y quitar lagos, colocar, quitar y mover objetos, comprobar el mapa, mover la cámara, deshacer, rehacer y guardar. Cada cambio es un paso de deshacer del [editor de mapas](../ui/editor/index.md#undo-and-redo), así que Ctrl+Z también lo revierte. En una partida normal, nada de esto funciona.

## Límite humano: tiempo de reacción <!-- #human-limit-reaction-delay -->

En pantalla se llama «Límite humano: tiempo de reacción en ms (vacío: ninguno)»: todo lo que pide el programa empieza este número de milisegundos más tarde (hasta 5000), igual que una persona necesita tiempo para reaccionar. Vacío: sin retraso.

> wkbai: el control por agente es propio de wkbai y sirve para probar el juego y para jugadores de IA que juegan limpio.
