---
title: Solución de problemas
order: 910
translation-of: 1d550d0ce6fb
---

# Solución de problemas <!-- #troubleshooting -->

Qué hacer cuando wkbai no se inicia, se ve mal, va lento o falla.

## wkbai no se inicia <!-- #wkbai-doesnt-start -->

- **«No se ha encontrado el archivo “data.bcp”»:** wkbai no sabe dónde está el juego. Indícalo en `gamePath`, en `wkconfig.json` ([instalar wkbai](install.md#when-wkbai-cant-find-the-game)).
- **«No se puede leer el archivo de configuración wkconfig.json»:** el archivo de ajustes tiene un error; a menudo falta una coma, una comilla o una llave después de haberlo editado. El mensaje dice dónde. Corrígelo o borra `wkconfig.json`: wkbai se inicia entonces con sus ajustes predeterminados y escribe un archivo nuevo. Pierdes tus ajustes y tus teclas, y wkbai vuelve a buscar el juego.
- **Se cierra enseguida sin ningún mensaje:** mira el [registro](#the-log) en su ventana de texto y comprueba que `wkconfig.json` no tenga errores, como se explica arriba.
- **Se inicia con la tarjeta gráfica equivocada,** o no se inicia desde que cambiaste el [Motor gráfico](options/system.md#renderer): abre `wkconfig.json` y pon `"diligentBackend": "d3d12"` (o `"vulkan"`) para elegir el motor gráfico, y `adapterIndex` para elegir la tarjeta ([ajustes sin menú](options/config-file.md#adapterindex)).

## Problemas gráficos <!-- #graphics-problems -->

- **«Tarjeta gráfica perdida»:** la tarjeta gráfica se ha detenido (el controlador se ha reiniciado o la tarjeta se ha bloqueado) y wkbai no puede seguir dibujando, así que lo dice y se cierra en vez de fallar. El registro indica el motivo que ha dado Windows. Si vuelve a ocurrir, baja los ajustes gráficos o actualiza el controlador. (Direct3D 12.)
- **Problemas con uno de los motores gráficos** (zonas negras, parpadeos, un fallo al cargar un mapa): cambia entre Direct3D 12 y Vulkan en [Opciones > Sistema](options/system.md#renderer) y reinicia wkbai. Actualiza también el controlador de la tarjeta.
- **Texturas del suelo negras o equivocadas:** puede que wkbai tome el juego por el *Warrior Kings* original. Pon `"gameVersion": 2` en `wkconfig.json` ([gameVersion](options/config-file.md#gameversion)).
- **Imagen borrosa en una pantalla de alta resolución:** activa [Resolución completa de la pantalla (PPP altos)](options/system.md#full-display-resolution-high-dpi) y, si entonces la interfaz queda demasiado pequeña, ajusta [Tamaño de la interfaz](options/system.md#interface-size).
- **Imagen partida en franjas:** activa [V-sync](options/system.md#v-sync).
- **Algo se ve distinto que en el original:** con [enhancedGraphics](options/config-file.md#enhancedgraphics) en `false`, el juego se dibuja como en el original, sin los efectos de wkbai.

## El juego va lento <!-- #the-game-runs-slowly -->

- Activa [Mostrar los fps](options/system.md#show-fps) para ver los fotogramas por segundo.
- Baja primero los ajustes gráficos más costosos: [en un equipo más lento](options/graphics/index.md#on-a-slower-computer) los enumera por orden. El [escalado](options/graphics/anti-aliasing.md#upscaling-amd-fsr) es lo que más da a cambio de menos.
- **El primer inicio y la primera carga de un mapa son lentos:** wkbai prepara una vez sus shaders para tu tarjeta gráfica, y de nuevo tras actualizar el controlador o el propio wkbai; con el agua en Ultra puede tardar varios minutos. Los siguientes inicios son mucho más rápidos.
- **Un mapa tarda mucho en cargar:** [Ampliar el mapa](options/graphics/terrain-grass.md#extend-map) construye las tierras más allá del borde del mapa, hasta unos 12 segundos en Ultra. [Conservar las tierras lejanas en el disco](options/graphics/terrain-grass.md#keep-the-far-land-on-disk) acelera la siguiente carga del mismo mapa.
- **La propia partida va lenta** (las unidades se mueven despacio, la línea de velocidad muestra menos de la que elegiste): el equipo no da abasto con la simulación. Es raro incluso con ocho jugadores; ayuda tener menos generales IA.

## Cuando wkbai falla <!-- #when-wkbai-crashes -->

wkbai escribe un informe del fallo y te dice dónde está: un archivo `crash-<date>-<time>.dmp` en la carpeta `crashes` de tu propia carpeta, `%APPDATA%\wkbai\crashes` ([archivos y carpetas](files.md#your-own-folder)).

Para comunicar un fallo:

1. Anota lo que estabas haciendo: el mapa, la pantalla, la última orden.
2. Adjunta el archivo `.dmp` y el [registro](#the-log).
3. Envíalos al proyecto de wkbai; `SOURCE.txt`, junto a `wkbai.exe`, dice dónde está.

El informe contiene el estado del programa en el momento del fallo, para el depurador de un programador. No contiene archivos del juego.

## El registro <!-- #the-log -->

La ventana de texto que se abre con wkbai muestra su registro: lo que carga, qué carpeta del juego y qué mods usa, los mensajes de la búsqueda de partidas y los errores. Si cierras esa ventana, se cierra wkbai.

Para guardar el registro entero en un archivo, inicia wkbai desde un símbolo del sistema en su carpeta:

```
wkbai.exe > wkbai-log.txt
```

El registro va entonces a `wkbai-log.txt` en lugar de a la ventana, hasta el mismo momento de un fallo.

## Otros problemas <!-- #other-problems -->

- **Un mod da problemas:** desactívalo en la [pantalla Mods](ui/frontend/mods.md) o vuelve al **Orden original**.
- **Las teclas no hacen lo que deberían:** usa [Restablecer todo](options/controls/keyboard.md#reset-all-to-defaults) en la página Teclado.
- **No puedes hacer clic ni mover la cámara durante una escena de la campaña:** el nivel ha bloqueado la interfaz para su escena ([cuando la interfaz está bloqueada](ui/hud/index.md#when-the-interface-is-locked)). El botón de su ventana te la devuelve; Esc sigue abriendo el menú.
- **Los invitados no pueden unirse a tu partida:** una partida que creas usa el puerto de red 1234, UDP ([hostPort](options/config-file.md#hostport)). Tu cortafuegos debe dejar pasar a wkbai. Por Internet y sin un servicio de búsqueda de partidas, el puerto tiene que llegar hasta tu equipo, para lo que quizá debas redirigirlo en tu rúter. Consulta [Multijugador](ui/frontend/multiplayer/index.md) y las opciones [En línea](options/online.md).
- **Un invitado desaparece de la sala:** el anfitrión solo ve que la conexión del invitado ha terminado. El [registro](#the-log) del equipo del invitado dice por qué, en una línea que empieza por `Lobby: left it:` (el botón Atrás, el mapa del anfitrión sin descargar, invitado rechazado).
- **La ayuda muestra marcos en lugar de capturas de pantalla:** todavía no se han tomado en tu equipo ([usar la ayuda](using-help.md#the-help-window)).
