---
title: Seleccionar
order: 30
translation-of: f289b9a1ba96
---

# Seleccionar <!-- #selecting -->

Lo que seleccionas recibe tus órdenes. Su [panel de selección](../ui/hud/selection-panel.md) y sus [botones de órdenes](../ui/hud/command-panel.md) aparecen abajo a la izquierda.

## Con un clic <!-- #clicking -->

- **Clic** en una unidad o un edificio tuyos: queda seleccionado solo eso.
- **Mayús + clic:** lo añade a la selección. (Con algo que ya está seleccionado, lo mantiene.)
- **Clic en el suelo:** ya no queda nada seleccionado.
- Al apuntar a algo que no puedes seleccionar (un enemigo, un árbol), también aparece en el panel de selección, siempre que no haya nada seleccionado.

## Todos los de un tipo <!-- #all-of-a-kind -->

Escoge todas las unidades de un mismo tipo **en un radio de 25 m** de aquella en la que haces clic:

- **Doble clic** en una unidad: todas las de su tipo que estén cerca.
- **Algunos soldados** (donde lo indican los datos del juego) funcionan al revés: **un solo** clic toma a todos los de su tipo que estén cerca, y un doble clic, solo a ese.
- **Un solo clic selecciona todas las unidades** ([opción](help:option/singleClickSelectsAll), de entrada activada): si la desactivas, un solo clic es siempre una unidad y un doble clic, siempre todas las de su tipo.

> wkbai: el original habla de «unidades locales»; wkbai lo entiende como 25 m alrededor de la unidad en la que haces clic, estén en pantalla o no.

## Selección con recuadro <!-- #box-selection -->

![Un recuadro de selección alrededor de un grupo de arqueros](shot:controls-box-select)

Pulsa el botón izquierdo en el suelo y arrastra: un recuadro blanco sigue al ratón. Al soltar, todo lo tuyo cuyo centro esté dentro del recuadro se **añade**. Sin Mayús, la pulsación ya ha vaciado la selección, así que te quedas solo con lo que hay en el recuadro; con Mayús, añades el recuadro a lo que tenías.

## Qué se puede seleccionar junto <!-- #what-can-be-selected-together -->

El juego depura la selección en todo momento:

- solo se quedan **tus propias** unidades y edificios; los enemigos y las cosas neutrales no se pueden seleccionar;
- con alguna unidad seleccionada, **los edificios se descartan**: un recuadro sobre una ciudad y sus campesinos selecciona a los campesinos;
- un soldado que está en una **formación** cuenta por su formación: se selecciona la formación en su lugar;
- **no hay límite** de cantidad.

## Grupos <!-- #control-groups -->

| Teclas | Qué hace |
|---|---|
| **Ctrl + 1 ... 9, 0** (o Ctrl + Teclado num. 1 ... 9) | Asigna la selección a ese grupo y sustituye lo que contenía |
| **1 ... 9, 0** (o Teclado num. 1 ... 9) | Vuelve a seleccionar ese grupo |
| El mismo número **dos veces** en menos de 0,4 segundos | Además lleva la cámara al centro del grupo |

Las unidades perdidas entretanto ya no cuentan. Teclado num. 0 no es un grupo: gira la cámara.

## Teclas de selección <!-- #selection-keys -->

Una tecla para cada clase de cosa; al pulsarla otra vez pasa a la siguiente, empezando por la más cercana a la cámara. La cámara va allí y un anillo blanco la señala en el minimapa. Si entretanto pulsas otra de estas teclas, se empieza de nuevo.

| Tecla | Selecciona |
|---|---|
| **V** | Una aldea |
| **I** | Un campesino ocioso |
| **X** | Un sacerdote, obispo, inquisidor, druida, súcubo, suma sacerdotisa o zapador |
| **B** | Un cuartel (o un salón de los guerreros) |
| **L** | Un establo |
| **K** | Un edificio económico |
| **M** | Tu casa señorial, torreón, castillo o palacio |
| **Z** | Un edificio en llamas |
| **N** | Un explorador o un espía |
| **C** | Un carro de suministros |
| **T** | Un puesto comercial |
| **Y** | Una torre o un fuerte |
| **U** | Un puerto |
| **J** | Un lugar de interés (solo se muestra, no se selecciona) |

Las listas vienen de los datos del juego (sus buscadores «Hot Key»), así que un mod puede cambiar lo que elige cada tecla.

## Por actividad <!-- #by-activity -->

Los tubos de la [actividad de los campesinos](../ui/hud/peasant-activity.md) seleccionan a todos los campesinos que hacen un mismo trabajo: haz clic en el icono de la granja y quedan seleccionados todos tus granjeros.

> wkbai: en el original, las unidades responden con su voz al seleccionarlas; wkbai todavía no la reproduce.
