---
title: Crear un mapa de escaramuza
order: 5
translation-of: 90d8be1924fd
---

# Crear un mapa de escaramuza <!-- #make-a-skirmish-map -->

Esta guía te lleva de un mapa vacío a uno que puedes jugar en Escaramuza contra generales IA. Guarda a menudo: **Guardar el mapa** nunca cambia el mapa del que partiste.

## 1. Elige un mapa de partida <!-- #1-choose-a-map-to-start-from -->

El editor no puede añadir ni quitar jugadores, así que tu mapa tendrá los del mapa del que partas. Elige uno con el número de jugadores que quieras.

1. En el menú principal, haz clic en **Editores** y luego en **Editor de mapas**.
2. Elige un mapa. El número entre paréntesis es el de jugadores: «Cuatro picos (2)» tiene dos.
3. Haz clic en **Editar**. El mapa se abre en pausa, con la ventana **Editor de mapas (F8)** a la izquierda.

## 2. Pon nombre a tu mapa <!-- #2-name-your-map -->

En la parte inferior de la ventana, escribe un nombre en **Nombre del mapa**. Empieza por el número de jugadores y la palabra inglesa «Player», por ejemplo **2 Player Green Vale**. Así, Escaramuza le da dos posiciones iniciales ([por qué](saving.md#name-it-for-skirmish)).

## 3. Despeja el terreno <!-- #3-clear-the-land -->

Puedes construir sobre el mapa tal como está o empezar con un suelo vacío:

- **Del mismo tamaño:** haz clic en **Nuevo mapa vacío…** y luego en **Vaciar el mapa**. El suelo queda llano y desnudo, y desaparecen todos los objetos menos los jugadores.
- **De otro tamaño:** haz clic en **Nuevo mapa de otro tamaño…**, indica **Ancho** y **Alto** en casillas (128 casillas son 640 m) y luego haz clic en **Crear**. El mapa nuevo se abre en el editor.

Las cámaras iniciales de los jugadores, donde empieza la vista de cada uno, se quedan donde están. Antes de despejar el mapa, anota dónde está la ciudad de cada jugador para construir las nuevas en los mismos sitios (consulta [el paso 7](#7-set-up-the-start-positions)).

## 4. Da forma al terreno <!-- #4-shape-the-land -->

Haz clic en **Terreno**.

1. Elige **Subir** y pon **Radio (m)** en unos 40 e **Intensidad** en unos 20.
2. Mantén pulsado el botón izquierdo del ratón y muévete por el suelo para levantar colinas. Suelta y vuelve a empezar: cada trazo es un paso que puedes deshacer (**Ctrl+Z**).
3. Usa **Bajar** para los valles y para las hondonadas que llenarán los lagos.
4. Usa **Suavizar** para redondear las colinas y **Allanar** para nivelar el suelo donde irán las ciudades. Allanar mantiene la altura del punto donde empezó el trazo.

Deja cada zona inicial amplia y llana: una ciudad necesita espacio. Haz pendientes suaves por donde deban pasar los ejércitos. Consulta [Terreno](terrain.md).

## 5. Añade agua <!-- #5-add-water -->

Haz clic en **Agua** y luego en **Añadir un lago**.

1. Ajusta **Profundidad (m)**: con 2 o 3 m tienes un estanque; con más, un lago profundo.
2. Haz clic en el fondo de una hondonada. El agua la llena hasta esa altura sobre el suelo de ese punto.
3. ¿Demasiada agua? Pulsa **Ctrl+Z** y haz clic más arriba o con menos profundidad. En suelo llano, incluso 1 m de agua llega lejos.
4. **Quitar un lago** y un clic en el agua hacen desaparecer un lago.

Para ríos con corriente, olas de mar y cascadas, consulta [Agua](water.md).

## 6. Pinta el suelo <!-- #6-paint-the-ground -->

Haz clic en **Texturas**.

1. Elige un **Grupo** (por ejemplo, uno de hierba) y una textura de la lista.
2. Marca **Giro al azar** para que las casillas no repitan un mismo dibujo.
3. Mantén pulsado el botón izquierdo del ratón y pinta. **Radio (m)** fija el tamaño del pincel.
4. Pinta roca o montaña en las pendientes fuertes, arena en las orillas y un grupo de transición (dos nombres unidos por «-») a lo largo de cada límite.

El suelo de montaña y de agua cierra el paso a las unidades terrestres: úsalo para crear barreras y pasos. Consulta [Texturas](textures.md).

## 7. Prepara las posiciones iniciales <!-- #7-set-up-the-start-positions -->

Una posición inicial es un jugador del tipo **Human Player** (jugador humano) con una ciudad con la que empezar. Cada uno necesita al menos una casa señorial y unos cuantos campesinos.

1. Haz clic en **Objetos** y luego en **Colocar**.
2. **Clase:** Edificios. **Jugador:** el primero («1027 Human Player»; los números varían). **Filtro:** escribe «manor». Haz clic en **Manor** (casa señorial) en la lista.
3. Haz clic en el suelo donde vaya a estar la ciudad de ese jugador.
4. **Clase:** Personajes, **Filtro:** «peasant»; haz clic en **Peasant** (campesino) y luego varias veces junto a la casa señorial: un campesino por clic.
5. Repítelo con cada Human Player, con los mismos edificios y unidades, para que el comienzo sea justo.

**Las cámaras iniciales:** el editor no puede mover la cámara inicial de un jugador, el lugar donde empieza su vista. Se queda donde la tenía el mapa del que partiste (en un mapa nuevo de otro tamaño, se mueve al interior si quedaba fuera). Por eso, construye la ciudad de cada jugador donde estaba la suya en ese mapa. Para comprobarlo, usa **Guardar y jugar**: tu vista empieza en la cámara del primer jugador.

Para mover un edificio o una unidad que hayas colocado, elige **Seleccionar, mover, girar**, haz clic en el objeto, pulsa **G**, mueve el ratón y haz clic. Solo puedes seleccionar lo que pertenece a tu propio jugador, a menos que actives el **Modo desarrollador** ([Objetos](objects.md#select-move-turn)).

## 8. Añade árboles, piedra y oro <!-- #8-add-trees-stone-and-gold -->

Sin salir de **Objetos** y **Colocar**:

1. **Clase:** Contenedores (árboles…).
2. **Filtro:** «tree» para los árboles, «stone» para los afloramientos de piedra y «gold» para los de oro.
3. Haz clic en el suelo para poner cada uno. Un bosque son muchos árboles muy juntos.
4. Da lo mismo a cada posición inicial: un bosque cerca, y piedra y oro a poca distancia a pie.

Como propietario (**Jugador**), usa el que tenían los árboles en el mapa del que partiste ([Objetos](objects.md#player)).

Ten en cuenta que, en Escaramuza, el ajuste **Recursos al azar** (en Medio si no lo cambias) sustituye los afloramientos de piedra y oro del mapa por otros nuevos. Ponlo en Desactivado para jugar con los tuyos ([pestaña Ajustes](../frontend/skirmish/settings.md#randomise-resource)).

## 9. Configura los jugadores <!-- #9-set-the-players -->

Haz clic en **Jugadores**. Para cada uno, fija la **Comida**, los **Materiales**, el **Oro** y la **Piedra** con los que empieza, y si es **Aliado**, **Neutral** o **Enemigo** respecto a cada uno de los demás. En una escaramuza mandan los ajustes y equipos de la sala, así que los valores predeterminados sirven para la mayoría de los mapas. Consulta [Jugadores](players.md).

## 10. Comprueba y guarda <!-- #10-check-and-save -->

1. Haz clic en **Comprobar**. Corrige lo que aparezca en naranja: un jugador sin unidades ni edificios, o una posición inicial a la que no se puede llegar por tierra. «Ningún problema» significa que todo está bien.
2. Haz clic en **Guardar el mapa**. El mensaje dice «Guardado: Maps\2 Player Green Vale.wkbai (en Escaramuza)».
3. Haz clic en **Guardar y jugar** para probarlo enseguida.

## 11. Juégalo en Escaramuza <!-- #11-play-it-in-skirmish -->

1. Sal de la partida y vuelve al menú principal.
2. Haz clic en **Escaramuza**. Con el filtro de jugadores en **Todos**, tu mapa está al final de la lista como «2 Player Green Vale».
3. Elígelo, configura los jugadores y los ajustes, y haz clic en **Empezar**.

Para volver a cambiarlo: menú principal, **Editores**, **Editor de mapas**, tu mapa, **Editar**. Guárdalo con el mismo nombre para actualizarlo.

## 12. Compártelo <!-- #12-share-it -->

- **Con jugadores de wkbai:** envíales la carpeta de tu mapa, `2 Player Green Vale.wkbai` ([compartir un mapa](saving.md#sharing-a-map)).
- **Con jugadores del juego original:** usa [Exportar para el original](saving.md#export-for-the-original).
