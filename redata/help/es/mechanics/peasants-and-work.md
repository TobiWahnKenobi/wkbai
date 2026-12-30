---
title: Los campesinos y su trabajo
order: 20
translation-of: 945875f645de
---

# Los campesinos y su trabajo <!-- #peasants-and-their-work -->

Los [campesinos](../units/peasant.md) hacen todo el trabajo de tu ciudad. Un campesino cuesta 50 de comida y no come nada, así que lo único que limita cuántos tienes es tu límite de población.

## Dar trabajo <!-- #giving-work -->

Selecciona campesinos y haz clic derecho en aquello en lo que deban trabajar. El cursor indica la tarea:

| Clic derecho en | Tarea | Qué hacen |
|---|---|---|
| una granja | [Granja](../commands/farm.md) | labran el campo y llevan la comida a casa |
| un árbol | [Recoger materiales](../commands/chop-tree.md) | cortan leña y pasan al siguiente árbol cercano |
| un yacimiento de piedra | [Extraer piedra](../commands/mine.md) | pican piedra (cada piedra = 2 materiales) |
| un yacimiento de oro | [Extraer oro](../commands/mine-gold.md) | sacan oro |
| una tienda | [Comerciar en la tienda](../commands/shop.md) | convierten materiales en oro ([recursos](resources.md#gold)) |
| unos cimientos | [Construir](../commands/build.md) | levantan el edificio |
| un edificio dañado | [Reparar](../commands/repair.md) | lo reparan, pagando un coste |
| un edificio en llamas | [Apagar el fuego](../commands/extinguish.md) | apagan el fuego |
| un saco | [Recoger el saco de recursos](../commands/peasant-pick-up-sack.md) | llevan su contenido a casa |

- **Un granjero por granja.** Si envías a un segundo campesino a una granja ocupada, busca una libre.
- **Después de construir,** el campesino pasa a los siguientes cimientos sin terminar en un radio de 50 m; el que ha construido un aserradero se va a talar el árbol más cercano.
- **Los campesinos nuevos** van al punto de reunión del edificio. Si lo pones en un árbol, una granja o una mina, empiezan a trabajar allí enseguida.
- **Los campesinos ociosos** se quedan de pie, adormilados. Su número y un botón que los selecciona están en el panel de actividad de los campesinos, encima del minimapa ([actividad de los campesinos](../ui/hud/peasant-activity.md)).

## A qué ritmo trabajan <!-- #how-fast-they-work -->

- Cada golpe de hacha, pico o azada añade 1 a la carga (en el caso de un granjero, de 0,5 a 1,5 según el suelo de la granja; consulta [las granjas y el suelo](resources.md#farms-and-the-ground)).
- La carga está completa con **10**. Entonces el campesino va a entregarla y vuelve. Lo que más se nota es que el camino sea corto: construye una [aldea](../buildings/village-wood.md) o un [almacén](../buildings/warehouse-stone.md) cerca del trabajo.
- Un [molino de viento](../buildings/windmill.md) o un [aserradero](../buildings/sawmill.md) a menos de 40 m del camino a casa duplica la carga del granjero o del leñador (×2,5 después de la investigación avanzada).

## La iglesia y el árbol de mayo <!-- #church-and-maypole -->

Cada séptima entrega hay un día de descanso. Al volver de ella, el campesino visita un lugar de culto tuyo o de un aliado en un radio de 50 m, si lo hay:

- **[Iglesia](../buildings/church-stone.md):** reza, y después lleva **12** en vez de 10. Cuanto más se reza en una iglesia ([Rezar](../commands/pray-at-church.md)), mayor es su piedad, y eso suma hasta 3 más.
- **[Árbol de mayo](../buildings/maypole.md):** baila, y después labra a **1,5 veces** el ritmo normal, pero lleva los 10 de siempre.

La ventaja dura hasta el siguiente día de descanso, cuando otra visita la renueva; el campesino que entonces no encuentra un lugar de culto vuelve al ritmo normal. Cuenta la última visita: quien reza después de bailar pierde la ventaja del baile, y al revés.

## Peligros <!-- #danger -->

- **Pánico.** Un campesino que recibe un golpe sin estar luchando se aleja corriendo unos 15 m del atacante y vuelve al trabajo a los 5 segundos más o menos.
- **Defenderse.** Los campesinos pueden atacar, pero con poca fuerza (5 de daño por golpe, 80 puntos de vida).
- **Milicia.** [Reclutar campesinos en la milicia](../commands/convert-to-militia.md) los convierte en [milicia](../units/militia.md) para un combate, y después vuelven a ser campesinos. Una residencia puede llamar a todos tus campesinos a la vez ([Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md)).
- **Refugio.** Los campesinos pueden [guarnecer](../commands/garrison.md) tu casa señorial, torreón, castillo o palacio (50 plazas).

![Campesinos que labran, talan y acarrean, con el panel de actividad abierto](shot:mech-peasants-at-work)

> **wkbai.** Con el día y la noche o las estaciones de wkbai activados, los campesinos pueden dormir a cubierto de noche y los granjeros pasan el invierno dentro: consulta [los campesinos de noche y en invierno](peasant-lodging.md).
