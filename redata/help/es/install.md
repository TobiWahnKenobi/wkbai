---
title: Instalar e iniciar wkbai
order: 2
translation-of: b524ee2ffbae
---

# Instalar e iniciar wkbai <!-- #installing-and-starting-wkbai -->

wkbai es un motor nuevo para *Warrior Kings: Battles*. No trae ningún juego propio: lee los mapas, los modelos, los sonidos y las reglas de tu copia del juego.

## Lo que necesitas <!-- #what-you-need -->

- **Tu propia copia de *Warrior Kings: Battles*.** wkbai necesita su archivo `data.bcp`. wkbai nunca cambia la carpeta del juego; solo lee de ella.
- **Windows de 64 bits.** Por ahora, wkbai solo funciona en Windows.
- **Una tarjeta gráfica y un controlador compatibles con Direct3D 12 o Vulkan.** wkbai dibuja con uno de los dos (consulta [Motor gráfico](options/system.md#renderer)).
- **Para el trazado de rayos (opcional):** una tarjeta gráfica que pueda trazar rayos desde sus shaders. Sin ella, los ajustes con trazado de rayos recurren al método normal ([trazado de rayos](options/graphics/index.md#ray-tracing)).

## Qué hay en el paquete <!-- #whats-in-the-package -->

wkbai viene con un instalador. Te pregunta dónde está tu juego y propone la copia de Steam si la encuentra. Instala wkbai solo para tu usuario de Windows, sin permisos de administrador, normalmente en `%LOCALAPPDATA%\Programs\wkbai`; rechaza la carpeta del propio juego. Después, el menú Inicio tiene **wkbai** y **Ayuda de wkbai** (estas páginas en tu navegador web).

La carpeta de wkbai contiene:

- `wkbai.exe`, el programa, y los archivos DLL que necesita;
- la carpeta `redata`: los menús, los scripts de la interfaz, las IA en Lua y esta ayuda;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, la carpeta `licenses` y `SOURCE.txt`: las licencias y dónde está el código fuente ([acerca de wkbai](about.md)).

Si en cambio tienes wkbai como archivo zip, descomprímelo en una carpeta propia en la que puedas escribir, por ejemplo en tus documentos, e inícialo desde allí. En ambos casos, mantén juntos todos estos archivos.

## El primer inicio <!-- #the-first-start -->

Inicia **wkbai** desde el menú Inicio, o `wkbai.exe` en su carpeta. En el primer inicio, wkbai:

1. **Busca el juego.** Si la carpeta indicada en sus ajustes no tiene ningún `data.bcp`, busca la instalación de *Warrior Kings: Battles* de Steam, en la carpeta del propio Steam y en todas sus carpetas de biblioteca. Cuando la encuentra, recuerda esa carpeta.
2. **Averigua qué juego es.** Una carpeta con el programa de *Battles* o su `WKB_Plus.bcp` se toma por *Warrior Kings: Battles*.
3. **Escribe su archivo de ajustes** `wkconfig.json` en la carpeta desde la que se ha iniciado ([ajustes sin menú](options/config-file.md)).
4. **Crea tu propia carpeta,** `%APPDATA%\wkbai`, para las partidas guardadas, las grabaciones, las campañas y los informes de fallos ([archivos y carpetas](files.md)).
5. **Reproduce el vídeo de introducción del juego,** si está en la carpeta del juego, y después muestra el [menú principal](ui/frontend/main.md). Esc, Espacio, Intro o un clic izquierdo saltan el vídeo.

### El idioma <!-- #the-language -->

Un wkbai que viene con más de un idioma toma el de Windows en una instalación nueva, si su traducción está completa. Si no, antes del menú principal aparece **Elige el idioma**: haz clic en uno. Los marcados con «Incompleto: hay partes en inglés» aún se están traduciendo. Puedes cambiarlo en cualquier momento en [Opciones > Sistema > Idioma](options/system.md#language).

### Gráficos y shaders <!-- #graphics-and-shaders -->

En el primer inicio, wkbai también elige una [calidad gráfica](options/graphics/quality.md#on-the-first-start) para tu tarjeta; la [prueba](options/graphics/quality.md#benchmark) de las Opciones encuentra la mejor midiéndola.

El primer inicio, y la primera vez que cargas un mapa, tardan más: wkbai prepara sus shaders para tu tarjeta gráfica. Los guarda, así que los siguientes inicios son mucho más rápidos. Tras actualizar el controlador los prepara otra vez.

Junto a la ventana del juego se abre una ventana de texto. Muestra lo que hace wkbai (su registro). Déjala abierta; si la cierras, se cierra wkbai.

Después, configura el juego a tu gusto en las [Opciones](options/index.md) o pasa directamente a [tu primera escaramuza](getting-started.md).

## Si wkbai no encuentra el juego <!-- #when-wkbai-cant-find-the-game -->

Si el juego no está en una carpeta de Steam, wkbai dice que no encuentra `data.bcp` y se cierra. Indícale entonces dónde está el juego:

1. Cierra wkbai.
2. Abre `wkconfig.json` (en la carpeta de wkbai) con un editor de texto, como el Bloc de notas.
3. Pon en `gamePath` la carpeta del juego, la que contiene `data.bcp`. Escribe dos veces cada barra invertida: `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Guarda el archivo y vuelve a iniciar wkbai.

También puedes copiar `data.bcp` (con el resto de la carpeta del juego) en la carpeta del propio wkbai: el `gamePath` predeterminado es la misma carpeta de wkbai.

## Actualizar wkbai <!-- #updating-wkbai -->

Cada versión de wkbai tiene dos instaladores:

- **La actualización** (`…-update-x64.exe`) es pequeña: no incluye los sonidos, que ya tienes. Encuentra por sí sola el wkbai instalado. Si no puede actualizarlo, dice por qué y no cambia nada.
- **El completo** (`…-setup-x64.exe`) sirve para todos. Deja la carpeta que propone.

Antes cierra wkbai. En los dos casos, tus ajustes y la carpeta del juego quedan como están.

wkbai puede [buscar versiones nuevas](options/system.md#look-for-new-versions-once-a-day) y avisarte en el menú principal.

Si tienes wkbai como archivo zip, la actualización no funciona: descomprime la versión nueva sobre la antigua o en una carpeta nueva. Tus partidas guardadas, grabaciones, campañas y ejércitos siguen en tu propia carpeta, y todas las versiones los encuentran. Si descomprimes en una carpeta nueva y quieres conservar tus ajustes, copia también `wkconfig.json`.

> wkbai: el juego original viene con un lanzador, «Game Starter.exe». wkbai no lo necesita: su menú principal tiene todas las opciones y el [gestor de mods](ui/frontend/mods.md).
