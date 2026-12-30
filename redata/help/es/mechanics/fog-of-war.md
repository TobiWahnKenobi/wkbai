---
title: Niebla de guerra y visión
order: 120
translation-of: b353353108ee
---

# Niebla de guerra y visión <!-- #fog-of-war-and-sight -->

Solo ves lo que ven tus unidades y tus edificios. El resto del mapa está más oscuro, y las unidades enemigas que hay allí quedan ocultas, en el mapa y en el minimapa.

## Lo que queda oculto <!-- #what-is-hidden -->

- **Las unidades enemigas** (y sus flechas y disparos) fuera de tu vista no se muestran.
- **Los edificios enemigos** se muestran solo cuando los has visto, y entonces **tal como los viste por última vez**: un edificio destruido fuera de tu vista sigue en tu mapa hasta que vuelves a mirar. Los edificios neutrales que pertenecen al mapa se muestran siempre.
- **Los árboles** se muestran tal como los viste por última vez (más abajo).
- **El terreno** en sí se dibuja siempre, solo que más oscuro.
- **Las unidades de tus aliados** se muestran siempre, pero no te iluminan el mapa a menos que compartan su visión (más abajo).

## Árboles <!-- #trees -->

Conoces todos los árboles del mapa tal como están al empezar. Después solo ves cambiar un árbol si está a tu vista o a la de un aliado que comparte su visión contigo:

- **Talado, agotado o retirado fuera de tu vista:** se sigue dibujando en pie, en el mapa y en el minimapa, hasta que vuelves a ver su terreno.
- **Nuevo o vuelto a crecer fuera de tu vista:** no se muestra hasta que lo ves.
- Un árbol en la niebla no produce sonido ni efectos al caer.

Así, los leñadores de un enemigo pueden talar un bosque tras la niebla sin que tu mapa lo muestre. Lo que recuerdas de los árboles se conserva en las partidas guardadas. En multijugador, lo que recuerda un invitado se queda en el equipo del invitado y no se guarda.

## Hasta dónde ve una unidad <!-- #how-far-a-unit-sees -->

- Cada tipo tiene un **campo de visión** (un campesino, 7, es decir, 35 m; muchos soldados, más). Se cuenta en casillas de 5 m, en las tres direcciones.
- **Altura.** Cada metro que una unidad está por encima del punto más bajo del mapa añade 0,6 m a su visión. Un explorador en una colina de 50 m de alto ve 30 m más lejos que uno en el valle. Con los edificios ocurre lo mismo.
- **El alcance de los proyectiles es el campo de visión.** Un arquero dispara tan lejos como ve, así que el terreno alto también aumenta su alcance ([combate](combat.md#missiles)).
- **La noche y el tiempo** (propios de wkbai, cuando se activan en la sala) lo acortan lejos de la luz: de noche, a entre 0,40 y 0,70 según la luna y las nubes ([visión nocturna](day-night.md#night-sight)); con niebla, a 0,6; en una ventisca, a la mitad ([la visión con mal tiempo](seasons-weather.md#sight-in-bad-weather)). Con los [tipos de niebla](seasons-weather.md#the-kinds-of-fog) activados en la sala, la niebla más densa deja solo 0,25, y también puede haber niebla en una sola parte del mapa y acortar la visión solo allí.
- Algunos poderes y edificios cambian la visión: la investigación del observatorio, los Actos de Dios *Visiones* e *Infligir ceguera*, y otros que se indican en sus páginas.

## Aliados <!-- #allies -->

- Con **Reconocimiento en equipo** activado en la sala, los aliados ven desde el principio lo que ven los demás aliados.
- Si no, un jugador comparte su visión con sus aliados cuando tiene la investigación [Visión compartida](../upgrades/reconnaissance.md) (en el puesto comercial).

## Revelaciones breves <!-- #brief-reveals -->

Algunos sucesos te muestran al enemigo por un momento, incluso en la niebla:

- una unidad alcanzada por un proyectil ve a quien le disparó durante unos 3 segundos;
- la artillería que te bombardea y el Acto de Dios que un sacerdote lanza contra ti se muestran durante 10 segundos alrededor de quien lo lanza;
- la orden [Espiar a la infantería](../commands/spy-on-infantry.md) de un espía revela las tropas del enemigo durante 10 segundos.

## Ajustes <!-- #settings -->

- **Sin niebla de guerra** (sala) muestra todo el mapa a todos durante toda la partida. Está desactivado de forma predeterminada. La campaña siempre tiene niebla.
- **Cuando la partida termina** para ti (ganada o perdida) mientras otros siguen jugando, la niebla se levanta y lo ves todo. A partir de entonces solo puedes chatear con los demás que miran.
- **Las grabaciones y los espectadores** ven todo el mapa.

![El mismo valle visto por un explorador en una colina y por otro al pie de ella](shot:mech-fog-hill-scout)

> **wkbai.** Las versiones anteriores de wkbai mostraban todos los árboles de la niebla como estaban de verdad. La oscuridad exacta de la niebla del original no se leyó de sus archivos; la de wkbai es una estimación a partir de capturas de pantalla.
