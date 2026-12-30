---
title: Mods
order: 230
translation-of: dc624d97d3bb
---

# Mods <!-- #mods -->

Un mod añade archivos al juego o sustituye los suyos. wkbai lee las reglas de los datos del juego, así que un mod puede cambiar casi todas las reglas de estas páginas. Cómo activar y desactivar mods se explica en [la pantalla Mods](help:ui/frontend/mods).

## Lo que puede cambiar un mod <!-- #what-a-mod-can-change -->

| Clase | Qué cambia |
|---|---|
| **Los datos del juego** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | las reglas: unidades, edificios, costes, puntos de vida, daño, investigación, consumo de comida, alineamiento, victoria, los scripts de la IA |
| **Mapas y niveles** | mapas nuevos, niveles de campaña, escenarios; también las [carpetas de mapa](../ui/editor/map-format.md) propias de wkbai en la carpeta `Maps` del mod |
| **Modelos, texturas, sonidos, música** | el aspecto y el sonido de las cosas (wkbai también acepta texturas `.png`, `.dds` y `.ktx2` de cualquier tamaño en lugar de las originales) |
| **Scripts en Lua** | los menús y la interfaz de la partida; entradas de menú y pantallas nuevas |
| **Campañas** (`Campaigns\<id>\campaign.json`, formato 3) | campañas nuevas junto a Kingmaker, o Kingmaker modificada ([crear campañas y misiones](campaigns-and-missions.md)) |
| **Textos** (`Languages\Add\<name>.txt`, formato 3) | líneas nuevas en los textos del juego, o líneas cambiadas, por clave (más abajo) |
| **IA en Lua** (`LuaAI\<name>.lua`) | jugadores IA nuevos, que se eligen para cada posición en la sala ([jugadores IA](ai-opponents.md)) |

