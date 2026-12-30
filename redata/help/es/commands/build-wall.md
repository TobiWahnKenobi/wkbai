---
title: Construir un muro
order: 10
translation-of: b79ccfaf240a
---

# Construir un muro

<!-- gen:icon -->
![Construir un muro](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Pone a campesinos o zapadores a trabajar en tus muros sin terminar. Con el botón, buscan el tramo de muro o la puerta en construcción más cercanos y siguen tramo a tramo hasta que no queda ninguno cerca. (El muro en sí lo trazas con su propio botón de construcción, como el de la [empalizada](../buildings/stockade.md)).

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** el tramo de muro, la esquina o la puerta sin terminar más cercanos a menos de 50 m que tengan menos de dos constructores. Vuelven a mirar después de cada tramo, así que puede que pasen antes a uno más cercano.
- **Velocidad:** cada constructor añade una parte fija por segundo. Un constructor termina un tramo de [empalizada](../buildings/stockade.md) o de [cerca de estacas](../buildings/palings.md) en 5 s, uno de [muro fortificado](../buildings/unaligned-wall.md) o de [muro almenado](../buildings/technological-wall.md) en 10 s, uno de [muralla](../buildings/celestial-wall.md) en 15 s y cualquier puerta en 20 s. Dos constructores tardan la mitad.
- **Límites:** como máximo dos constructores por tramo; los demás eligen el siguiente.
- **Coste:** nada más; el muro se paga al colocarlo.
- **Final:** cuando no queda ningún tramo sin terminar a menos de 50 m, la orden acaba y los trabajadores se quedan ociosos.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md), [Zapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

