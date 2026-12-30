---
title: Diplomacia
order: 150
translation-of: 7bd4f3d975d9
---

# Diplomacia <!-- #diplomacy -->

## Las tres relaciones <!-- #the-three-relations -->

Entre dos jugadores cualesquiera hay una relación, la misma en ambos sentidos:

| Relación | Qué significa |
|---|---|
| **Aliado** | Las unidades de ambos nunca se atacan y pueden protegerse entre sí. Ves las unidades de los aliados incluso en la niebla. Las iglesias, los molinos de viento y otros edificios aliados sirven también a tus campesinos. |
| **Neutral** (en paz) | Las unidades se dejan tranquilas, pero no se comparte nada. |
| **Enemigo** | Las unidades luchan en cuanto se ven. Todos los jugadores empiezan siendo enemigos de todos, salvo que los equipos digan otra cosa. |

## Cambiar las relaciones <!-- #changing-relations -->

Lo elegido en la sala decide si las relaciones pueden cambiar durante la partida ([los ajustes de la sala](../ui/frontend/skirmish/settings.md)):

- **Permitir diplomacia activado, sin equipos:** cada jugador puede cambiar sus relaciones.
- **Con equipos elegidos:** los compañeros de equipo son aliados y todos los demás, enemigos, durante toda la partida.
- **Ninguna de las dos cosas:** todos son enemigos de todos durante toda la partida.

Cuando se permiten los cambios:

- **Una relación peor la fijas tú al instante:** declara la guerra a un aliado o a un neutral, o pon fin a una alianza.
- **Una mejor es una oferta.** El otro jugador la ve y puede aceptarla; si la acepta, pasa a ser la relación de ambos. Las ofertas no caducan. Una oferta se retira cuando la cancelas o fijas una relación peor.
- **No existe la rendición**.

## Las ventanas <!-- #the-windows -->

La barra superior tiene tres botones ([las ventanas de diplomacia](../ui/hud/diplomacy-window.md)):

- **Diplomacia:** tu relación con cada jugador y las ofertas que puedes hacer, aceptar o cancelar. Solo está iluminado cuando se permiten los cambios.
- **Diplomacia mundial:** las relaciones de todos con todos. Necesita una [taberna](../buildings/tavern-wood.md).
- **Tributos:** da comida, materiales u oro a otro jugador. Necesita un [puesto comercial](../buildings/trading-post.md), y que se permita la diplomacia o se hayan elegido equipos.

## Tributos <!-- #tributes -->

- Elige las cantidades por jugador y recurso: un clic añade 10; Mayús+clic, 50; un clic derecho quita 10. No puedes dar más de lo que tienes.
- **Enviar** lo entrega todo de una vez, directamente en sus reservas. El jugador recibe un aviso.
- Los generales IA pueden pedirte tributo, a veces con una amenaza.

## Los generales IA y la diplomacia <!-- #ai-generals-and-diplomacy -->

- Los generales IA hacen y responden ofertas entre ellos y contigo según su personalidad: unos aduladores, otros directos, otros arrogantes. Sus mensajes aparecen en una ventana con su retrato.
- Los valores del editor (codicia, traición, orgullo, amabilidad, locuacidad) determinan cómo se comportan ([jugadores IA](ai-opponents.md)).

![La ventana Diplomacia con una alianza ofrecida por un general IA](shot:mech-diplomacy-offer)

> **wkbai.** Las tres ventanas, las ofertas, los tributos y los mensajes de la IA funcionan como en el original. wkbai muestra un aviso a la otra parte cada vez que un script cambia una relación; el original solo actualizaba su ventana.
