---
title: Opciones
order: 30
translation-of: 67ac7608e9a7
---

# Opciones <!-- #options -->

Los ajustes de wkbai: gráficos, controles y teclas, interfaz, sonido, pantalla, juego en línea y control por agente. Cada ajuste tiene su propia entrada en estas páginas: qué hace, entre qué valores se mueve, cuál es el predeterminado y, en los gráficos, cuánto cuesta.

![La pantalla Opciones, Gráficos > Visión y niebla](shot:options-view)

> wkbai: las demás ventanas de wkbai (Estadísticas, Cronología, los paneles del editor de mapas, el panel del entorno y las ventanas de desarrollo) usan los colores de Warrior Kings: ventanas marrón oscuro, barras de título, pestañas y botones de bronce, marcas de verificación y controles deslizantes dorados y texto color pergamino.

## Abrir las opciones <!-- #opening-the-options -->

- **Desde el menú principal:** Opciones.
- **En una partida:** Esc y luego Opciones, o **F10** en cualquier momento (la tecla [`openOptions`](help:key/openOptions) se puede cambiar). La partida sigue abierta detrás y la mayoría de los cambios se ven al momento.

## Las pestañas <!-- #the-tabs -->

La fila superior de pestañas contiene los grupos; Gráficos, Controles y Sonido tienen una segunda fila con sus páginas.

| Pestaña | Páginas |
|---|---|
| **Gráficos** | [Calidad](graphics/quality.md), [Visión y niebla](graphics/view-fog.md), [Cielo y tiempo](graphics/sky-weather.md), [Sombras y luz](graphics/shadows-light.md), [Agua](graphics/water.md), [Terreno y hierba](graphics/terrain-grass.md), [Modelos](graphics/models.md), [Imagen](graphics/picture.md), [Suavizado de bordes](graphics/anti-aliasing.md), [Efectos](graphics/effects.md) |
| **Controles** | [Teclado](controls/keyboard.md), [Ratón](controls/mouse.md), [Cámara](controls/camera.md) |
| **Interfaz** | [Interfaz](interface.md) |
| **Sonido** | [General](sound.md), [Ambiente](ambience.md) |
| **Sistema** | [Sistema](system.md) |
| **En línea** | [En línea](online.md) |
| **Control por agente** | [Control por agente](agent-control.md) |

Cada grupo recuerda la página que tenías abierta en él. Algunos ajustes no tienen sitio en los menús; están en [ajustes sin menú](config-file.md).

## Los tipos de ajuste <!-- #the-kinds-of-setting -->

- **Activado / Desactivado:** un botón que activa o desactiva el ajuste.
- **Selección:** un botón que muestra la opción actual; cada clic pasa a la siguiente, y tras la última vuelve la primera.
- **Control deslizante:** arrastra el tirador; el valor se muestra a continuación.
- **Texto:** un campo para escribir; mientras está vacío muestra una indicación en gris y se aplica el valor predeterminado.
- **En gris:** un ajuste que no tiene efecto con los demás tal como están (su entrada dice qué necesita).
- **(tras reiniciar):** el ajuste se guarda con Aceptar, pero surte efecto la próxima vez que se inicia wkbai.
- **Más de lo que cabe:** una barra de desplazamiento en el borde derecho de la página: arrástrala, haz clic en ella para saltar a ese punto o usa la rueda del ratón.

## Aceptar y Cancelar <!-- #ok-and-cancel -->

- **Aceptar** guarda todos los cambios en el archivo de ajustes `wkconfig.json` y aplica los que lo necesitan, como los volúmenes de sonido, Ampliar el mapa y los ajustes en línea.
- **Cancelar** (o Esc) deja todos los ajustes como estaban cuando abriste las Opciones, teclas incluidas.

## Predeterminado <!-- #default -->

En todas las páginas de Gráficos salvo Calidad, el botón **Predeterminado**, abajo a la izquierda, devuelve los ajustes de esa página a los valores predeterminados de wkbai. No son los ajustes de tu [calidad gráfica](graphics/quality.md): para recuperar estos, vuelve a elegir la calidad. Las demás páginas se quedan como están. Aceptar conserva el cambio; Cancelar lo deshace junto con el resto.

## Por dónde empezar con los gráficos <!-- #where-to-start-with-graphics -->

En [Gráficos](graphics/index.md) verás qué hace cada página, qué ajustes cuestan más y qué reducir en un equipo más lento.

> wkbai: las Opciones del original tienen un puñado de ajustes en unas pocas páginas. Las de wkbai son propias y tienen muchísimos más, dibujadas con los controles deslizantes y los botones del original. Los interruptores del original que siguen teniendo sentido (Ajuste automático de la cámara, Un solo clic selecciona todas las unidades, Sonido 3D) también están aquí.
