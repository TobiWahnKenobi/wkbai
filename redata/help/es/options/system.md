---
title: Sistema
order: 50
translation-of: d8e0cf03733d
---

# Sistema <!-- #system -->

El idioma, la ventana, la API gráfica y el tamaño de la interfaz.

![La página Sistema](shot:options-system)

## Motor gráfico <!-- #renderer -->

La API gráfica con la que dibuja wkbai: **Direct3D 12** (predeterminado) o **Vulkan**. Las dos se ven igual; prueba la otra si una da problemas con el controlador de tu tarjeta gráfica. Surte efecto tras reiniciar.

## Idioma <!-- #language -->

El idioma de los menús, paneles y mensajes de wkbai, cada uno escrito con su propio nombre. Un clic pasa al siguiente, y se ve al momento. Aquí solo están los idiomas que trae tu wkbai.

- **Los textos del juego original** (nombres, descripciones emergentes, mensajes) también se traducen si tu copia del juego está en inglés. Los textos de una copia en otro idioma, y los de los mods, se quedan como están.
- **La [cronología](../ui/hud/chronicle.md#timeline)**, su exportación, los avisos, el registro de sucesos de las grabaciones, los nombres de los generales IA y los [nombres, edades y enemigos abatidos](../mechanics/unit-history.md) de las unidades también siguen el idioma.
- **«Incompleto: hay partes en inglés»:** algunos textos aún no tienen traducción y aparecen en inglés.
- **«Traducción automática»:** nadie ha revisado todavía algunas de las traducciones. El archivo `redata\lang\TRANSLATING.md` de la carpeta de wkbai explica cómo ayudar.
- **En multijugador**, cada jugador tiene su propio idioma. Lo que los jugadores escriben en el chat se queda como lo escribieron.

En una instalación nueva, wkbai [elige el idioma o te lo pregunta](../install.md#the-language). Después solo cambia cuando lo cambias tú, no con una actualización. Los ajustes de un wkbai anterior, de antes de que tuviera idiomas, siguen en inglés hasta que elijas otro.

Esta ayuda tiene su propia opción, [Idioma de la ayuda](../using-help.md#the-help-window).

## Modo de pantalla <!-- #display-mode -->

- **Ventana** (predeterminado): una ventana que puedes mover y cambiar de tamaño.
- **Pantalla completa sin bordes:** una ventana sin marco, del tamaño del escritorio; cambiar a otros programas es rápido.
- **Pantalla completa:** la pantalla pasa al juego, con la resolución del escritorio.

Surte efecto de inmediato.

## V-sync <!-- #v-sync -->

Activado (predeterminado): cada fotograma espera a la pantalla, así que la imagen nunca se corta y el juego va, como máximo, a la frecuencia de actualización de la pantalla. Desactivado: los fotogramas salen en cuanto están listos; es útil para medir la velocidad, pero la imagen puede cortarse.

## Límite de fps <!-- #frame-rate-limit -->

**Desactivado** (predeterminado): el juego dibuja tantos fotogramas por segundo como permitan V-sync y tu equipo. De **30** a **240**: como máximo ese número. Un límite más bajo mantiene la tarjeta gráfica más fresca y silenciosa y ahorra energía, por ejemplo en un portátil. Si V-sync también está activado, cuenta el menor de los dos valores. Surte efecto de inmediato.

`"fpsLimit"` en wkconfig.json admite cualquier valor de 10 a 1000, y 0 para desactivarlo. La prueba de rendimiento de las opciones se ejecuta sin el límite.

## Mostrar los fps <!-- #show-fps -->

Desactivado de forma predeterminada. Activado: los fotogramas por segundo y los tiempos de fotograma aparecen en la esquina superior izquierda.

## Resolución completa de la pantalla (PPP altos) <!-- #full-display-resolution-high-dpi -->

Desactivado de forma predeterminada. En una pantalla que Windows amplía (125 %, 150 %, etc.):

- **Desactivado:** Windows estira la ventana de wkbai, así que el juego dibuja a la resolución más baja y se ve menos nítido.
- **Activado:** el juego dibuja a la resolución real de la pantalla y lo que se amplía es la interfaz (consulta Tamaño de la interfaz).

Surte efecto tras reiniciar.

## Tamaño de la interfaz <!-- #interface-size -->

Lo grande que se dibuja la interfaz de la partida (paneles, botones, texto): **Automático** (predeterminado), o de **100 %** a **200 %**. Automático es la escala de la propia pantalla si Resolución completa de la pantalla está activado; si no, 100 %. Los menús se adaptan siempre a la altura de la ventana. Surte efecto tras reiniciar.

## Buscar versiones nuevas una vez al día <!-- #look-for-new-versions-once-a-day -->

Desactivado hasta que digas que sí: wkbai lo pregunta una vez, antes del menú principal. Activado: una vez al día, cuando aparece el menú principal, wkbai lee un pequeño archivo de GitHub que indica la versión más reciente. Si la tuya es anterior, [te lo dice el menú principal](../ui/frontend/main.md#new-versions).

- **No se descarga ni se instala nada.** La versión nueva la consigues tú, en su página.
- **Lo que ve GitHub:** la dirección IP de tu equipo y el nombre «wkbai», nada más sobre ti.
- **Sin conexión** no pasa nada, y wkbai vuelve a intentarlo la próxima vez que se inicia.
- **En gris:** tu wkbai vino sin esta función, por ejemplo de Nexus Mods, cuyas reglas no la permiten sin consultarlo antes. Entonces nunca pregunta ni busca.

> wkbai: todos estos ajustes son propios de wkbai.
