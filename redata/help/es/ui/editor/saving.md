---
title: Guardar, probar y compartir
order: 90
translation-of: 04e6e4562abe
---

# Guardar, probar y compartir <!-- #saving-testing-and-sharing -->

Con los botones de la parte inferior de la [ventana del editor de mapas](index.md#the-map-editor-window) guardas tu trabajo, lo pruebas y empiezas mapas nuevos. Funcionan igual en todos los modos.

## Guardar el mapa <!-- #save-map -->

Guarda el mapa con el **Nombre del mapa** como un mapa tuyo, en el [formato de mapas](map-format.md) propio de wkbai: una sola carpeta, `My map.wkbai`, que contiene el mapa y su nivel. Lo confirma el mensaje «Guardado: Maps\My map.wkbai (en Escaramuza)».

- El mapa que abriste se queda como estaba. Si vuelves a guardar con el mismo nombre, se actualiza lo que guardaste antes.
- La carpeta mantiene lo que has cambiado a mano separado de aquello con lo que empezó el mapa: tus trazos de altura, las casillas que has pintado, los objetos que has colocado, movido o eliminado, y el agua. Las herramientas para creadores que reconstruyen el mapa a partir de sus reglas conservan tus cambios a mano.
- El nombre no puede contener `\ / : * ? " < > |`; si los contiene, el editor dice «Nombre no válido».
- Si no se puede escribir el mapa (el disco está lleno, un archivo no se puede sustituir), el editor dice «Error al guardar» y el motivo, y el mapa que guardaste antes se queda como estaba. Las partes que no se han podido escribir junto a él (las regiones que has editado a mano, la latitud, el clima, las mareas) aparecen en naranja debajo de los botones.
- A partir de entonces, el mapa guardado aparece en la lista del [editor de mapas](../frontend/map-editor.md) y en Escaramuza.
- Para seguir trabajando en él más tarde: menú principal, **Editores**, **Editor de mapas**, tu mapa, **Editar**.
- El juego original no puede leer este formato. Si quieres guardar los archivos del original, consulta [guardar en el formato original](#saving-in-the-original-format); para jugar tu mapa en el original, consulta [Exportar para el original](#export-for-the-original).

## Guardar y jugar <!-- #save-and-play -->

Guarda tu mapa y lo inicia como partida de un jugador, para que puedas probarlo enseguida. En esa partida el editor está desactivado. Para volver a editarlo, regresa al menú principal y ábrelo desde la lista del editor de mapas.

Para jugarlo contra generales IA con tus propios ajustes, inícialo desde [Escaramuza](../frontend/skirmish/index.md).

## Comprobar <!-- #check -->

Busca los errores que estropean una partida y los muestra en naranja debajo de los botones:

- **«sin cámara inicial»:** un jugador cuya vista empezaría en la esquina del mapa;
- **«sin unidades ni edificios»:** un jugador que empieza sin nada;
- **«no se puede llegar por tierra»:** un jugador a cuya posición inicial no puede llegar andando un campesino desde la del primer jugador. Lo impiden el agua, las montañas u otro suelo que las unidades terrestres no pueden cruzar. En un mapa de islas es lo que se busca; en los demás, abre un camino.

El jugador neutral y el de los bárbaros no se tienen en cuenta. «Ningún problema» significa que todo está bien.

## Nuevo mapa vacío <!-- #new-blank-map -->

Primero pregunta y luego convierte el mapa abierto en uno vacío del mismo tamaño:

- suelo llano, todo de una misma textura: la elegida en el modo [Texturas](textures.md) o, si no hay ninguna, hierba normal;
- sin lagos;
- sin más objetos que los jugadores. Se conservan sus cámaras iniciales y sus recursos.

El mapa mantiene su tamaño, su cielo y sus texturas. **Vaciar el mapa** lo hace; **Cancelar**, no. Deshacer no puede recuperar el mapa anterior, pero el archivo que abriste no ha cambiado: guarda el mapa vacío con un nombre nuevo.

## Nuevo mapa de otro tamaño <!-- #new-map-of-another-size -->

Crea un mapa nuevo y vacío de cualquier tamaño y lo abre en el editor.

1. Escribe primero el nombre en **Nombre del mapa**: el mapa nuevo se guarda con él.
2. Haz clic en **Nuevo mapa de otro tamaño…**
3. Indica **Ancho (casillas de 5 m)** y **Alto (casillas de 5 m)**: de 16 a 1024 casillas cada uno (al principio, el tamaño del mapa abierto). 128 casillas son 640 m.
4. Haz clic en **Crear**.

El mapa nuevo es como un [mapa vacío](#new-blank-map): llano, de una sola textura, sin lagos y solo con los jugadores. Si sus cámaras iniciales quedaban fuera de la nueva superficie, se mueven al interior. El juego vuelve al menú un momento y abre el mapa nuevo con el editor. El mapa que tenías abierto se queda como estaba guardado.

El mapa nuevo se escribe primero en el formato del original (`<name>.lvl`). Después, **Guardar el mapa** lo guarda como carpeta de mapa con el mismo nombre, y desde entonces las listas solo muestran la carpeta.

## Un nombre para Escaramuza <!-- #name-it-for-skirmish -->

La sala de escaramuza sabe cuántas posiciones iniciales tiene un mapa por su nombre. Un nombre que empieza por el número de jugadores y la palabra inglesa «Player», como **«2 Player Green Vale»**, recibe esas posiciones; cualquier otro, como «Green Vale», recibe dos.

El lugar del mapa en la lista depende de cómo se guardó:

- **Con el nombre «2 Player Green Vale»** (una carpeta de mapa o un mapa en el [formato original](#saving-in-the-original-format)): aparece entre los mapas de escaramuza como «Green Vale (2)», y el [filtro de jugadores](../frontend/skirmish/settings.md#players-filter) lo encuentra.
- **Con cualquier otro nombre:** al final de la lista, con su propio nombre y solo si el filtro está en Todos.

Usa el número de jugadores que tenga de verdad tu mapa: los que aparecen en el modo [Jugadores](players.md) como **Human Player** (jugador humano). Es el mismo que tenía el mapa del que partiste.

## Dónde van los archivos <!-- #where-the-files-go -->

Todo va a tu carpeta de usuario, `%APPDATA%\wkbai\saved`, nunca a la carpeta del juego:

| Archivo | Qué es |
|---|---|
| `Maps\<name>.wkbai\` | La carpeta del mapa: el mapa, su nivel y su agua ([formato de mapas](map-format.md#whats-in-a-map-folder)) |
| `Regions\<name>.json` | Las regiones de la cronología (solo si las has editado) |

## Compartir un mapa <!-- #sharing-a-map -->

Para dar tu mapa a un amigo que juega con wkbai, envíale la carpeta `<name>.wkbai` completa (y el archivo de regiones, si lo hay). Va en `saved\Maps`, dentro de su carpeta de usuario, o en la carpeta `Maps` de un mod. Puedes dejar fuera la carpeta `build` que hay dentro: wkbai la vuelve a crear la primera vez que se carga el mapa.

En multijugador, una carpeta de mapa cuenta como lógica del juego, igual que un nivel: todos los jugadores necesitan la misma copia ([mods en multijugador](../../mechanics/mods.md#mods-in-multiplayer)).

## Guardar en el formato original <!-- #saving-in-the-original-format -->

Con `"editorSaveFormat": "original"` en `wkconfig.json` ([ajustes que no están en los menús](../../options/config-file.md#editorsaveformat)), **Guardar el mapa** y **Guardar y jugar** guardan los archivos del juego original en lugar de una carpeta de mapa, como hacían las versiones anteriores de wkbai:

| Archivo | Qué es |
|---|---|
| `Save_Games\<name>.lvl` | El nivel: jugadores, objetos, zonas, alias |
| `Maps\<name>\<name>.bcm` | El mapa: alturas, casillas, lagos, cielo y el minimapa |
| `Maps\<name>\<name>.wkbmap` | Los añadidos de wkbai: las alturas finas y los lagos que pasan de los 63 primeros (solo si hace falta) |
| `Maps\<name>\<name>.water` | El diseño del agua (solo si lo hay) |
| `Maps\Map_Textures\<name>.lttt` | La tabla de conversión de texturas del mapa, copiada del mapa del que partiste (si la tiene) |

Lo confirma el mensaje «Guardado: My map.lvl (en Escaramuza)». Para compartir un mapa así, envía estos archivos; van en las mismas carpetas dentro de la carpeta de usuario del otro jugador.

## Exportar para el original <!-- #export-for-the-original -->

El *Warrior Kings: Battles* original puede jugar mapas creados en el editor de wkbai, pero solo lee los que están en archivos empaquetados de su propia carpeta, y su pantalla de escaramuza solo muestra sus propios mapas. **Exportar para el original…** empaqueta tu mapa para él:

1. Haz clic en **Exportar para el original…**
2. En **Sustituir también en Escaramuza**, elige:
   - **Ninguno (solo Cargar partida):** inicias el mapa desde la pantalla Cargar partida del original;
   - **uno de los mapas de escaramuza del original:** tu mapa ocupa entonces el lugar de ese mapa en la lista de escaramuzas del original, con el nombre de aquel. Elige uno con el mismo número de jugadores que el tuyo.
3. Haz clic en **Exportar**. Primero guarda tu mapa en el formato original y luego escribe dos archivos en `saved\Export`, en tu carpeta de usuario: `<name>.bcp` (el mapa) y `<name>.sav` (el nivel).
4. Copia `<name>.bcp` en la carpeta del juego original, junto a su `data.bcp`, y `<name>.sav` en su carpeta `saved\Save_Games`.

Para recuperar un mapa de escaramuza sustituido, quita el archivo `.bcp` de la carpeta del original.

**Lo que ve el original:** las alturas en escalones enteros (tus colinas, un poco redondeadas hacia abajo), los 63 primeros lagos, y tu suelo, objetos, jugadores, zonas y alias. No tiene diseños del agua, cascadas, regiones marinas ni regiones de la cronología.
