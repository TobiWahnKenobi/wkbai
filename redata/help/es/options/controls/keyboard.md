---
title: Teclado
order: 10
translation-of: c5b413e9196b
---

# Teclado <!-- #keyboard -->

Todas las acciones de teclado del juego, agrupadas por secciones y con dos teclas cada una. Puedes cambiar cualquiera, también por combinaciones con Ctrl, Mayús y Alt. Lo que hace cada acción se describe en [la lista de teclas](help:controls/keys).

![Controles > Teclado](shot:options-keyboard)

## Los grupos de acciones <!-- #the-groups -->

- **Cámara:** mover la vista, girar la cámara, saltar a la selección.
- **Selección y órdenes:** seleccionar edificios y unidades de un tipo, órdenes como alto, patrullar, seguir y proteger, girar un edificio al colocarlo.
- **Grupos:** guardar y seleccionar los grupos del 0 al 9.
- **Juego:** el menú de la partida, las Opciones, el chat, la pausa, la velocidad del juego, los objetivos de la misión y la tecla para recuperar el mando del control por agente.
- **Ventanas y herramientas:** ocultar la interfaz, las estadísticas, la cronología, los tiempos de fotograma, el editor de mapas.
- **Editor de mapas (F8):** deshacer, rehacer, mover y girar objetos en el editor.
- **Grabaciones:** la pausa, el registro, más rápido y más lento al ver una grabación.
- **Teclas de trucos (solo en el modo de trucos):** aparecen en gris; solo funcionan en una escaramuza con el [Modo trucos](../../ui/frontend/skirmish/weather.md#cheat-mode) activado.

La rueda del ratón desplaza la lista; cuando hay más teclas de las que caben, aparece «Desplázate para ver más teclas».

## Tecla y Segunda tecla <!-- #key-and-second-key -->

Los dos botones de cada fila: la primera y la segunda tecla de la acción, o «(ninguno)». Cualquiera de las dos activa la acción.

## Cambiar una tecla <!-- #changing-a-key -->

Haz clic en el botón de una tecla: muestra «Pulsa una tecla…». Pulsa la tecla o, para una combinación, mantén Ctrl, Mayús o Alt y pulsa la tecla. **Esc** deja de esperar y conserva la tecla que había.

## Borrar <!-- #clear -->

Aparece mientras se espera una tecla: deja ese hueco sin ninguna tecla.

## Predeterminado <!-- #default -->

Devuelve a la acción sus dos teclas originales. Aparece en gris si ya tiene las predeterminadas.

## Cuando una tecla ya se usa <!-- #when-a-key-is-already-used -->

Una tecla que otra acción usa en el mismo lugar y momento tiene un marco rojo. Si asignas una tecla así a una acción, se te pregunta qué hacer:

- **Intercambiar:** la otra acción recibe la tecla que tenía esta.
- **Borrar la otra:** la otra acción pierde la tecla.
- **Cancelar:** no cambia nada.

Las teclas solo entran en conflicto donde funcionan las dos acciones: las del editor de mapas y las de las grabaciones pueden coincidir con las de la partida, porque funcionan en momentos distintos.

## Restablecer todo <!-- #reset-all-to-defaults -->

Devuelve todas las teclas de todas las acciones a su valor predeterminado, después de preguntar.

## Consejos <!-- #tips -->

- Los cambios se conservan al pulsar Aceptar y se deshacen con Cancelar, como en cualquier otro ajuste.
- Las teclas se guardan en el archivo de ajustes, en `keyBindings`.

> wkbai: las teclas del original no se pueden cambiar. Las predeterminadas de wkbai siguen las del original cuando este tiene una tecla para la acción (O para los objetivos de la misión, por ejemplo), y todas se pueden cambiar.
