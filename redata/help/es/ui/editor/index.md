---
title: El editor de mapas
order: 30
translation-of: fb45b8d2c5ac
---

# El editor de mapas <!-- #the-map-editor -->

El editor de mapas de wkbai cambia un mapa mientras está abierto en el juego: sus colinas y valles, su suelo, su agua, sus objetos y sus jugadores. El resultado se guarda como un mapa nuevo y tuyo, que después puedes jugar en Escaramuza.

![La ventana del editor de mapas junto al mapa, en el modo Terreno](shot:editor-terrain)

- **¿Es tu primera vez?** [Crear un mapa de escaramuza](make-a-map.md) te guía de principio a fin.
- **Cada modo:** [Terreno](terrain.md), [Texturas](textures.md), [Agua](water.md), [Objetos](objects.md), [Jugadores](players.md), [Zonas](zones.md), [Scripts](scripts.md) y [Regiones](regions.md).
- **Para conservarlo:** [guardar, probar y compartir](saving.md) y, para creadores de mapas, [el formato de mapas de wkbai](map-format.md).

## Abrirlo y cerrarlo <!-- #opening-and-closing-it -->

1. En el menú principal, haz clic en **Editores** y luego en **Editor de mapas**.
2. Elige un mapa de la [lista de mapas](../frontend/map-editor.md) y haz clic en **Editar** (o haz doble clic en el mapa).

