---
title: Mods
order: 80
translation-of: 20256ab7471d
---

# Mods <!-- #mods -->

El gestor de mods muestra todos los mods que wkbai ha encontrado y te permite activar o desactivar cada uno y elegir su orden.

![La pantalla Mods con algunos mods en la lista](shot:frontend-mods)

## De dónde salen los mods <!-- #where-mods-come-from -->

- **Archivos comprimidos:** archivos `.bcp` junto al `data.bcp` del juego, en la carpeta del juego.
- **Carpetas:** la carpeta `data\` de la carpeta del juego y cada carpeta de mod dentro de la carpeta `mods` (el ajuste `modsPath` de `wkconfig.json` puede señalar otra carpeta; consulta [ajustes sin menú](../../options/config-file.md#modspath)).
- El `data.bcp` del propio juego se carga siempre primero, por debajo de todos los mods. Lo indica la segunda línea de la pantalla.

## La lista de mods <!-- #the-list-of-mods -->

Una fila por mod, con su nombre y su versión; debajo, su descripción (o qué clase de mod es) y las campañas que trae. Si un mod activado tiene un problema, este aparece en rojo bajo su nombre en lugar de la descripción. Si hay más mods de los que caben, la rueda del ratón desplaza la lista.

## Activado y desactivado <!-- #on-and-off -->

El primer botón de cada fila pone ese mod en **Activado** o **Desactivado**. Un mod desactivado aparece en gris y no se carga.

## Subir y bajar <!-- #up-and-down -->

**Subir** y **Bajar** mueven un mod en la lista. En cuanto mueves uno, la lista pasa a ser tu propio orden de carga: un mod situado más abajo prevalece sobre los de arriba cuando cambian el mismo archivo. La línea superior de la pantalla te dice qué orden se está usando.

## Aplicar <!-- #apply -->

Carga los mods tal como están ahora en la lista. Se ilumina cuando has cambiado algo. Los cambios no se usan hasta que lo pulsas.

## Orden original <!-- #original-order -->

Vuelve a la regla del juego original: cada archivo se toma del archivo comprimido o la carpeta que tenga su copia más reciente, sea cual sea el orden de la lista. Solo está iluminado mientras se usa tu propio orden; pulsa después Aplicar.

## Atrás <!-- #back -->

Vuelve al [menú principal](main.md) sin aplicar los cambios pendientes. Esc hace lo mismo.

## Consejos <!-- #tips -->

- Si dos mods se disputan el mismo archivo, pon más abajo el que quieras que gane.
- En multijugador, un mod que cambia las reglas del juego debe coincidir con el del anfitrión; los mods que solo cambian el aspecto o los sonidos son libres. El anfitrión elige lo estricto que es esto; consulta [los ajustes del anfitrión](multiplayer/host.md#mods).

> wkbai: el juego original no tiene gestor de mods; simplemente lee todos los archivos comprimidos y la carpeta `data`, y gana el archivo más reciente. wkbai lo conserva como Orden original.
