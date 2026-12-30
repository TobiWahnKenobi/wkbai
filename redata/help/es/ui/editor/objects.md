---
title: Objetos
order: 40
translation-of: 731d3806e827
---

# Objetos <!-- #objects -->

El modo **Objetos** pone cosas en el mapa: edificios, unidades, árboles, afloramientos de piedra y oro, decorados y marcadores. Tiene dos herramientas: **Colocar** y **Seleccionar, mover, girar**.

![El modo Objetos, colocando una casa señorial](shot:editor-objects)

## Colocar <!-- #place -->

Elige qué quieres colocar y de quién será, y haz clic en el suelo. Cada clic coloca uno.

### Clase <!-- #class -->

El tipo de objeto:

- **Edificios:** casas señoriales, casas, cuarteles, murallas, torres… Se colocan terminados, no en construcción.
- **Personajes:** campesinos, soldados, barcos, animales.
- **Contenedores (árboles…):** cosas que contienen recursos: árboles y afloramientos de piedra y oro.
- **Decorados:** elementos del paisaje.
- **Marcadores:** marcas en el mapa que usan la IA y los scripts del juego.

### Jugador <!-- #player -->

El propietario del objeto nuevo. Aparecen todos los jugadores del mapa, también el jugador neutral.

- **Las unidades y los edificios iniciales** pertenecen al jugador que empieza con ellos.
- **Los animales** pertenecen al jugador neutral en los mapas del propio juego.
- **Árboles y afloramientos:** para ver de quién son en el mapa del que partiste, selecciona uno con el modo desarrollador activado ([más abajo](#select-move-turn)) y mira su **Propietario**.

### Orientación <!-- #facing -->

Hacia dónde mira el objeto nuevo, de -180° a 180°. Después de colocarlo, usa **R** y **Mayús+R** para girarlo más ([Girar](#turning)).

### Filtro <!-- #filter -->

Escribe parte de un nombre para acortar la lista. Los nombres están en inglés: «manor», «peasant», «tree», «gold», «stone». No importan las mayúsculas y minúsculas.

### La lista de tipos <!-- #the-type-list -->

Todos los tipos de objeto de la clase elegida que hay en los datos del juego, con el nombre que tienen en ellos. Haz clic en uno; sigue elegido hasta que elijas otro.

## Seleccionar, mover, girar <!-- #select-move-turn -->

Selecciona objetos como en el juego: haz clic en uno o arrastra un recuadro. «Seleccionados: 3» te dice cuántos son. Luego usa los botones o las teclas que siguen.

**Lo que puedes seleccionar:** como en el juego, solo tus propias unidades y edificios, es decir, los del jugador que eres en el editor. Para seleccionar los objetos de cualquiera, incluidos los árboles y los afloramientos, abre el depurador (**F2**) y marca **Modo desarrollador** en su ventana *Depuración de la interfaz del cliente* ([herramientas de desarrollo](../../controls/developer-tools.md#debugger-f2)).

### Mover (G) <!-- #move-g -->

La selección sigue al ratón y cada objeto mantiene su sitio en el grupo. Un clic izquierdo la deja ahí; un clic derecho la devuelve adonde estaba.

### Girar <!-- #turning -->

- **Girar +15 (R)** y **Girar -15 (Mayús+R)** giran 15° cada objeto seleccionado sobre su propio centro.
- **Girar +90** y **Girar -90** lo giran un cuarto de vuelta.

La superficie que ocupa un edificio gira con él.

### Eliminar (Supr) <!-- #remove-delete -->

Elimina del mapa los objetos seleccionados. **Supr** hace lo mismo en cualquier modo. Al deshacer vuelven con su tipo, propietario, posición y orientación; sus propiedades y órdenes no se conservan.

## Propiedades del objeto <!-- #properties -->

Si hay exactamente un objeto seleccionado, sus datos aparecen debajo de los botones: su número y su tipo, y después:

### Nombre <!-- #name -->

El nombre propio del objeto. La mayoría no tiene.

### Propietario <!-- #owner -->

El jugador al que pertenece. Elige otro para cedérselo: un edificio entregado a otro jugador es suyo desde el principio.

### Propiedades <!-- #items -->

Los valores del objeto, como la madera de un árbol o el oro de un afloramiento. Cada una tiene un campo con su valor; **x** la elimina.

- **Filtro de propiedades** acorta la lista de **Nueva propiedad**.
- **Nueva propiedad** y **Añadir** dan al objeto una propiedad de la lista de los datos del juego, con el valor 1. Cambia el valor después.

Cada cambio se aplica al momento. El cambio de un campo se convierte en un paso que puedes deshacer cuando sales del campo.

## Consejos <!-- #tips -->

- **Una posición inicial** es la casa señorial de un jugador y unos cuantos campesinos. Consulta [las posiciones iniciales](make-a-map.md#7-set-up-the-start-positions).
- **Recursos:** pon árboles cerca de cada posición inicial para la madera, y afloramientos de piedra y oro a su alcance. Ten en cuenta que el ajuste [Recursos al azar](../frontend/skirmish/settings.md#randomise-resource) de la sala (Medio de forma predeterminada) quita los afloramientos de piedra y oro del mapa y reparte otros nuevos. Solo Desactivado conserva los tuyos. Los árboles nunca cambian. Consulta [los recursos](../../mechanics/resources.md).
- **Mapas justos:** da a todas las posiciones iniciales los mismos recursos a las mismas distancias.
