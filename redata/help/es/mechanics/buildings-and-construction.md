---
title: Edificios y construcción
order: 50
translation-of: 59bd1e56ecc8
---

# Edificios y construcción <!-- #buildings-and-construction -->

## Colocar un edificio <!-- #placing-a-building -->

Elige un edificio en los menús de edificios militares, de alineamiento o económicos de la barra superior (o con los botones de construcción de un campesino) y muévelo sobre el terreno. Sus casillas se ven en verde donde puede levantarse y en rojo donde no; un recuadro rojo bajo el cursor dice por qué. `[` y `]` (las dos teclas a la derecha de la P) lo giran un cuarto de vuelta antes de colocarlo.

- **El coste se paga al colocar los cimientos.** Un edificio con el botón gris está a la espera de recursos; un botón atenuado indica el edificio o la investigación que le falta ([alineamiento](alignment.md), [entrenamiento e investigación](upgrades-and-research.md)).
- **Los edificios urbanos** (cuartel, iglesia, tiendas y similares) deben unirse a tu **ciudad**: su contorno tiene que entrar en el área de la ciudad o tocar sus murallas. La ciudad empieza siendo el terreno de tu casa señorial y crece con cada edificio urbano, así que una larga calle de edificios puede llegar lejos de la casa señorial.
- **Las murallas crecen solas.** Cada nuevo edificio urbano empuja hacia fuera la empalizada que rodea la ciudad; los tramos antiguos que quedan dentro desaparecen. No se puede construir encima de una puerta fortificada.
- **Una puerta fortificada se coloca en una muralla.** Apunta con ella a un tramo recto de tu propia muralla: se orienta con ella y ocupa el lugar de los tramos que tiene debajo ([colocar edificios](../controls/building-placement.md#a-gatehouse-in-a-wall)).
- **Una [aldea](../buildings/village-wood.md)** funda su propia población: debe quedar apartada de cualquier ciudad.
- **Las granjas y otros edificios rurales** se levantan fuera de las murallas; una ciudad no puede crecer alrededor de uno.
- El terreno bajo un edificio nuevo se allana.

## Construirlo <!-- #building-it -->

- Los campesinos con la orden [Construir](../commands/build.md) levantan los cimientos paso a paso. Cada golpe añade una parte fija de su solidez, así que dos constructores terminan el doble de rápido.
- El armazón de los cimientos crece con la obra; cuando alcanza la solidez completa, se convierte en el edificio terminado y puede cumplir su función.
- Algunos edificios desbloquean otros solo cuando están terminados; otros, ya al colocar sus cimientos ([alineamiento](alignment.md)).

## Solidez, daños y reparación <!-- #strength-damage-and-repair -->

La salud de un edificio es su **integridad estructural** (la barra que tiene encima, y su panel).

- **Su aspecto:** por encima del 75 %, intacto; por encima del 33 %, dañado; por debajo, en ruinas.
- **Quién puede dañarlo:** los soldados corrientes apenas arañan un edificio (0,1 por golpe). El trabajo lo hacen las máquinas de asedio, los zapadores y el fuego ([asedio](siege.md)).
- **[Reparar](../commands/repair.md):** los campesinos reparan un paso por segundo. Reparar un edificio desde cero hasta el máximo cuesta **la mitad de su precio**; cada paso cuesta su parte. Si faltan recursos, esperan y vuelven a intentarlo cada 3 segundos.
- **Destruido:** un edificio que llega a 0 se derrumba y deja unas ruinas que no son de nadie.
- **Derribar los tuyos:** un edificio que eliminas devuelve la mitad de su precio de reparación, según la solidez que le quedaba; unos cimientos devuelven lo que se pagó por ellos.

## Fuego <!-- #fire -->

- Las flechas incendiarias, el fuego griego, los cohetes, los incendios que provocan los espías y los rayos prenden fuego a los edificios.
- Un edificio en llamas pierde solidez sin parar, y el fuego crece. Puede saltar a otros edificios a menos de 25 m. Las murallas no arden.
- Un fuego no se apaga solo: consume el edificio, a menos que los campesinos lo apaguen. Cuanto mejor es la protección contra el fuego del edificio, menos veces lo prende una flecha incendiaria.
- **Con las estaciones de wkbai activadas**, la lluvia apaga por sí sola los edificios en llamas (unos 2,5 minutos de lluvia, un minuto si es fuerte), y la nieve en un tejado hace que el fuego arda con menos fuerza y se propague menos a ese edificio ([lluvia y nieve sobre edificios en llamas](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- Los campesinos con la orden [Apagar el fuego](../commands/extinguish.md) lo extinguen. Tu minimapa marca los edificios en llamas con un círculo naranja.

## Guarniciones <!-- #garrisons -->

Las unidades pueden [guarnecer](../commands/garrison.md) algunos edificios. Las tropas de tiro disparan desde dentro. En la casa señorial y sus etapas posteriores (torreón, castillo, palacio) solo entran campesinos, mediante [Refugio (tocar la campana)](../commands/ring-bell.md), y el barón Artos; tus soldados van a fuertes, torres e iglesias. La página de cada edificio dice quién cabe y cómo dispara.

| Edificio | Plazas |
|---|---|
| Casa señorial, torreón, castillo, palacio | 50 |
| Iglesia | 20 |
| Fortaleza santa | 20 |
| Fuerte | 10 |
| Torre de vigilancia, torres | 5 |

- Un fuerte dispara solo mientras hay alguien dentro.
- Cuando un edificio baja del **10 %** de su solidez o es destruido, todos los que están dentro salen corriendo entre 10 y 20 m. Nadie de dentro muere con él.

## Captura <!-- #capture -->

En el juego tal como se publicó solo se pueden capturar las banderas del modo Valhalla: lleva una unidad junto a una (a menos de 5 m) con [Capturar](../commands/capture.md) ([victoria y derrota](victory-conditions.md#valhalla-mode)). Por lo demás, los edificios solo cambian de manos mediante scripts en un nivel de campaña.

![Una ciudad que crece: un edificio nuevo colocado al final de una calle y la empalizada que se desplaza hacia fuera](shot:mech-city-placement)

> **wkbai.** La regla de la ciudad del original se sigue al pie de la letra: una esquina dentro de la ciudad cuenta el doble. wkbai muestra el motivo del rechazo en el recuadro rojo del original. Los rayos de las tormentas de wkbai apenas arañan un edificio (un 6 % de su solidez), pero le prenden fuego.
