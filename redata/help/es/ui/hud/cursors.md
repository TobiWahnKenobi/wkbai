---
title: Cursores
order: 110
translation-of: 8c542a385e99
---

# Cursores <!-- #cursors -->

Con algo seleccionado, el puntero del ratón muestra **lo que haría un clic derecho** en ese punto. Sobre un árbol, el puntero de un campesino se convierte en un hacha; sobre un enemigo, el de un soldado se convierte en una espada. Sin nada seleccionado, o si ahí no hay nada que hacer, es la flecha normal.

El cursor y el clic derecho siempre coinciden: lo que muestra el cursor es la orden que da el clic derecho.

## Los cursores habituales <!-- #the-common-cursors -->

Las imágenes son las del propio juego; los archivos están en `Interface\`, en tu instalación.

| Cursor | Archivo | Orden | Aparece |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | Nada que hacer aquí |
| ![](game:Interface/C_Move.tga) | C_Move | Mover | Sobre terreno abierto |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | Atacar | Sobre un enemigo: consulta [más abajo](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | Recoger materiales | Un campesino sobre un árbol con madera y menos de 5 leñadores |
| ![](game:Interface/c_minerock.tga) | c_minerock | Extraer (piedra u oro) | Un campesino sobre una roca o un yacimiento de oro |
| ![](game:Interface/C_Food.tga) | C_Food | Granja | Un campesino sobre una granja tuya en la que no trabaja nadie |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | Entregar recursos | Alguien con una carga sobre un edificio que la admite |
| ![](game:Interface/c_repair.tga) | c_repair | Terminar el edificio, Reparar | Un constructor sobre un edificio sin terminar o dañado que no esté ardiendo |
| ![](game:Interface/c_entre.tga) | c_entre | Guarnecer, Entrar | Sobre un edificio o una carreta con sitio |
| ![](game:Interface/C_Defend.tga) | C_Defend | Proteger | Sobre cualquier unidad o edificio tuyo o aliado |
| ![](game:Interface/C_Train.tga) | C_Train | Entrenarse | Un soldado que aún aprende sobre un muñeco de entrenamiento con sitio |
| ![](game:Interface/c_heal.tga) | c_heal | Curar, Reponer munición | Un sanador sobre una unidad o formación herida |
| ![](game:Interface/c_shop.tga) | c_shop | Comerciar en la tienda, Cambiar mercancías por oro | Un tendero o mercader sobre una tienda o un mercado |
| ![](game:Interface/c_board.tga) | c_board | Subir a bordo | Sobre un barco con sitio |
| ![](game:Interface/c_follow.tga) | c_follow | Seguir | Sobre una unidad (mantén **F**) |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | Unirse a la formación | Un soldado sobre una formación |
| ![](game:Interface/c_arson.tga) | c_arson | Incendiar | Sobre un edificio enemigo |

**Proteger es la orden de reserva sobre lo tuyo.** Sobre una granja en la que ya se trabaja, sobre un muñeco de entrenamiento con cinco soldados o con un soldado ya a medio entrenar, el cursor es Proteger: es correcto, las demás órdenes no encajan ahí.

Cualquier orden de los datos del juego puede traer su propio cursor: los hechizos, los actos de Dios, la captura de edificios, la voladura de puertas, el trabajo de sacerdotes y druidas. Las órdenes de un mod traen los suyos.

## Cursores de ataque <!-- #attack-cursors -->

Sobre una unidad enemiga, un combatiente muestra una de tres espadas:

- **verde:** este enfrentamiento favorece a tu unidad (según los valores de los datos del juego sobre qué tipos de unidad rinden bien contra cuáles);
- **roja:** favorece al enemigo;
- **normal:** no favorece mucho a ninguno, o el objetivo es un edificio.

## Proyectiles y máquinas de asedio <!-- #missiles-and-siege-engines -->

Los arqueros, los mosqueteros y las máquinas de asedio muestran:

- **una flecha** donde pueden disparar;
- **una flecha en llamas** contra un edificio cuando disparan fuego;
- **«demasiado cerca»** por debajo del alcance mínimo de una máquina de asedio;
- **«fuera de alcance»** más allá de su alcance.

## Más de una orden <!-- #more-than-one-order -->

A menudo encajan varias órdenes en el mismo punto: un soldado sobre un edificio aliado podría protegerlo o guarnecerlo. El cursor muestra la primera que encaja, en el orden en que las enumeran los datos del juego, con Mover siempre en último lugar.

- **E** pasa a la siguiente orden que encaja ahí ([Siguiente orden en el cursor](../../controls/keys.md#selection-and-orders)); después de la última vuelve a la primera. La elección vale hasta tu próximo clic izquierdo.
- **F** pulsada: la orden Seguir, donde encaje; **G** pulsada: Proteger.

## Cursores de patrulla <!-- #patrol-cursors -->

Con **R** pulsada (y algo seleccionado), el cursor se convierte en el de patrulla; con **Mayús+R**, en el de punto de ruta. Un clic derecho ordena entonces patrullar. Consulta [Órdenes](../../controls/orders.md#patrol).

> wkbai: el cursor se elige como en el original: las órdenes que tienen cursor, sin contar los hechizos ni los actos de Dios, y Mover al final. Una formación ofrece solo lo que ofrecen sus miembros, más sus propios ataques en formación.
