---
title: Archivos y carpetas
order: 3
translation-of: 436a4a06c693
---

# Archivos y carpetas <!-- #files-and-folders -->

wkbai usa tres carpetas. Lee la carpeta del juego, guarda sus ajustes junto a él mismo y escribe todo lo demás en una carpeta tuya.

## La carpeta del juego <!-- #the-games-folder -->

La carpeta de tu *Warrior Kings: Battles*, con su `data.bcp`. wkbai solo lee de ella y nunca escribe allí. Su ajuste es `gamePath` ([instalar wkbai](install.md#when-wkbai-cant-find-the-game)).

Los archivos comprimidos (`.bcp`) que hay junto a `data.bcp` y la carpeta `data` del juego se leen como mods, igual que hace el juego original ([la pantalla Mods](ui/frontend/mods.md)). También se pueden cargar las partidas guardadas de la carpeta `saved` del propio juego.

## La carpeta de wkbai <!-- #wkbais-folder -->

La carpeta en la que está instalado wkbai, normalmente `%LOCALAPPDATA%\Programs\wkbai`, o aquella en la que lo descomprimiste (en rigor, la carpeta desde la que se inicia wkbai):

- **`wkconfig.json`:** todos tus ajustes, también las teclas ([ajustes sin menú](options/config-file.md)).
- **`mods`:** tus carpetas de mods, cada una con su `mod.json`. El ajuste `modsPath` puede señalar otra carpeta.
- **`redata`:** los menús propios de wkbai, los scripts de la interfaz, las IA en Lua y esta ayuda. Déjala como está: una actualización la sustituye.

## Tu propia carpeta <!-- #your-own-folder -->

`%APPDATA%\wkbai`: escríbelo en la barra de direcciones de una ventana del Explorador de Windows para abrirla. Aquí va todo lo que escribe wkbai:

| Carpeta o archivo | Qué contiene |
|---|---|
| `saved\Save_Games` | tus partidas guardadas ([Guardar como](ui/frontend/save.md)) |
| `saved\Recordings` | las partidas grabadas, cada una en una carpeta ([partidas guardadas y grabaciones](mechanics/saves-and-replays.md)) |
| `saved\Campaigns` | tus campañas ([Campaña](ui/frontend/campaign.md)), y las campañas hechas por ti, en carpetas propias (`saved\Campaigns\<id>\campaign.json`, [crear campañas y misiones](mechanics/campaigns-and-missions.md)) |
| `saved\Armies` | los ejércitos de Valhalla que has guardado ([Alistar ejércitos](ui/frontend/skirmish/army.md)) |
| `saved\Warrior Kings Game Set\AI Generals` | los generales IA que has creado ([Editor de generales IA](ui/frontend/general-editor.md)) |
| `saved\Unlocked Levels.txt` | los niveles que ha desbloqueado una campaña |
| `saved`, otras carpetas | los mapas que has hecho en el editor de mapas y archivos que sustituyen a los del juego (véase más abajo) |
| `crashes` | informes de fallos ([solución de problemas](troubleshooting.md#when-wkbai-crashes)) |
| `shadercache` | los shaders preparados para tu tarjeta gráfica; se puede borrar sin riesgo, wkbai los vuelve a crear |
| `farlandcache` | las tierras más allá del borde del mapa, conservadas en el disco ([Ampliar el mapa](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)); se puede borrar sin riesgo |
| `mapcache` | el agua, las costas y las tierras inundables de cada mapa, calculadas una vez y conservadas para que el mapa se cargue antes la próxima vez; 512 MB como máximo, y se eliminan los mapas a los que no se ha jugado en 90 días; se puede borrar sin riesgo, wkbai la vuelve a crear (`"mapDataCache": false` en `wkconfig.json` la desactiva) |
| `help\shots` | las capturas de pantalla que muestra esta ayuda, una vez tomadas |
| `HostMods` | mods que te ha enviado el anfitrión de una partida multijugador, solo para esa partida; wkbai los borra al terminar |
| `chronicles` | cronologías que has exportado como Markdown o páginas web ([Exportar](ui/hud/chronicle.md#export)) |
| `exported` | modelos exportados para hacer mods ([mods](mechanics/mods.md#replacing-models-and-textures)) |
| `plugins` | tus propios complementos de búsqueda de partidas y de escalado, si tienes alguno (los archivos de AMD para [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) van, en cambio, en `plugins\fsr4`, dentro de la carpeta de wkbai) |
| `agent` | imágenes tomadas por un programa que juega mediante el [control por agente](options/agent-control.md) |
| `matchmaking.json` | el identificador de este equipo para la búsqueda de partidas en línea |

**Un archivo de `saved` sustituye al archivo del juego que tenga la misma ruta,** cuando ni el juego ni un mod lo tienen. Los mods también usan esto.

**Otro lugar:** el ajuste `userPath` de `wkconfig.json` traslada tu propia carpeta a otro sitio, por ejemplo `"userPath": "D:\\wkbai-files",`. wkbai usa entonces esa carpeta y ya no mira en `%APPDATA%\wkbai`.

**Desde wkbre2:** wkbai se llamaba antes wkbre2. En su primer inicio, wkbai copia una carpeta `%APPDATA%\wkbre2` antigua en `%APPDATA%\wkbai`. La carpeta antigua queda como estaba.

## Copia de seguridad <!-- #backing-up -->

Para tener a salvo tus partidas, copia la carpeta `saved` de tu propia carpeta y el `wkconfig.json` de la carpeta de wkbai. Nada más necesita copia de seguridad: las demás carpetas se vuelven a crear solas.