- Un mod incluye solo sus propios archivos. Un archivo con la misma ruta que uno del juego lo sustituye.
- Las tablas de costes y puntos de vida de la ayuda leen los datos del juego cargados, así que muestran las cifras propias de un mod.
- **Las correcciones de wkbai a los datos del juego** están en una carpeta de parches (`Warrior Kings Game Set\wkbai patches`) que se carga después de los datos del juego. Un mod puede sustituir un parche por su propia copia o añadir parches propios. Los parches actuales corrigen el final de «Rey de la colina», hacen que los rayos apenas arañen los edificios, añaden la bonificación por la artesanía de invierno y permiten que la nieve en un tejado proteja del fuego un edificio (`Snow and Fire.cpp`, [lluvia y nieve sobre edificios en llamas](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- WKB.exe conoce unas decenas de palabras clave de script que no usa ningún script del juego publicado. wkbai las admite todas, así que funcionan los mods escritos para el original que las usan.

## Sustituir modelos y texturas <!-- #replacing-models-and-textures -->

wkbai lee más tipos de modelos y texturas que el original, así que un mod puede traer gráficos nuevos sin las viejas herramientas del juego.

- **Modelos glTF:** un archivo `X.glb` o `X.gltf` junto a un modelo del juego `X.mesh3`, en la misma ruta, se dibuja en su lugar. Puede estar en un mod o en la carpeta `saved` de [tu propia carpeta](../files.md#your-own-folder). Un modelo glTF tiene como máximo 65.535 vértices y ninguna animación propia, y conserva los puntos de anclaje del modelo original (banderas, humo, el lugar donde aparecen las unidades nuevas).
- **Exportar los modelos del juego:** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` en `wkconfig.json` escribe cada modelo de esa carpeta y sus subcarpetas (o un único `.mesh3` indicado ahí) como archivo `.glb` en la carpeta `exported` de tu propia carpeta, en su misma ruta. Después wkbai se cierra. Quita luego el ajuste. Edita un modelo exportado y ponlo en `saved`, en la misma ruta, para probarlo, por ejemplo `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Mapas de material:** junto a una textura `T.tga`, los archivos `T_albedo`, `T_normal`, `T_orm` (oclusión ambiental, rugosidad y metalicidad) y `T_emissive` (luz propia, como la de las ventanas iluminadas), cada uno en `.png`, `.tga`, `.dds` o `.ktx2`, dan más detalle al renderizador mejorado en todos los modelos que usan esa textura. Donde mejor se ven es con los [Brillos en modelos](../options/graphics/models.md#model-highlights) activados. Un mapa `T_height` añade relieve ([relieve por paralaje](../options/graphics/models.md#parallax-occlusion-mapping-models)).

Cuando las reglas de un mod nombran una imagen de puntero de ratón que el mod no trae, wkbai usa el puntero normal del juego y lo indica en su registro.

## Mapas de material para el terreno <!-- #material-maps-for-the-ground -->

Las imágenes del terreno (`Maps\Map_Textures\<name>`, cada una un atlas de 4 x 4 celdas) también pueden tener mapas de material, junto a la imagen de sustitución de un mod en la misma carpeta; puede faltar cualquiera de ellos:

- **`<name>_normal`:** las irregularidades de la superficie como mapa de normales (+z hacia fuera, la disposición de DirectX). Sin él se usa, como antes, el mapa de relieve del propio juego.
- **`<name>_orm`:** oclusión, rugosidad y metalicidad, para que el terreno refleje el sol y el cielo igual que los modelos. Sin él, el terreno se ilumina como antes.
- **`<name>_height`:** el relieve para el [relieve por paralaje](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain): el blanco es la superficie; el negro, 12 cm por debajo.

Los mapas cubren todo el atlas con la misma disposición que la imagen, celda por celda. Desenfoca y crea los mipmaps dentro de cada celda, nunca a través de su borde, porque las celdas son imágenes sin relación entre sí. Se leen como datos lineales, no como sRGB, y el mapa de normales debe corresponder a las pendientes del mapa de alturas.

Las [transiciones generadas](../ui/editor/map-format.md#generated-transitions) del terreno se mezclan a partir de las imágenes tal como se han cargado, incluidas las de un mod, y se vuelven a crear en la siguiente carga cuando un mod cambia una de ellas. Para crearlas todas de nuevo, borra `saved\Maps\Map_Textures\Generated` en tu carpeta de usuario.

## Niveles que nombran algo que falta en los datos del juego <!-- #levels-that-name-what-the-game-set-lacks -->

Un nivel hecho para otros datos del juego, o para un mod que no está activado, puede dar a sus objetos órdenes o tareas que no existen en los datos con los que juegas. wkbai lo carga de todos modos:

- **Una orden que no existe en los datos del juego** se omite.
- **Una tarea que no existe** se sustituye por la propia de la orden, si la hay; si no, se omite.

Una orden sin ninguna tarea, que los datos del juego de un mod podrían definir, se rechaza cuando se da.

Cada caso escribe una línea que empieza por `WARNING:` en el registro del juego (la ventana de consola, consulta [el registro](../troubleshooting.md#the-log)), con el objeto y el nombre. Si un mapa se comporta de forma extraña, mira primero ahí: muchas veces significa que un mod que el mapa necesita está desactivado ([la pantalla Mods](../ui/frontend/mods.md)).

## Orden de carga <!-- #load-order -->

- **Orden original** (lo predeterminado): como en el juego original, prevalece la copia más reciente de cada archivo, esté en el mod o archivo .bcp que esté. Mods como WKB Plus cuentan con ello.
- **Tu propio orden:** sube o baja un mod en la pantalla Mods; entonces, los mods situados más abajo en la lista prevalecen sobre los de arriba.
- El `mod.json` de un mod puede nombrar los mods que necesita. Uno que falta se muestra en rojo; el mod se carga de todos modos.

## Formato de mod 3 <!-- #mod-format-3 -->

El `mod.json` de un mod dice para qué formato está hecho (`"wkbai": 3`). El formato 3 añade dos cosas:

- **Campañas:** `Campaigns\<id>\campaign.json` en el mod, con sus misiones ([crear campañas y misiones](campaigns-and-missions.md)). La pantalla Mods nombra las campañas de un mod, y la pantalla de campaña las muestra en su lista.
- **Textos por clave:** un archivo `Languages\Add\<name>.txt`, escrito como el `Language.txt` del juego (`KEY "text"`), se incorpora a los textos del juego: se añaden las claves nuevas y se sustituyen las que el juego ya tiene. Pon al archivo el nombre de tu mod, porque los archivos con el mismo nombre se sustituyen unos a otros, como cualquier archivo del juego. Un archivo que es UTF-8 válido de principio a fin se lee como UTF-8; cualquier otro, como los textos del propio juego.

Los mods de formato 1 o 2, o sin formato, se cargan como antes. Un mod de un formato más nuevo que el que lee tu wkbai se marca como «hecho para un wkbai más nuevo» y se carga de todos modos.

## Mods en multijugador <!-- #mods-in-multiplayer -->

Cada equipo carga por sí mismo los datos del juego y el mapa, y de forma predeterminada también ejecuta la partida completa ([lockstep](multiplayer.md)), así que las reglas deben coincidir:

- **Los mods de lógica** (scripts de los datos del juego, mapas, niveles y partidas guardadas) deben ser los mismos que los del anfitrión.
- **Los mods solo de aspecto** (modelos, texturas, sonidos, scripts de la interfaz) son libres: cada jugador puede usar los suyos.
- **Lo que elige el anfitrión** (ajustes de la sala): la misma lógica que el anfitrión (lo predeterminado), que el anfitrión envíe sus mods de lógica a los invitados para esta partida, ningún mod o solo los mods del anfitrión. A un invitado que no cumple se le dice por qué. Cuando el anfitrión envía sus mods, un invitado cuyo equipo no puede escribir uno de ellos (por ejemplo, con el disco lleno) no entra con la mitad: el rechazo de la sala dice «No se pueden usar los mods del anfitrión» y qué archivo es. Antes se borran los mods que quedaron de una partida anterior.

![La pantalla Mods con dos mods activados](shot:mech-mods-screen)
