---
title: Apagar el fuego
order: 10
translation-of: 18debb2faf1c
---

# Apagar el fuego

<!-- gen:icon -->
![Apagar el fuego](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Envía a los [campesinos](../units/peasant.md) a apagar un edificio en llamas. Haz clic derecho en un edificio que arda; el cursor muestra el símbolo de apagar.

## Funcionamiento <!-- #how-it-works -->

- **Objetivo:** un edificio en llamas tuyo o de un aliado.
- **El fuego:** empieza siendo pequeño y consume 3 puntos de solidez cada 3 segundos, más o menos. Cada vez puede crecer 1,5, hasta 27; cuanto mejor protegido contra el fuego está el edificio, menos a menudo crece ([fuego](../mechanics/buildings-and-construction.md#fire)).
- **Efecto:** cada cubo de agua que echa un campesino resta 1 a la intensidad del fuego. Cuando llega a cero, el fuego está apagado.
- **Varios campesinos:** sus cubos se suman, así que un fuego grande necesita muchos.
- **Después:** cada campesino que luchaba contra ese fuego pasa al edificio en llamas más cercano, tuyo o de un aliado, que esté a menos de 70 m y tenga menos de dos campesinos trabajando en él. Si ya no arde nada, se ponen a [reparar](repair.md) el edificio dañado tuyo más cercano a menos de 50 m.
- **Límites:** una unidad [poseída](possess.md) no puede recibir la orden.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

## Consejos <!-- #tips -->

- Actúa pronto: un fuego recién nacido solo necesita unos pocos cubos; uno en su apogeo, 27.