El mapa se abre en pausa, con la ventana del editor a la izquierda. Tus cambios se aplican a la partida abierta; no se escribe nada en el disco hasta que [guardas](saving.md#save-map).

- **F8** ([`mapEditor`](help:key/mapEditor)) oculta la ventana del editor y la vuelve a mostrar. La cruz de la barra de título también la oculta.
- F8 solo funciona en un mapa abierto de esta manera, en un jugador. En una partida normal, una escaramuza, el multijugador o una grabación no hace nada.
- Para salir, usa el menú de la partida (Esc), como en cualquier otra. Lo que no hayas guardado se pierde.

Mientras el editor está activado:

- **Sin niebla de guerra:** ves todo el mapa.
- **Sin Ampliar el mapa:** no se dibujan las tierras que hay más allá del borde, así que ves dónde termina de verdad el mapa.
- **Funcionan las herramientas de desarrollo:** la [ventana del servidor (Ctrl+F1), el depurador (F2) y el panel del entorno (F9)](../../controls/developer-tools.md), igual que con el modo trucos activado.

## La ventana del editor de mapas <!-- #the-map-editor-window -->

La ventana se llama **Editor de mapas (F8)**. Puedes moverla y cambiar su tamaño. De arriba abajo contiene:

1. **Los modos:** una fila de botones para elegir en qué trabajas (más abajo).
2. **El panel del modo:** sus herramientas y ajustes. Cada modo tiene su propia página.
3. **La parte común:** [el sol y la latitud](latitude.md), [el clima](climate.md), [las mareas](tides.md), el nombre del mapa, deshacer y rehacer, guardar y los botones que afectan a todo el mapa. Consulta [Nombre del mapa](#map-name), [Deshacer y rehacer](#undo-and-redo) y [guardar](saving.md).
4. **Mensajes:** lo que ha hecho la última acción y los resultados de **Comprobar** (más abajo).

## Los modos <!-- #the-modes -->

| Modo | En qué trabajas | Página |
|---|---|---|
| **Terreno** | Las alturas: subir, bajar, suavizar y allanar el suelo | [Terreno](terrain.md) |
| **Texturas** | Las imágenes del suelo, casilla a casilla (hierba, roca, arena, nieve…) | [Texturas](textures.md) |
| **Agua** | Los lagos y mares, y el aspecto y la corriente del agua | [Agua](water.md) |
| **Objetos** | Edificios, unidades, árboles, afloramientos, decorados y marcadores: colocar, mover, girar, eliminar, editar | [Objetos](objects.md) |
| **Jugadores** | Los recursos iniciales y la diplomacia de cada jugador | [Jugadores](players.md) |
| **Zonas** | Grupos de casillas que los scripts de una misión pueden consultar | [Zonas](zones.md) |
| **Scripts** | El archivo de datos del juego del nivel y sus alias | [Scripts](scripts.md) |
| **Regiones** | Los lugares con nombre que usa la cronología (F7) | [Regiones](regions.md) |

## Ratón y teclas <!-- #mouse-and-keys -->

La cámara se mueve como en el juego: consulta [la cámara](../../controls/camera.md).

| Qué | Cómo | Dónde |
|---|---|---|
| Usar un pincel (alturas, texturas, superficie del agua, zonas, regiones) | Mantén pulsado el botón izquierdo del ratón sobre el suelo y muévelo | Terreno, Texturas, Agua (Superficie), Zonas, Regiones |
| Colocar un lago, un objeto, un punto de un curso de agua o el extremo de una cascada | Clic izquierdo en el suelo | Agua, Objetos |
| Quitar el último punto del curso de agua; quitar la cascada más cercana | Clic derecho | Agua |
| Seleccionar | Haz clic o arrastra un recuadro, como en el juego | Objetos (Seleccionar, mover, girar), Scripts |
| Mover la selección | **G** y luego clic izquierdo para dejarla o clic derecho para devolverla a su sitio | Objetos |
| Girar la selección 15° | **R**; **Mayús+R** la gira en sentido contrario | Objetos |
| Eliminar la selección | **Supr** | Cualquier modo |
| Deshacer | **Ctrl+Z** | Cualquier modo |
| Rehacer | **Ctrl+Y** o **Ctrl+Mayús+Z** | Cualquier modo |
| Mostrar u ocultar el editor | **F8** | Cualquier modo |

Mientras el ratón está sobre la ventana del editor, los clics y los pinceles no llegan al mapa. Las teclas no actúan mientras escribes en un campo de texto. Puedes cambiar estas teclas: consulta [la lista de teclas](../../controls/keys.md#map-editor-f8) y [cómo cambiar las teclas](../../controls/keys.md#changing-the-keys).

## Nombre del mapa <!-- #map-name -->

**Nombre del mapa** es el nombre con el que se guarda tu mapa (al principio, «My map»). También es el que lleva en la lista del [editor de mapas](../frontend/map-editor.md) y en Escaramuza.

- El nombre no puede contener `\ / : * ? " < > |`.
- Un nombre con la forma **«4 Player Green Vale»** da a tu mapa cuatro posiciones iniciales en la sala. Consulta [Un nombre para Escaramuza](saving.md#name-it-for-skirmish).

## Deshacer y rehacer <!-- #undo-and-redo -->

**Deshacer (Ctrl+Z)** anula tu último cambio y **Rehacer (Ctrl+Y)** lo vuelve a aplicar. Al lado, «3 / 1 pasos» cuenta los pasos que puedes deshacer y rehacer.

- **Lo que se conserva:** los últimos 30 pasos en cada sentido. Si haces un cambio nuevo después de deshacer, se borran los pasos por rehacer.
- **Qué es un paso:** una pincelada (desde que pulsas el botón hasta que lo sueltas), un lago añadido o quitado, objetos colocados, eliminados, movidos o girados, un cambio en el nombre, el propietario o las propiedades de un objeto, un cambio en un alias, un cambio en el diseño del agua, un cambio en las regiones.
- **Lo que no se deshace:** los recursos y la diplomacia del modo Jugadores, y los cambios en las zonas. [Nuevo mapa vacío](saving.md#new-blank-map) y [Nuevo mapa de otro tamaño](saving.md#new-map-of-another-size) borran todos los pasos.
- **Un objeto eliminado que recuperas al deshacer** vuelve con su tipo, propietario, posición y orientación, pero sin sus propiedades ni sus órdenes.

## Mensajes <!-- #messages -->

Debajo de los botones, el editor dice qué ha hecho la última acción («Lago añadido», «Colocado: Manor», «Guardado: My map.lvl (en Escaramuza)») o qué ha fallado («Nombre no válido», «Selecciona primero algún objeto»). Encima aparecen en naranja los resultados de **Comprobar**. Consulta [Comprobar](saving.md#check).

## Límites <!-- #limits -->

- **Solo en un jugador,** en un mapa abierto desde la lista del editor de mapas.
- **Jugadores:** no puedes añadir ni quitar jugadores. Un mapa conserva los del mapa del que partiste. Elige uno con el número de jugadores que quieras.
- **Cámaras iniciales:** no puedes mover la cámara inicial de un jugador (el lugar donde empieza su vista). Consulta [las posiciones iniciales](make-a-map.md#7-set-up-the-start-positions).
- **Tamaño:** de 16 a 1024 casillas por lado, de 5 m cada una ([Nuevo mapa de otro tamaño](saving.md#new-map-of-another-size)).
- **Lagos:** hasta 1024; el juego original ve los 63 primeros.
- **Alturas:** 256 escalones enteros; las alturas más finas solo existen en wkbai ([Alturas finas](terrain.md#fine-heights)).
- **Lo que no está en el editor:** las órdenes de las unidades y los activadores de una misión. Los activadores se escriben en el archivo de datos del juego del nivel ([Scripts](scripts.md)).

> wkbai: el juego original no incluye un editor de mapas. Los mapas del editor de wkbai se escriben en los formatos de archivo del original, y [Exportar para el original](saving.md#export-for-the-original) los empaqueta para que el original pueda cargarlos.
