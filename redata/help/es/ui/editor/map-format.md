---
title: El formato de mapas de wkbai
order: 95
translation-of: 86a650713c5f
---

# El formato de mapas de wkbai <!-- #wkbais-map-format -->

wkbai guarda los mapas que crea en un formato propio: una **carpeta de mapa**, `<name>.wkbai`, que reúne el mapa, su nivel y su agua. El [editor de mapas](index.md) guarda en ella, y wkbai juega tanto los mapas del juego original como las carpetas de mapa. Esta página es para creadores de mapas; para jugar uno, basta con encontrarlo en [Escaramuza](../frontend/skirmish/settings.md#the-map-list).

## Por qué una carpeta <!-- #why-a-folder -->

- **Una sola cosa que compartir.** El mapa, su nivel y su diseño del agua viajan juntos.
- **Tus cambios a mano, aparte.** La carpeta guarda lo que un creador ha cambiado a mano en capas propias, encima de aquello con lo que se hizo el mapa. Cuando el mapa se vuelve a construir a partir de su origen (con una herramienta o después de importarlo), se conservan tus trazos de altura, las casillas pintadas y los objetos movidos.
- **Sin los viejos límites.** Cualquier número de lagos, alturas más finas, una velocidad para cada río y acantilados que cruzan rectos la diagonal de la cuadrícula ([más abajo](#cliffs-across-the-diagonal)).

El juego original no puede leer carpetas de mapa. Para jugar un mapa en el original, usa [Exportar para el original](saving.md#export-for-the-original).

## Qué hay en una carpeta de mapa <!-- #whats-in-a-map-folder -->

| Archivo | Qué es |
|---|---|
| `map.json` | Los ajustes del mapa: su tamaño, su borde, la escala de alturas, el cielo, el sol y la niebla, sus texturas, el material de su suelo, sus jugadores, si quieres su propio día, estaciones y tiempo (más abajo) y, también opcional, el plan con el que se hace su terreno ([el terreno a partir de un plan](#the-land-from-a-plan)) |
| `heights.png` | Las alturas, como una imagen en grises de 16 bits con un punto por cada esquina de una casilla de 5 m; el norte está arriba |
| `heights.hand.png` | Lo que los pinceles del editor han añadido a las alturas |
| `layers\source.png` | Un mapa de alturas o un terreno real del que salen las alturas (opcional; consulta [mapas de alturas y terreno real](#heightmaps-and-real-land)) |
| `tiles.hand.json` | Las casillas pintadas a mano |
| `water.json` | Los lagos (cualquier número) y el [diseño del agua](water.md): superficie, regiones marinas, cursos de agua y sus velocidades, cascadas |
| `level.txt` | El nivel: jugadores, objetos, zonas, alias, y qué objetos han puesto las reglas del mapa y cuáles se han puesto a mano |
| `minimap.png` | La imagen del minimapa (opcional) |
| `build\` | La crea wkbai y nunca se edita (consulta [la carpeta build](#the-build-folder)) |

Son simples archivos JSON, de texto y de imagen PNG, así que un creador de mapas también puede cambiarlos con otras herramientas.

## Dónde las encuentra wkbai <!-- #where-wkbai-finds-them -->

- `saved\Maps`, en tu [propia carpeta](../../files.md#your-own-folder), donde guarda el editor;
- la carpeta `Maps` de un [mod](../../mechanics/mods.md) activado;
- `saved\Maps`, en la carpeta del juego.

La sala de escaramuza y el editor de mapas muestran cada carpeta una sola vez. Una carpeta llamada «2 Player Green Vale» aparece entre los mapas de escaramuza como «Green Vale (2)» y el filtro de jugadores la encuentra; con cualquier otro nombre está al final de la lista, con el filtro en Todos, y tiene un puesto de jugador por cada una de sus posiciones iniciales. Un nivel con el mismo nombre que una carpeta no aparece otra vez.

## El día y el tiempo propios del mapa <!-- #the-maps-own-day-and-weather -->

El archivo `map.json` de un mapa puede llevar un bloque `environment`: si el mapa tiene día y noche y cuánto dura un día, la hora y la luna con las que empieza, si tiene estaciones, cuánto duran, cuál va primero y lo duras que son, cada cuánto cambia el tiempo y qué tipos de tiempo puede haber. También puede llevar la `latitude` del mapa (grados, de -75 a 75, en negativo para el sur; 47 si falta), que fija el recorrido del sol y la duración del día ([Sol y latitud](latitude.md)); la `fog` (en una partida con [Tipos de niebla](../frontend/skirmish/weather.md#kinds-of-fog) activado en la sala: `strength` para el tiempo de niebla, `morning`, `sea` y `hills`, cada una mantenida con esa fuerza, de 0 a 1, durante toda la partida; si se omite, decide el tiempo; el mapa no puede activar los tipos de niebla); el `climate` (la clave de un clima: `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (también `maritime` o `subpolar oceanic`), o `classic`; `auto` lo calcula a partir de la latitud y las casillas, y lo mismo hace una carpeta de mapa sin `climate`; [Clima](climate.md)); `warmCurrent` (`true` para una corriente marina cálida frente a la costa del mapa, como la corriente del Golfo: estaciones más suaves, sobre todo los inviernos más allá de los 40° norte o sur, y un clima marítimo más al norte; [el clima del mapa](../../mechanics/climate.md#how-the-map-sets-its-climate)); y las `tides`: la amplitud de marea viva de una costa abierta en metros, la hora de la pleamar y una amplitud por región marina ([Mareas](tides.md)). Una partida nueva que se inicia en el mapa desde la sala empieza con estos valores en lugar de los ajustes de la [pestaña Estaciones y tiempo](../frontend/skirmish/weather.md) que se hayan dejado en su valor predeterminado. Un ajuste cambiado en la sala se queda como se puso allí.

## El terreno a partir de un plan <!-- #the-land-from-a-plan -->

En lugar de pintar cada colina a mano, un creador de mapas (o un asistente de IA) puede describir el terreno en `map.json` y dejar que wkbai haga las alturas:

- **`terrain`:** el terreno en general: su altura base, el nivel del mar y la anchura de sus playas, lo accidentado que es (ruido) y cuánto lo han desgastado el agua y el tiempo (erosión).
- **`features`:** una lista de formas, cada una en una posición en metros, igual que se colocan los objetos: **hill** (colina), **range** (una cordillera a lo largo de una línea, con pasos que la cruzan), **plateau** (meseta, con rampas de subida), **valley** (valle), **basin** (cuenca), **coast** (costa), **island** (isla), **river** (río, con vados), **pass** (paso), **terraces** (terrazas) y **flat** (un lugar llano, por ejemplo para una base). Cada una puede llevar un nombre y una nota sobre su función («la base del jugador 1», «el vado»).

`wkbai --author terrain "<folder>"` convierte el plan en `heights.png`: primero las formas, luego las irregularidades y el desgaste, y al final talla los pasos, las rampas y los lechos de los ríos, para que sigan siendo transitables. El mismo plan con la misma semilla da siempre el mismo terreno. Donde está el mar, el agua de la carpeta recibe un lago. El programa responde con cifras sobre el terreno: sus alturas, lo empinado que es, por qué parte pueden andar las unidades (la mayoría se tiene en pendientes de hasta 45 grados) y, para cada forma, si ha salido como se pedía: una meseta lo bastante llana para construir en ella, un paso o una rampa no demasiado empinados, un río que nunca corre cuesta arriba. `wkbai --author terrain-stats "<folder>"` da las mismas cifras del terreno tal como está ahora.

**Ríos con agua:** un río del plan con `"water": true` (y, si quieres, una `"speed"` en metros por segundo) recibe también su agua: una sola superficie inclinada que baja por su recorrido, con rápidos, saltos y cascadas donde cae el terreno ([cascadas](../../options/graphics/water.md#waterfalls)). `grade` suaviza su lecho hasta dejarlo con una caída uniforme en esa cantidad de metros; `"trough": false` omite el valle ancho que se talla primero, para los ríos en un terreno real que ya tiene sus valles. El agua nunca queda por encima de sus orillas, y los lagos del terreno conservan sus bordes. Donde el terreno de al lado es llano y está más bajo que el agua, recibe una orilla natural baja (como mucho, medio metro sobre el agua), de modo que el agua termina siguiendo la curva del propio río y no los escalones de la cuadrícula. Donde la orilla tendría que subir más de 0,75 m, el terreno se deja como está; el informe de construcción (`terrain.generated.riverBanks`) cuenta esos lugares y nombra uno de cada 50 (`leftLowAt`).

**Tus cambios a mano se conservan.** El plan solo escribe `heights.png`. Lo que has cambiado con los [pinceles de altura](terrain.md) está en `heights.hand.png`, que no se toca nunca, y se suma encima como antes.

## El suelo a partir de reglas <!-- #the-ground-from-rules -->

Las texturas del suelo también pueden salir de reglas, en el bloque `ground` de `map.json`: un conjunto predefinido (templado, nórdico o seco), el material para donde no se cumple ninguna regla y una lista de reglas, de las que vale la primera que se cumpla. Una regla nombra un material (como hierba, roca, arena o nieve) y cuándo se aplica: según la altura, la altura sobre el mar, la pendiente, la curvatura del terreno, la humedad, la cercanía a un río o al mar, una máscara pintada, etcétera. `wkbai --author materials "<folder>"` pinta las casillas con ellas: elige un material para cada punto y luego, para cada casilla, una imagen cuyos lados encajen con los de sus vecinas según las reglas de bordes de la propia base de datos de texturas, de modo que un suelo pasa al siguiente sin costuras. Las casillas que has pintado a mano se conservan. Responde con la cantidad que hay de cada material y dónde no encajaban las casillas; con `--png`, también con un mapa visto desde arriba. `wkbai --author material-presets` enumera los materiales y los conjuntos predefinidos.

Un material es una mezcla de suelos, como en los mapas originales: manchas grandes de bordes irregulares y otras más pequeñas repartidas entre ellas. `patchScale` fija el tamaño de las manchas más grandes, y el peso de cada suelo, su proporción. La hierba, por ejemplo, es sobre todo GRASS1, con GRASS3 y algo de GRASS4. La mayoría de los demás materiales incluidos tiene un segundo suelo en manchas pequeñas: playa (SAND2, SAND3), tierra de cultivo (GRASS2, GRASS1), prado (GRASS3, GRASS2), hierba seca y yerma (GRASS3), ladera (ROCK1), hierba rocosa (GRASS1), pedregal (GRASS5) y barro (GRASS1). Donde se juntan tres de estos suelos, los unen [transiciones generadas](#generated-transitions).

## Transiciones generadas <!-- #generated-transitions -->

Las texturas del juego no tienen transición para muchas parejas de suelos, como de hierba a roca o de arena a ladera, y ninguna para tres suelos que se juntan en una casilla. Donde las reglas del suelo necesitan una, la crea wkbai:

- **Se hacen en tu equipo:** se funden a partir de las imágenes del propio juego (las del paquete HD, si está activado) la primera vez que una partida carga sus texturas del suelo, y eso tarda un rato una sola vez (se hacen varias a la vez, en todos los núcleos del procesador menos uno). Mientras tanto, la pantalla de carga muestra «Creando las transiciones del suelo (una sola vez)» con un recuento y una barra propia, y la ventana sigue respondiendo; la sala de escaramuza ya no las crea al abrirse (espera a la pantalla de carga de la partida). Cuando se [construye](#the-build-folder) una carpeta de mapa, su ventana «Preparando el mapa» (en la sala de escaramuza y en el editor de mapas) también las crea y les dedica la mayor parte de su barra. Se guardan en `saved\Maps\Map_Textures\Generated`, en tu carpeta de usuario. Se vuelven a crear en la siguiente carga cuando cambia una de las imágenes de las que salen, por ejemplo si activas o desactivas el paquete HD o las imágenes del suelo de un mod. Si borras esa carpeta, se crean todas de nuevo. Nunca se distribuyen con el juego, y las transiciones propias de este se usan siempre primero; una generada solo cubre un caso que al juego le falta.
- **Bordes que las reglas no recogen:** dos imágenes que las reglas de bordes de la base de datos de texturas no permiten juntar se aceptan de todos modos si sus píxeles encajan tan bien que no se ve ninguna costura.

Con ambas cosas, las casillas en las que no encaja ninguna imagen son raras: en mapas grandes de terreno real y con colinas, unas pocas docenas, donde antes eran miles. El informe de construcción las sigue nombrando.

## Bases a partir de reglas <!-- #bases-from-rules -->

Los bloques `players` y `bases` de `map.json` disponen las bases de los jugadores cuando se construye el mapa:

- **Posiciones iniciales:** el `start` de cada jugador es un lugar en metros, o `"auto"` para que lo elija la construcción (`bases.auto` para todos los jugadores que no tengan uno). Las posiciones elegidas quedan lo más lejos posible unas de otras, apartadas del borde del mapa y del agua, en suelo llano y con espacio suficiente para construir.
- **El centro cívico** (una casa señorial, a menos que `base` nombre otro edificio) va en el lugar más cercano a la posición inicial en el que las reglas del propio juego dejarían construirlo a un campesino. Mira hacia el centro del mapa y tiene su propia ciudad, así que el jugador puede construir casas a su alrededor desde el primer minuto.
- **Edificios:** `buildings` (los de un jugador, o `bases.buildings` para todos) enumera con qué más empieza cada base: cuántos edificios, a qué distancia del centro cívico y en qué lado (hacia el centro del mapa, en sentido contrario o en una dirección). Cada uno va en el lugar más cercano que permiten las reglas del juego, dejando libre un camino ante la puerta del centro cívico.
- **Los campesinos** están en filas delante de la puerta.

El informe de construcción (`bases`) dice adónde ha ido cada posición inicial, cada centro cívico y cada edificio, y nombra los que no han encontrado sitio.

## Bosques y recursos a partir de reglas <!-- #woods-and-resources-from-rules -->

El bloque `scatter` de `map.json` reparte árboles y recursos por el mapa según reglas cada vez que se construye, a nombre del jugador neutral: bosques en los materiales elegidos, con su densidad, separación, agrupación, pendiente y distancia a las bases, hasta un máximo; y oro y piedra en grupos cerca de las bases o por todo el mapa.

- **Bosques según el hábitat:** una regla con `habitat` hace crecer su bosque donde crecerían los árboles: en manchas de buena tierra, más en las laderas de umbría que en las soleadas, con más probabilidad cerca del agua pero no en hileras a lo largo de ella, cada vez más ralo hacia las alturas, con claros y nunca en orillas encharcadas. `cover` fija la parte del terreno cubierta de bosque; la regla se atiene a un número máximo de árboles por kilómetro cuadrado (`maxPerKm2`, 700 de forma predeterminada, más o menos lo que tienen los mapas originales), así que los bosques son densos donde los hay y no ralos en todas partes.
- **Recursos justos:** los grupos cercanos a las bases (`fair`, activado de forma predeterminada) se disponen igual para todas: el mismo número, del mismo tamaño y a las mismas distancias; solo cambia el lado.
- **Otras reglas** pueden seguir la humedad del suelo (`moisture`) o una capa pintada (`densityMask`). La mezcla de árboles de un bosque puede cambiar con la altura (`objectsHigh`) o seguir una capa pintada con `"highMask"` (por ejemplo, una imagen de dónde están los pinos). No se pone nada en el agua, en terreno empinado, encima de otro objeto, junto a un edificio ni en una ciudad. Primero se ponen los recursos cercanos a las bases y después el resto. El informe de construcción cuenta lo que se ha colocado con cada regla y para cada base.

## Tierras lejanas guardadas <!-- #stored-far-land -->

Una carpeta de mapa puede traer las tierras que la rodean: `farland.png` (alturas de 16 bits, con el norte arriba) y `farland.json` (dónde está su esquina suroeste, el tamaño de sus celdas, sus alturas mínima y máxima y el nivel de su mar). Con [Ampliar el mapa](../../options/graphics/terrain-grass.md#extend-map) activado, esas tierras se dibujan alrededor del mapa en lugar de colinas y costas inventadas, y se funden con él desde el borde.

## Indicaciones para las tierras lejanas <!-- #hints-for-the-far-land -->

Aunque no guarde tierras lejanas, un mapa puede decir qué hay más allá de sus bordes: el bloque `farland` de `water.json` es una lista de indicaciones que sigue Ampliar el mapa. Cada una tiene un `kind`, una dirección (`toward`: un punto cardinal en inglés, como `"east"`, o grados; el norte es la parte de arriba del mapa) y la anchura del ángulo que abarca, visto desde el centro del mapa (`spread`, 90 grados de forma predeterminada):

- **`sea`:** mar más allá de ese lado, con su propia costa; `level` fija su altura si el mapa no tiene mar propio.
- **`land`:** tierra firme, sin mar.
- **`mountains`:** cordilleras altas.
- **`lowland`:** terreno suave, sin las colinas agrestes.
- **`river`:** el río que sale del mapa más cerca de `at` (o todos los de ese lado) tuerce hacia esa dirección a medida que avanza.

`from` fija a qué distancia del borde (en casillas, 8 como mínimo) actúa la indicación con toda su fuerza, y `weight`, lo fuerte que es. Un mapa sin indicaciones muestra las tierras lejanas como antes.

## Las comprobaciones del agua <!-- #the-water-checks -->

Cuando se construye una carpeta de mapa, se comprueba su agua. El informe de construcción (`water`) y `wkbai --author describe` enumeran lo que se ha encontrado, con los lugares en metros:

- **Lagos:** lo grande y profundo que es cada uno, y si es mar o lago. Se avisa si un lago se derrama por el borde del mapa, pasa al valle vecino mucho más allá de donde está pintado, inunda más de medio mapa o anega un lago más bajo; y también si es un charco: un lago grande con menos de un metro de profundidad en todas partes.
- **Ríos:** qué parte del recorrido de cada uno tiene agua, su tramo seco más largo, los lugares donde su agua sube aguas abajo (algo lo represa) y su velocidad. Se nombran las casillas pintadas como río que quedan secas.
- **Cascadas y rápidos:** todas las cascadas que se dibujarán, con su anchura y su caída, todas las colocadas que no dibujan nada, y los tramos empinados que se dibujan como aguas bravas.
- **Ríos que salen del mapa,** y todas las indicaciones para las tierras lejanas; se avisa si una indicación de río no tiene ningún río que salga del mapa por ahí.

## Las comprobaciones de colocación y equilibrio <!-- #placement-and-fairness-checks -->

El informe de construcción (`placement`, `fairness`) y `wkbai --author describe`, este también con los mapas originales, comprueban los objetos:

- **Colocación:** cada edificio frente a las reglas de construcción del propio juego, como si un campesino lo pusiera ahí: suelo, pendiente, espacio y su ciudad. Se nombra cada uno que no las cumple, con su lugar. También se nombran las unidades que están dentro de un edificio o en agua profunda, y los recursos que hay en el suelo de un edificio.
- **Equilibrio:** para cada base, la madera, el oro, la piedra y la comida que hay a menos de 200 m (`bases.fairnessRadiusM`), el suelo que podría cultivar y su rival más cercano. Se avisa si la base más pobre tiene menos de tres cuartos de la madera, el oro o la piedra de la más rica.

Los materiales del suelo son datos: `Maps\Materials\All_Textures.json` para las texturas del juego; un mod o conjunto de texturas trae su propio archivo del mismo tipo para su base de datos de texturas.

## Mapas de alturas y terreno real <!-- #heightmaps-and-real-land -->

- **Una imagen de alturas** (`wkbai --author heightmap`): una imagen en grises (PNG de 8 o 16 bits, un archivo sin formato, un `.hgt` de SRTM o un GeoTIFF), recortada y ajustada a un intervalo de alturas, se convierte en la base del plan (`layers\source.png`). Las formas del plan se funden con ella, así que se pueden tallar en ella ríos y pasos.
- **Terreno real** (`wkbai --author elevation`): datos de elevación de un lugar real, de archivos GeoTIFF de Copernicus GLO-30 o `.hgt` de SRTM o, para Gran Bretaña, de OS Terrain 50, del Ordnance Survey (hojas `.asc` de la cuadrícula nacional británica, `"source": "os-terrain-50"`), adaptados al mapa: se comprimen a su tamaño, se conservan las pendientes o se hacen más fuertes, se allana lo demasiado empinado para jugar y se localiza el mar. wkbai nunca descarga nada: si faltan los archivos, `wkbai --author elevation-tiles` nombra las hojas que necesita el lugar, y dice dónde conseguirlas, cuánto ocupan y qué licencia tienen. La licencia de los datos y la atribución que exige van a las referencias de `map.json`; consérvalas cuando compartas el mapa. Los mapas de lugares reales pueden llevar más atribuciones, por ejemplo de sus bosques y ríos, en `region.data`.

## La carpeta build <!-- #the-build-folder -->

Antes de que se pueda jugar una carpeta de mapa, wkbai la construye en `build\`, dentro de ella: un mapa, un nivel y el agua en la forma que carga el juego, con un informe de lo que ha encontrado. Lo hace por sí solo cuando la carpeta es nueva, cuando algo ha cambiado en ella o cuando una versión nueva de wkbai construye los mapas de otra manera (como la que trajo [el suelo a partir de reglas](#the-ground-from-rules)), así que la primera carga después de un cambio tarda un poco más. En la sala de escaramuza esto ocurre en segundo plano, con una ventana «Preparando el mapa» y una barra de progreso ([la lista de mapas](../frontend/skirmish/settings.md#the-map-list)). Puedes borrar `build\` en cualquier momento o no incluirla al compartir el mapa; si la compartes, el mapa se carga en el otro equipo sin volver a construirse, siempre que conserve su nombre y su lugar entre los mapas, no haya cambiado nada en él y ambos equipos tengan la misma versión de wkbai.

La construcción numera a los jugadores como los mapas originales (el jugador neutral, 1026; los jugadores, desde 1027), así que las reglas del juego que nombran a un jugador también funcionan en los mapas hechos en wkbai: por ejemplo, una carreta que ha perdido a su conductor, la diplomacia de la IA y los edificios a lo largo de los caminos. Las carpetas de mapa construidas por un wkbai anterior se vuelven a construir una vez, la primera vez que se cargan.

## Acantilados que cruzan la diagonal <!-- #cliffs-across-the-diagonal -->

El juego dibuja cada casilla de 5 m como dos triángulos. El juego original siempre corta todas las casillas por la misma diagonal, así que un acantilado o una costa empinada que cruza la cuadrícula en el otro sentido sale con dientes de sierra, un escalón por casilla. En los mapas propios de wkbai, cada casilla se corta por la diagonal cuyas esquinas tienen alturas más parecidas, de modo que ese acantilado es una sola pared recta; con la [teselación del terreno](../../options/graphics/terrain-grass.md#terrain-tessellation) activada, el suelo suavizado respeta esas paredes. Un acantilado con otro ángulo (que no siga una fila, una columna ni una diagonal) sigue haciendo pequeños escalones; repartir su caída en unos pocos metros los iguala.

`heights.split`, en `map.json`, fija el corte: `"auto"`, el nuevo; `"fixed"`, el del original. Si falta, los mapas hechos en wkbai (y los originales guardados desde el editor) usan `"auto"`; los mapas importados (más abajo) mantienen `"fixed"`, y los propios mapas originales se dibujan como siempre. Los pinceles de altura del editor actualizan los cortes mientras pintas.

El juego también sigue el corte:

- **Las unidades se apoyan en el suelo tal como se dibuja**, así que nada flota sobre la esquina cortada de un acantilado ni se hunde en ella.
- **Se puede andar por las esquinas cortadas de lo alto de un acantilado:** una casilla de arriba cuya mitad plana está nivelada cuenta por esa mitad. El acantilado en sí sigue cerrando el paso, igual que la mitad plana de su pie.
- **Las sombras con trazado de rayos** caen de los acantilados tal como se dibujan.
- **La mitad plana de una casilla de acantilado** muestra el suelo de la meseta o del fondo del valle de al lado en vez de la imagen del acantilado, de modo que el borde de este también sigue la diagonal.

## Importar un mapa original <!-- #importing-an-original-map -->

`wkbai --author import "<level>"` convierte un mapa original (por ejemplo, `2 Player 4 Peaks.lvl`) en una carpeta de mapa en `saved\Maps`, con todas las casillas como estaban. Un mapa importado se juega exactamente igual que el original. Al guardar un mapa original desde el editor también se convierte en una carpeta de mapa, con tus cambios incluidos.

## El catálogo y la descripción <!-- #the-catalog-and-describe -->

Dos comandos ayudan a un creador a ver qué puede ir en un mapa y qué hay en uno. Funcionan sin abrir la ventana del juego y escriben su respuesta como JSON:

- `wkbai --author catalog`: todo lo que puede ir en un mapa, leído de los datos del juego y de las bases de datos de texturas cargadas (por eso incluye las unidades y texturas de un mod): todas las unidades, los edificios y los objetos por tipo, con la superficie que ocupan y lo que contienen; todos los grupos de texturas del suelo, con su tipo de terreno, cómo lo cruzan las unidades y qué texturas pueden limitar con él; los cielos, los árboles y los límites de tamaño de un mapa. Las [transiciones generadas](#generated-transitions) se cuentan (`generatedGroups`), pero no aparecen entre los grupos del juego. `--mod <name>` lee un mod; `--mod none`, solo el juego.
- `wkbai --author describe "<map>"`: un mapa en cifras, sea una carpeta o un nivel original: su tamaño, sus alturas y pendientes, su agua, cuánto tiene de cada suelo y sus objetos por tipo y jugador. `--png <file>` también lo dibuja desde arriba.
- `wkbai --author <folder>` construye una carpeta de mapa; su informe, con los avisos y las casillas a las que se refieren, es el archivo `report.json` de su carpeta `build`.

## La comprobación del mapa y las vistas previas <!-- #the-map-check-and-previews -->

`wkbai --author check "<map>"` comprueba un mapa, sea una carpeta o un nivel original, de una sola pasada. De cada problema da el lugar en metros, la gravedad (un error: el mapa no se puede jugar como se pretendía; un aviso: convendría corregirlo; o algo que conviene saber) y una propuesta para corregirlo:

- **Jugadores:** un jugador sin unidades ni edificios, o sin cámara inicial.
- **El terreno:** por qué parte puede andar un campesino, qué cierra el paso en el resto (pendientes, terreno, agua) y las tierras aisladas de la principal. Se avisa si en unas tierras aisladas hay edificios, unidades, oro o piedra, y se propone una rampa para llegar a ellas.
- **Caminos entre las posiciones iniciales:** para cada dos posiciones, su distancia, el camino por tierra, cuánto más largo es y su punto más estrecho. Que no haya camino por tierra entre dos posiciones es un error.
- **Colocación, agua y equilibrio:** como en [las comprobaciones del agua](#the-water-checks) y [las de colocación y equilibrio](#placement-and-fairness-checks), y además el rival por tierra más cercano a cada posición inicial, el terreno alto cerca de cada una, los pasos estrechos y lo simétrico que es el mapa.
- **Costuras:** casillas cuyas imágenes del suelo no encajan, con el suelo que las uniría.

`--out <file>` escribe el informe como JSON; `--png <file>` dibuja los problemas sobre el mapa.

`wkbai --author preview "<map>" --dir <folder>` dibuja el mapa desde arriba en cosa de un segundo: su relieve, por dónde pueden andar las unidades (con los caminos entre las posiciones iniciales y sus puntos más estrechos), su agua, los círculos de equilibrio alrededor de las bases, los problemas y el minimapa. También escribe cámaras situadas sobre el suelo para cada posición inicial, los primeros problemas, cada lado y el agua (sus cascadas, sus lagos y el río cerca del centro), para tomar imágenes dentro del juego. El juego toma esas imágenes sin su interfaz, con tiempo despejado, con los ajustes en Ultra y con las tierras lejanas y todo el mapa a la vista. Con [`hiddenWindow`](../../options/config-file.md#hiddenwindow), el juego toma esas imágenes sin mostrar su ventana.

## Diseñar mapas con un asistente de IA <!-- #designing-maps-with-an-ai-assistant -->

La carpeta `tools\agent` del código fuente tiene un segundo servidor para asistentes de IA como Claude Code, `wkbai_author_mcp.py`, junto al del [control por agentes](../../options/agent-control.md). Con él, un asistente puede diseñar mapas: consultar el catálogo, describir mapas que ya existen, crear una carpeta de mapa, importar un mapa original, leer y cambiar el `map.json` de una carpeta, planear y hacer el terreno ([el terreno a partir de un plan](#the-land-from-a-plan)), poner el agua (lagos, cursos de agua y sus velocidades, mares, cascadas e [indicaciones para las tierras lejanas](#hints-for-the-far-land)) y leer [las comprobaciones del agua](#the-water-checks), fijar las [mareas](tides.md) y leer lo que hace la bajamar de marea viva, fijar el [clima](climate.md) y leer lo que dan la latitud y las casillas del mapa, disponer las [bases](#bases-from-rules) y los [bosques y recursos](#woods-and-resources-from-rules) y leer las [comprobaciones de colocación y equilibrio](#placement-and-fairness-checks), pintar el suelo con reglas ([el suelo a partir de reglas](#the-ground-from-rules)), traer un mapa de alturas o un terreno real ([mapas de alturas y terreno real](#heightmaps-and-real-land)), construirlo, y [comprobarlo y dibujar vistas previas](#the-map-check-and-previews), con imágenes del propio juego. También puede abrir un mapa en el juego y cambiarlo allí: alturas (con rampas para subir los acantilados), suelo, lagos y objetos; comprobarlo, tomar imágenes, deshacer y guardar. Cada cambio es un paso que se puede deshacer en el editor de mapas. Todo eso pasa por el [control por agentes](../../options/agent-control.md#changing-a-map). Antes de usar datos de elevación reales, te dice qué archivos necesita y de dónde vienen, para que decidas si los consigues. El juego que abre funciona con la ventana oculta, a menos que pidas verla. Sus mapas van a una carpeta de trabajo propia o a `saved\Maps`, en tu propia carpeta, para que aparezcan en Escaramuza. Las notas del propio archivo explican cómo configurarlo.

`tools\agent\MAP_AUTHORING.md` es la guía del asistente: qué preguntar sobre el clima y el agua, el orden de los pasos y la regla de que todo arroyo nace en un manantial y corre hasta un lago o el mar. La única excepción es un gran río que llega de más allá del mapa y crece todos los años, como el Nilo, si el clima y la latitud corresponden a un oasis fluvial. `tools\agent\examples` contiene dos mapas resueltos, 3 Player Fallen City y un valle del Nilo, en forma de recetas: los pasos del asistente en orden, con notas sobre cada decisión. `run_recipe.py` reproduce una de esas recetas de principio a fin.

## En multijugador <!-- #in-multiplayer -->

Una carpeta de mapa cuenta como lógica del juego, igual que un nivel: todos los jugadores necesitan la misma copia o la sala dice que la lógica no coincide ([mods en multijugador](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai: el juego original no tiene carpetas de mapa; sus mapas son un mapa `.bcm` y un nivel `.lvl` dentro de sus archivos empaquetados. wkbai sigue leyéndolos, y el editor todavía puede guardarlos ([guardar en el formato original](saving.md#saving-in-the-original-format)).
