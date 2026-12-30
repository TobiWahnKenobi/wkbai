---
title: Los campesinos de noche y en invierno
order: 35
translation-of: 45610cde73b3
---

# Los campesinos de noche y en invierno <!-- #peasants-at-night-and-in-winter -->

> **wkbai.** Todo esto es propio de wkbai. El juego original no tiene día, noche ni estaciones. Solo ocurre si lo activa la pestaña *Estaciones y tiempo* de la sala ([la pestaña del tiempo](../ui/frontend/skirmish/weather.md)).

Lo deciden dos opciones:

| Opción | Requiere | Valor en la sala |
|---|---|---|
| **Los campesinos duermen de noche** | día y noche activados | activado |
| **Granjeros en casa en invierno** | estaciones activadas | activado |

## La noche <!-- #night -->

- **Al anochecer** (cuando la luz del día baja de la mitad), cada campesino va al refugio propio más cercano: una casa, una aldea, la casa señorial, un torreón, un castillo o un palacio. No sirven los cimientos ni un edificio por debajo del 10 % de su solidez. Las salidas se reparten a lo largo de medio minuto.
- **De camino y dentro,** el campesino no se puede seleccionar ni recibe órdenes. Los enemigos aún pueden atacarlo por el camino.
- **Los que construyen, reparan o apagan fuegos** y los campesinos que van a alistarse en la milicia terminan primero su tarea y luego entran.
- **Al amanecer** salen y vuelven al trabajo que tenían: el mismo árbol, mina, granja o tienda, o el más cercano de su clase en un radio de 40 m si aquel ya no está.
- **De noche no se recolecta.** Un campesino a cubierto no aporta nada.
- **Se ve en el edificio:** bajo la barra de vida de cada refugio tuyo con campesinos dentro, un distintivo muestra una luna (la noche) o un copo de nieve (el invierno) y cuántos hay. Selecciona el edificio y su panel dirá, por ejemplo, «4 campesinos duermen dentro» o «3 campesinos pasan el invierno dentro». Siguen contando en tus estadísticas.
- **El camino se abrevia.** La ida y la vuelta se aceleran (hasta el doble de velocidad) para que duren como mucho una vigésima parte del día.
- **Sin refugio:** si su jugador no tiene ninguno, el campesino se para donde está hasta que se construya uno.
- **Refugio perdido:** si su edificio baja del 10 % o es destruido, el campesino sale y busca otro refugio (o se va a trabajar, si es de día).
- **Fuego:** cuando arde un refugio, los que duermen en él y los que van de camino acuden a apagar el fuego y después reparan el edificio. Al acabar vuelven a entrar si aún es de noche; si no, vuelven a su trabajo. Nadie entra en un refugio en llamas.
- **La alarma:** de noche o en invierno, un soldado enemigo a menos de 30 m de un refugio despierta a los campesinos que duermen en ese edificio, y solo a esos. Los que iban de camino hacia él se dirigen a otro refugio ([despertados por el enemigo](#woken-by-the-enemy)).
- **Asentamiento eliminado:** cuando se elimina una aldea o una ciudad, los campesinos que duermen en ella pasan a otro de tus asentamientos y van al refugio más cercano, en vez de perderse con ella.

## Despertados por el enemigo <!-- #woken-by-the-enemy -->

Los campesinos a los que despierta un enemigo ante su puerta hacen lo primero que puedan de esta lista:

1. **Apagar un fuego** en uno de tus refugios en un radio de 60 m.
2. **Reparar** un refugio dañado en un radio de 60 m, si hay allí al menos cinco de sus campesinos por cada soldado enemigo que lo ataca.
3. **Huir** al refugio seguro más cercano y seguir durmiendo allí. Un refugio es seguro si no tiene enemigos cerca ni está ardiendo.
4. **Correr** para alejarse del enemigo, si no hay ningún refugio seguro. Vuelven a la cama cuando el enemigo se ha ido.

**De noche no trabajan.** Los campesinos que están despiertos de noche, por un enemigo o por un fuego, se niegan hasta el amanecer a labrar, cortar leña, picar, trabajar en una tienda o levantar edificios nuevos, aunque se lo ordenes. Sí puedes moverlos, hacer que apaguen fuegos y reparen, y llamarlos a la milicia. Los granjeros a los que se despierta en invierno se niegan a trabajar del mismo modo.

## El invierno <!-- #winter -->

- **Los granjeros** entran con el primer anochecer del invierno y salen con el primer amanecer de la primavera. Los demás campesinos siguen con su jornada normal.
- **El suministro continúa.** Un granjero a cubierto sigue contando para tu suministro de comida, reducido en invierno como el de todos los granjeros ([los campos en invierno](seasons-weather.md#fields-in-winter)).
- **Artesanía de invierno.** Cada granjero a cubierto añade un **0,2 %** a la madera y el oro que entregan tus campesinos, con un máximo del **5 %** (25 granjeros). La piedra también se beneficia, como materiales. La comida, no. La barra superior lo muestra, por ejemplo «Artesanía +1,4 %».

## Qué supone para ti <!-- #what-it-means-for-you -->

- Tus ingresos se detienen de noche. Recoge de día lo que la noche no te dará y guarda comida para el invierno.
- Los campos y las minas de una ciudad dormida están vacíos: la noche es buen momento para una incursión, para ti y para tus enemigos. Una incursión contra una sola casa o aldea no despierta al resto de la ciudad, así que ten soldados cerca de tus refugios apartados.
- El recuento de campesinos ociosos no incluye a los que van de camino, están dentro o esperan.

![Unos campesinos vuelven a su aldea al anochecer](shot:mech-peasants-dusk)
