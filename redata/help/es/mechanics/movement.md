---
title: Movimiento y terreno
order: 100
translation-of: 6f06e8c52702
---

# Movimiento y terreno <!-- #movement-and-terrain -->

## La velocidad y el suelo <!-- #speed-and-ground -->

Cada tipo de unidad tiene una velocidad básica (un campesino camina a 4; casi toda la caballería es mucho más rápida). El suelo que pisa la modifica:

| Suelo | A pie | A caballo |
|---|---|---|
| Adoquines (caminos, calles) | ×1,65 | ×1,65 |
| Hierba de cualquier tipo | ×1 | ×1 |
| Colinas, hierba rocosa, hierba con bosque | ×0,85 | ×0,8 |
| Arena | ×0,8 | ×0,8 |
| Nieve, tierra, bosque, vado | ×0,75 | ×0,7 a ×0,75 |
| Orilla | ×0,7 | ×0,75 |
| Hierba con agua | ×0,6 | ×0,5 |
| Roca, montañas | ×0,5 | ×0,5 |
| Pantano | ×0,5 | ×0,45 |

- **Las pendientes no frenan a nadie.** Aun así, conviene estar en alto: consulta [el combate](combat.md#hand-to-hand-damage) y [el campo de visión](fog-of-war.md#how-far-a-unit-sees).
- **Una marcha se compone de tramos.** La velocidad se fija al empezar cada tramo, así que una unidad que deja el camino conserva su paso durante unos metros de hierba.
- **La caballería que carga** acelera al acercarse a su objetivo ([combate](combat.md#hand-to-hand-damage)).
- **Las formaciones** llevan su propio paso ([formaciones](formations.md#bonuses)).

## Por dónde pueden ir las unidades <!-- #where-units-can-go -->

- **Tipos de suelo.** Cada tipo de unidad tiene una lista de los terrenos que puede cruzar. Las unidades terrestres no entran en aguas profundas, costas ni lechos de río; las máquinas de asedio y los carros tampoco entran en bosque ni roca. Los barcos solo navegan.
- **Pendiente.** La mayoría de las unidades sube cuestas de hasta 45°. Las máquinas pesadas (el ariete, la bombarda, el gusano de la muerte), solo de 30°. En los mapas propios de wkbai se puede andar por la mitad llana de una casilla de acantilado ([acantilados en diagonal](../ui/editor/map-format.md#cliffs-across-the-diagonal)).
- **Agua.** Las unidades terrestres vadean las aguas poco profundas. El Arcángel, Abadón y los elementales grandes las cruzan a cualquier profundidad. Con las [corrientes de los ríos](water-and-currents.md) de wkbai activadas, el agua en movimiento empuja y daña a las unidades que están en ella, y estas nadan hasta la orilla.
- **Los edificios y los muros** cortan el paso; una puerta fortificada abierta deja pasar a las unidades. Las unidades no se estorban entre sí: se atraviesan al andar y se reparten al detenerse.

## Rutas <!-- #paths -->

- Haz clic derecho en un destino: la unidad busca una ruta que rodee los obstáculos. Si no se puede llegar al lugar, se acerca todo lo posible.
- Los grupos se reparten alrededor del destino en vez de amontonarse en un punto.
- **Puntos de paso:** Mayús + clic derecho añade un punto de paso al final; Ctrl + clic derecho lo pone el primero ([controles](../controls/index.md)).

![Una columna marcha por un camino adoquinado junto a un bosque](shot:mech-movement-road)

> **wkbai.** En esta versión de wkbai todavía no se aplican las listas de terrenos ni los límites de pendiente de cada tipo: todas las unidades terrestres siguen las mismas reglas y suben hasta 45°, las máquinas de asedio y los carros pueden entrar en bosque y roca, y el agua de más de 1,5 m detiene a todos menos a los barcos (también al Arcángel, a Abadón y a los elementales). Se está trabajando para igualarlo al original.

> **wkbai.** Las rutas se calculan en varios hilos y mucho más deprisa que en el original, así que las partidas grandes siguen siendo fluidas. Con las estaciones de wkbai activadas, el suelo mojado o nevado frena aún más a todos, y se puede andar sobre los ríos helados ([estaciones y tiempo](seasons-weather.md#effects-on-play)). Con las corrientes de los ríos activadas, las rutas evitan el agua que arrastraría o dañaría a la unidad ([corrientes de los ríos y natación](water-and-currents.md#paths-and-the-ai)).
