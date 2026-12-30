---
title: Crear campañas y misiones
order: 235
translation-of: 2483cbc6a02a
---

# Crear campañas y misiones <!-- #making-campaigns-and-missions -->

En wkbai, una campaña es un archivo, `campaign.json`, y los objetivos, los activadores, las ventanas de texto y los recorridos de cámara de una misión también pueden ser un archivo, `mission.json`. Los dos son texto sin formato, así que se puede crear una campaña sin las herramientas del original y distribuirla en un [mod](mods.md). La pantalla de campaña muestra todas las campañas que encuentra, con Kingmaker en primer lugar ([la pantalla de campaña](help:ui/frontend/campaign)).

## campaign.json <!-- #campaignjson -->

Una campaña es el archivo `Campaigns\<id>\campaign.json`, donde `<id>` es el nombre de la campaña. Se lee de un mod (formato 3, [mods](mods.md#mod-format-3)), de `saved\Campaigns\<id>\` en tu [carpeta de usuario](../files.md#your-own-folder) o de los datos del juego.

- **Kingmaker** se convierte a partir del archivo `Campaigns\Kingmaker.cam` del original al cargarla, así que no se copia nada del juego, y se juega exactamente igual que antes: las mismas provincias, vecinos, generales y reparto. Un `Kingmaker\campaign.json` en un mod o en `saved` sustituye a la conversión, de modo que un mod puede cambiar Kingmaker.
- **Su tipo:** `conquest` (un mapa de vecinos, como Kingmaker), `chapters` (los nodos en orden) o `branching` (la forma de ganar un nodo decide lo que viene después; más abajo).
- **La campaña:** su nombre, la imagen del mapa de campaña (sin ella, el mapa es un panel liso con los marcadores y los nombres de los nodos), la historia que se muestra al empezar, las opciones de inicio (los recursos iniciales y los avances de Kingmaker, o un inicio fijo), el primer nodo, si los nodos ganados se pueden volver a jugar y lo que se lleva de un nodo al siguiente (los valores que se conservan: todos, ninguno o una lista).
- **Un calendario:** un año y una estación iniciales, que avanzan una estación, un año o varias estaciones por cada nodo ganado. La fecha se guarda en la campaña, y su estación es la estación inicial del nodo.
- **El entorno:** día y noche, estaciones, tiempo, latitud y clima, en la misma forma que el `environment` de una [carpeta de mapa](../ui/editor/map-format.md), para toda la campaña y para cada nodo. Una campaña sin ellos se juega como Kingmaker, con todo desactivado.
- **Un nodo** es una batalla: su nivel, su nombre, su recompensa y el texto de su historia, su región en el mapa y su marcador, sus vecinos, los nodos que hay que ganar antes (`requires`), los nodos que abre (`unlocks`) y la categoría de cada general IA (Recluta, Veterano, Élite; [jugadores IA](ai-opponents.md)). Los generales de la historia se pueden poner en nodos concretos; los demás se reparten por categoría según la semilla de la campaña.
- **El texto** se escribe en el archivo o se da como la clave de una línea de los textos del juego (`Languages\Language.txt`, o lo que añada un mod).
- Un nodo se gana cuando su script llama a `CONQUER_LEVEL`. La campaña guarda entonces el nodo, los valores que se conservan y la nueva fecha. Volver a jugar un nodo no cambia nada.

## Campañas ramificadas <!-- #branching-campaigns -->

En una campaña ramificada (`campaign.json` versión 2), la forma de ganar un nodo decide el siguiente.

- **Desenlaces:** una misión se gana con un desenlace que tiene nombre, por ejemplo `spared` o `razed`. Cada desenlace de un nodo indica los nodos que vienen después, los indicadores que fija y un epílogo propio; `*` equivale a cualquier otro desenlace. El siguiente nodo también puede depender de indicadores.
- **El final:** cuando el desenlace con el que se ganó un nodo no lleva a ninguna parte, esa rama ha terminado, y el mapa de campaña dice que la campaña ha llegado a su fin.
- **Prólogo y epílogo:** una campaña, y cada nodo, pueden tener pasos que se muestran antes (prólogo) o después de ganar por primera vez (epílogo). Un paso es un texto en un cuadro con «Aceptar», un vídeo (que se reproduce como el de introducción) o un **nivel cinemático**: un nivel con su propia misión que no gana nada; el mapa de campaña continúa cuando termina, y salir de él desde el menú lo omite.

## Desenlaces e indicadores <!-- #outcomes-and-flags -->

Los indicadores («flags» en los scripts) son números con nombre que pasan de misión en misión, por ejemplo si mostraste clemencia. La partida de un nodo empieza con los indicadores de la campaña; su script los lee y los fija. Cuando se gana el nodo, la campaña guarda los indicadores de la partida y los del desenlace, junto con el propio desenlace. Un indicador que nunca se ha fijado vale 0. Igual que con los valores, volver a jugar un nodo no cambia nada.

## mission.json <!-- #missionjson -->

Un nodo puede nombrar un `mission.json` (un nombre sin ruta está en la carpeta de la campaña). Contiene:

- **Objetivos**, cada uno con su texto y un marcador en el minimapa, visibles, en gris u ocultos, y marcados como cumplidos.
- **Activadores**, que se comprueban cada segundo de tiempo de juego: al empezar, tras unos segundos, por un indicador, por un valor de un jugador, por las unidades de un jugador cerca de un lugar, cuando han desaparecido los objetos de un alias, cuando se ha cumplido un objetivo u otro activador, y cualquier combinación de estos (todos, alguno, no). Un activador actúa una vez, o cada segundo mientras se cumpla, y puede empezar desactivado.
- **Acciones:** objetivos y marcadores, ventanas de texto de una o varias páginas (con hasta 4 botones, cada uno con sus propias acciones, para dar a elegir), fijar o aumentar indicadores y valores, recorridos de cámara, cinemáticas, activar y desactivar activadores, acciones al cabo de unos segundos, ganar con un desenlace, perder, bloquear el tiempo y la interfaz.
- **Recorridos de cámara** con posiciones clave, cada una con el lugar donde está la cámara, hacia dónde mira y los segundos hasta llegar a ella.
- **Cinemáticas** (el prólogo, el epílogo o cualquier acción): la interfaz se oculta y el tiempo se detiene mientras transcurre un recorrido de cámara y se muestra una ventana de texto; terminan con «Aceptar», con un botón o al acabar el recorrido.
- **Ajustes:** un bloque de entorno, que se aplica después de los de la campaña y del nodo.

wkbai convierte una misión en un script normal de los datos del juego cuando empieza su nodo, así que funciona como las misiones del original: la [ventana de objetivos](help:ui/hud/objectives), las ventanas de texto, los recorridos de cámara y el bloqueo del tiempo. Una partida guardada durante una misión conserva la misión, que continúa al cargarla, y lo mismo ocurre con las grabaciones.

## Nuevas palabras para scripts <!-- #new-script-words -->

Los scripts de los datos del juego, incluidos los de una misión, tienen cuatro palabras nuevas:

| Palabra | Tipo | Qué hace |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | acción | gana el nivel, como el `CONQUER_LEVEL` del original, con un desenlace para una campaña ramificada (sin él, como antes) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | acción | fija un indicador de la campaña |
| `CAMPAIGN_FLAG "<name>"` | valor | un indicador de la campaña, 0 si nunca se ha fijado |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | valor | cuántos personajes de los jugadores están a esa distancia del lugar, en metros, o más cerca |

## Comprobar y convertir <!-- #checking-and-converting -->

Desde un símbolo del sistema en la carpeta de wkbai:

- `wkbai --campaign check <id>` carga una campaña y dice qué errores tiene; `wkbai --campaign list` enumera las campañas encontradas e indica de dónde viene cada una.
- `wkbai --campaign convert` escribe la conversión de Kingmaker en `exported\Campaigns\Kingmaker\campaign.json`, en tu carpeta de usuario, como punto de partida para la tuya.
- `wkbai --mission check <mission.json>` comprueba una misión; `wkbai --mission compile <mission.json>` escribe su script de los datos del juego en `exported\Missions`.

Un archivo con errores se rechaza indicando el motivo, igual que una versión del formato más nueva de la que lee tu wkbai.

## El ejemplo: Jarl's Ford <!-- #the-sample-jarls-ford -->

El código fuente de wkbai (no el juego instalado) incluye una campaña de ejemplo, `samples\JarlsFord`: un mod de formato 3. Copia la carpeta en tu carpeta de mods y la pantalla de campaña mostrará «Jarl's Ford» junto a Kingmaker. Se juega en el mapa «Cuatro picos» del original, así que no contiene nada del juego, y todo su texto está en sus propios archivos.

- Cuatro nodos: el vado, luego el salón o la persecución, y después la corona.
- El vado tiene un prólogo de texto y un nivel cinemático (la cámara gira alrededor del vado). Termina con una elección: perdonar al jarl (el indicador `mercy` pasa a 1 y a continuación viene el salón) o quemar su salón (a continuación viene la persecución), cada una con su propio epílogo.
- El salón lee el indicador: si hubo clemencia, los hombres del jarl traen oro y comida. La corona, el final de las dos ramas, vuelve a leerlo para sus últimas palabras.

> wkbai: las campañas del original son archivos `.cam`, y sus misiones son solo scripts de los datos del juego; campaign.json, mission.json, las ramas, los indicadores y las cuatro palabras para scripts son propios de wkbai.
