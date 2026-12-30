---
title: Texturas
order: 20
translation-of: 432ee4d9daa5
---

# Texturas <!-- #textures -->

El modo **Texturas** pinta las imágenes del suelo. El mapa es una cuadrícula de casillas de 5 m de lado, y cada una muestra una textura: hierba, tierra, roca, arena, nieve, el lecho de un río o una transición entre dos de ellas.

Elige un grupo y una textura, mantén pulsado el botón izquierdo del ratón sobre el suelo y mueve el ratón. Todas las casillas cuyo centro quede dentro del pincel reciben la textura.

## Grupo <!-- #group -->

Las texturas del mapa están en grupos, ordenados por nombre.

- **Materiales:** un solo tipo de suelo, como `GRASS1`, `SAND1`, `SNOW3` o `MOUNTAIN1`.
- **Transiciones:** el encuentro de dos materiales, como `CLIFF1-SAND1` o `GRASS1-SNOW4`. Píntalas a lo largo del límite entre dos materiales para que uno se funda con el otro en lugar de formar un borde recto y duro.

Los grupos son los del conjunto de texturas que usa el mapa, así que pueden variar de un mapa a otro.

## La lista de texturas <!-- #the-texture-list -->

Las texturas del grupo elegido: de cada una, su número, su archivo de imagen y, entre paréntesis, su posición en esa imagen. Haz clic en una para pintar con ella. Las texturas de un material son variantes del mismo suelo; si las mezclas, se nota menos la repetición.

## Radio (m) <!-- #radius-m -->

El tamaño del pincel: de 2,5 a 60 metros. Con 2,5 m pinta una sola casilla.

## Giro al azar <!-- #random-turn -->

Da a cada casilla su propio giro en cuartos de vuelta. Así, un campo de una sola textura parece menos un dibujo repetido. Si vuelves a pintar las mismas casillas, conservan su giro.

## Giro <!-- #turn -->

Con **Giro al azar** desactivado: los cuartos de vuelta que recibe cada casilla pintada, de 0 a 3 («1 x 90» es un cuarto de vuelta). Gira las casillas de transición hasta que sus bordes encajen con los de las vecinas.

## Voltear x y Voltear z <!-- #flip-x-and-flip-z -->

Reflejan las casillas pintadas de izquierda a derecha (**Voltear x**) o de arriba abajo (**Voltear z**). Junto con los giros, permiten todas las posiciones posibles de una casilla de transición.

## El suelo decide quién puede pasar <!-- #the-ground-decides-who-can-walk-there -->

Cada grupo de texturas pertenece a un tipo de terreno, y el tipo de terreno decide quién puede estar en él. Las unidades terrestres no pueden estar en suelo de los tipos **Coastline** (costa), **Desert Mountain** (montaña desértica), **Desert Rock** (roca desértica), **Grass 'n' Water** (hierba y agua), **Mountains** (montañas), **River Bed** (lecho de río) ni **Water** (agua). Por eso, al pintar también diseñas el nivel:

- una franja de suelo de montaña es una barrera que ningún ejército puede cruzar;
- un hueco en ella es un paso por el que un ejército tiene que pasar.

Después de pintar, usa [Comprobar](saving.md#check): te dice si no se puede llegar por tierra a algún jugador.

El suelo también importa para las granjas: una granja es fértil, normal o yerma según el suelo en el que se construya ([recursos](../../mechanics/resources.md#farms-and-the-ground)).

> wkbai: el editor pinta lo que eliges. No comprueba que las casillas vecinas encajen, así que mira los límites de cerca.
