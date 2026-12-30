---
title: Menús
order: 20
translation-of: 1fc7ffee463d
---

# Menús <!-- #menus -->

Los menús son todo lo que ves antes de empezar una partida y cuando pulsas Esc durante ella. Usan las ilustraciones, los tipos de letra y los sonidos del juego original, dispuestos para las pantallas anchas de hoy.

![El menú principal sobre el atardecer en movimiento](shot:frontend-main)

## Las pantallas <!-- #the-screens -->

| Pantalla | Para qué sirve | Página |
|---|---|---|
| Menú principal | El comienzo de todo | [Menú principal](main.md) |
| Cargar partida | Partidas guardadas y grabaciones | [Cargar partida](load.md) |
| Campaña | Tus campañas Kingmaker | [Campaña](campaign.md) |
| Mapa de campaña | Las provincias de una campaña | [Mapa de campaña](campaign-map.md) |
| Escaramuza | Una partida contra generales IA en cualquier mapa | [Sala de escaramuza](skirmish/index.md) |
| Multijugador | Crear partidas, unirte a ellas o buscarlas en red | [Multijugador](multiplayer/index.md) |
| Tutorial | El tutorial interactivo y cuatro lecciones | [Tutoriales](tutorial.md) |
| Opciones | Gráficos, controles, sonido y más | [Opciones](../../options/index.md) |
| Mods | Activar y desactivar mods y fijar su orden | [Mods](mods.md) |
| Editor de mapas | Abrir un mapa para cambiarlo | [Editor de mapas](map-editor.md) |
| Editor de generales IA | Crear tus propios generales IA | [Editor de generales IA](general-editor.md) |
| Créditos | Quiénes están detrás del juego y de wkbai | [Créditos](credits.md) |
| Menú de la partida | Pausar, guardar, cargar, reiniciar, salir | [Menú de la partida](ingame-menu.md) |
| Guardar como | Dar nombre a una partida guardada mientras juegas | [Guardar como](save.md) |

## Cómo funcionan los menús <!-- #how-the-menus-work -->

- **Botones:** un clic en un botón iluminado lo acciona. Un botón gris aún no se puede usar; su página dice a qué espera (a que elijas un mapa, a que escribas un nombre, etcétera).
- **Listas:** un clic selecciona una fila; un doble clic equivale al botón principal de la pantalla (Cargar, Editar, Unirse). La rueda del ratón desplaza la lista. Si hay más filas de las que caben, aparece una barra de desplazamiento en el borde derecho: arrástrala o haz clic en el carril por encima o por debajo de ella.
- **Campos de texto:** haz clic en uno para escribir en él; la barra que parpadea indica qué campo recibe lo que escribes. Retroceso borra; Intro confirma donde la pantalla tiene un botón de confirmar. Los campos de nombre ignoran los caracteres que un nombre de archivo no admite (`\ / : * ? " < > |`).
- **Pestañas:** la fila de pestañas de la parte superior cambia entre las páginas de la pantalla. Una pestaña gris aún no está disponible.
- **Esc** vuelve a la pantalla anterior (en el menú principal no hace nada). En Opciones, Esc equivale a Cancelar.
- **Tamaño:** los menús están dibujados para una ventana de 1920 x 1080 y se ajustan a la altura de la ventana, así que se ven igual con cualquier resolución. Las ventanas anchas muestran más fondo a los lados.

## Preguntas y mensajes <!-- #questions-and-messages -->

- **Preguntas:** antes de algo que no se puede deshacer (salir, eliminar, sobrescribir, reiniciar), un recuadro con marco dorado te pide un **Sí** o un **No**. Esc equivale a No. Cerrar la ventana hace la misma pregunta: en el menú principal, con la de Salir; en una partida, abriendo el [menú de la partida](ingame-menu.md#exit-to-windows).
- **Mensajes:** un aviso breve como «Partida guardada» aparece unos segundos cerca del borde inferior de la pantalla y desaparece solo.

## El fondo y la música <!-- #the-background-and-music -->

- El cielo del atardecer y el mapa que hay detrás del ejército se desplazan despacio; el mapa de campaña tiene en su lugar el mar.
- Siempre que no suena música en los menús, empieza una de las cuatro melodías de presentación del original, elegida al azar. El interruptor y el volumen de la música de [Sonido](../../options/sound.md) también valen aquí.
- Antes del primer menú se reproduce el vídeo de introducción del original, si está en la carpeta del juego. Esc, Espacio, Intro o un clic lo saltan.

> wkbai: el juego original no tiene pantallas de Mods, Editor de mapas ni Grabaciones, ni la pestaña Estaciones y tiempo; son propias de wkbai. La pantalla Opciones también es propia de wkbai, con muchos más ajustes que la del original.

## Para creadores de mods <!-- #for-modders -->

Un mod puede añadir sus propias pantallas y entradas del menú principal: los scripts de la carpeta `Lua\FrontEnd` de un mod se ejecutan después de los menús del juego y acceden a ellos mediante la tabla `UI` (`UI.Screens`, `UI.push`, `MainMenuItems`).
