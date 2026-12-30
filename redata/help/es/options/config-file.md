---
title: Ajustes sin menú
order: 90
translation-of: 479fcce2e1a5
---

# Ajustes sin menú <!-- #settings-without-a-menu -->

Todos los ajustes se guardan en un solo archivo, `wkconfig.json`, en la carpeta de wkbai ([archivos y carpetas](../files.md#wkbais-folder)). wkbai lo lee al arrancar y lo escribe cuando pulsas Aceptar en las Opciones. Se escribe entero o no se escribe, así que un fallo del juego o un apagón en ese momento deja los ajustes como estaban. Unos pocos ajustes no tienen sitio en los menús: son para configuraciones poco habituales o los gestionan los propios menús. Puedes cambiarlos en el archivo con un editor de texto mientras wkbai está cerrado. Un ajuste que falta en el archivo tiene su valor predeterminado.

El archivo es JSON: los nombres entre comillas, luego dos puntos y el valor, separados por comas, por ejemplo `"introVideo": false,`.

## gamePath <!-- #gamepath -->

La carpeta donde tienes instalado *Warrior Kings: Battles*, de la que wkbai lee los archivos del juego. Valor predeterminado: `"."`, la carpeta en la que se ejecuta wkbai. Si en esa carpeta no hay ningún `data.bcp`, wkbai busca una instalación del juego en Steam y la pone en `gamePath` ([instalar wkbai](../install.md#the-first-start)). Escribe cada barra invertida dos veces: `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

De qué juego son los archivos: `2` para *Warrior Kings: Battles*, `0` para el *Warrior Kings* original. wkbai lo fija en el primer arranque: una carpeta del juego con el programa de *Battles* o su `WKB_Plus.bcp` es *Battles*. Si el suelo se dibuja con texturas negras o equivocadas, comprueba que sea `2`.

## userPath <!-- #userpath -->

Tu propia carpeta, donde van las partidas guardadas, las grabaciones, las campañas y los informes de fallos. Si falta (lo predeterminado), es `%APPDATA%\wkbai`. Consulta [archivos y carpetas](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (predeterminado): el motor gráfico mejorado de wkbai, necesario para todas las opciones gráficas que van más allá del original. `false`: el juego se dibuja como lo dibuja el original. Surte efecto tras reiniciar.

## adapterIndex <!-- #adapterindex -->

Qué tarjeta gráfica usar cuando el equipo tiene más de una, por su número (0, 1, ...). Valor predeterminado: `-1`, la que elija el sistema.

## windowWidth y windowHeight <!-- #windowwidth-and-windowheight -->

El tamaño de la ventana en píxeles cuando el [modo de pantalla](system.md#display-mode) es Ventana. Valor predeterminado: 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

Hasta dónde llega la [oclusión ambiental](graphics/shadows-light.md#ambient-occlusion), en unidades; valor predeterminado, 2,5. Su intensidad está en las Opciones ([Intensidad de la oclusión ambiental](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

Con qué brillo se dibuja, bajo la [niebla de guerra](help:mechanic/fog-of-war), el terreno explorado que ninguna de tus unidades ve en ese momento: de 0 (negro) a 1 (tan claro como el terreno a la vista). Valor predeterminado: 0,55.

## stainedGlass <!-- #stainedglass -->

`true` (predeterminado): la vidriera del panel inferior izquierdo se dibuja como vidrio de verdad, que refracta la luz. `false`: como la imagen plana del original.

## skyLight <!-- #skylight -->

`true` (predeterminado): con [Brillos en modelos](graphics/models.md#model-highlights), la luz que rodea los modelos y sus reflejos toman los colores del cielo.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (predeterminado): con el [modelo del cielo Físico](graphics/sky-weather.md#sky-model), el cielo es azul claro a mediodía y más azul al amanecer y al anochecer. `false`: el cielo de versiones anteriores, azul marino intenso a mediodía. La bruma, los reflejos y la luz del cielo son iguales en ambos casos.

## modelSpecular <!-- #modelspecular -->

Con Brillos en modelos: la intensidad de esos brillos. Valor predeterminado: 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (predeterminado): las laderas que dan la espalda al sol conservan siempre algo de luz, como en el original. Se usa sin [Luz del cielo](graphics/shadows-light.md#light-from-the-sky).

## chimneySmoke <!-- #chimneysmoke -->

`true` (predeterminado): sale humo de las chimeneas de los modelos HD que las tienen.

## drips <!-- #drips -->

`true` (predeterminado): caen gotas de los modelos HD que las tienen.

## forest <!-- #forest -->

`true` (predeterminado): la tarjeta gráfica guarda y dibuja los árboles que están quietos, mucho más rápido en mapas con grandes bosques ([Árboles al viento](graphics/terrain-grass.md#trees-in-the-wind)). `false`: todos los árboles se dibujan a la antigua, uno por uno.

## introVideo <!-- #introvideo -->

`true` (predeterminado): el vídeo de introducción del original se reproduce antes del menú principal, si está en la carpeta del juego. `false`: directo al menú.

## playerName <!-- #playername -->

Tu nombre en multijugador; se fija en la [pantalla Multijugador](../ui/frontend/multiplayer/index.md#name).

## joinAddress <!-- #joinaddress -->

La última dirección a la que te uniste; se fija en [Dirección del anfitrión](../ui/frontend/multiplayer/index.md#host-address), en la pantalla Multijugador. Valor predeterminado: `localhost`.

## hostPort <!-- #hostport -->

El puerto de red que usa una partida creada por ti, y también el que consulta la lista de partidas locales; valor predeterminado, 1234. Los invitados se unen entonces con `address:port`.

## hostBind <!-- #hostbind -->

Al crear partidas: la dirección de red en la que se aceptan invitados cuando el equipo tiene varias. Valor predeterminado: todas.

## modsPath <!-- #modspath -->

La carpeta en la que el [gestor de mods](../ui/frontend/mods.md) busca las carpetas de mods. Valor predeterminado: `mods`.

## modAllowList <!-- #modallowlist -->

Para un anfitrión con **Mods: solo los del anfitrión**: los mods que los invitados pueden tener además de los del anfitrión, como lista de nombres de carpeta o identificadores, por ejemplo `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true`: la API gráfica comprueba cada llamada e informa de los errores, mucho más despacio. Solo para buscar errores gráficos. Valor predeterminado: `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (predeterminado): las unidades que no tienen animación de nado reciben una que wkbai crea a partir de su forma de andar, y se dibujan en la superficie del agua mientras nadan ([nadar](../mechanics/water-and-currents.md#swimming)). `false`: no se crea ninguna; quien nada reproduce su animación de andar, ralentizada.

## editorSaveFormat <!-- #editorsaveformat -->

El formato en que guarda el [editor de mapas](../ui/editor/saving.md#save-map). Si falta (lo predeterminado): la carpeta de mapa propia de wkbai, `saved\Maps\<name>.wkbai`. `"original"`: en su lugar, los archivos del juego original, un nivel `.lvl` y un mapa `.bcm`, como guardaban las versiones anteriores de wkbai ([el formato original](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true`: el juego abre su ventana oculta. Sigue dibujando, y se hacen las capturas de pantalla de las pruebas de rendimiento, pero en la pantalla no se ve nada; es para herramientas que crean imágenes de mapas. Valor predeterminado: `false`.

## windowTitle <!-- #windowtitle -->

Un nombre que se añade al título de la ventana, que queda como `wkbai - <name>`, para distinguir varios juegos abiertos a la vez. Si falta: el nombre de la variable de entorno `WKBAI_TITLE`, si está definida; si no, el título es solo `wkbai`.

## Los que gestionan los menús <!-- #kept-by-the-menus -->

Estos también están en el archivo, escritos por sus menús: `graphicsPreset` y `graphicsPresetVersion` (la [calidad gráfica](graphics/quality.md) con la que se guardaron los ajustes, para futuras actualizaciones; cambiarlos aquí no hace nada por ahora), `graphicsPresetNote` (cuando una actualización ha cambiado Ultra: un aviso que la página Calidad aún tiene que mostrar una vez), `keyBindings` (la página [Teclado](controls/keyboard.md)), `matchmaking` (la página [En línea](online.md); sobre el servidor en sí: [Montar un servidor Nakama](../multiplayer/nakama-server.md)), `disabledMods` y `modLoadOrder` (la [pantalla Mods](../ui/frontend/mods.md)) y `agentControl` (la página [Control por agente](agent-control.md)). Todas las demás entradas de las Opciones se guardan con su propio nombre; sus identificadores de ayuda (`option/<name>`) incluyen ese nombre.
