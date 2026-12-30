---
title: Combate
order: 70
translation-of: ec0c800786c7
---

# Combate <!-- #combat -->

## Clases de unidades <!-- #unit-classes -->

Cada unidad de combate pertenece a una clase, y las clases se vencen unas a otras en círculo:

| Clase | Ejemplos | Función típica |
|---|---|---|
| **Infantería pesada** (HI) | [Hombre de armas](../units/pikeman.md), [Piquero imperial](../units/man-at-arms.md) | mantiene la línea; detiene a la caballería de frente |
| **Infantería ligera** (LI) | [Arquero](../units/archer.md), [Mosquetero](../units/gunner.md), [Lanzador de jabalina](../units/javelineer.md) | desgasta al enemigo a distancia |
| **Caballería pesada** (HC) | [Caballero](../units/knight.md), [Jinete de batalla](../units/heavy-horseman.md) | arrolla a las tropas de tiro; golpea los flancos y la retaguardia |
| **Caballería ligera** (LC) | [Escudero](../units/mounted-spearman.md), [Explorador](../units/scout.md) | exploración, incursiones, persecución |
| **Armas de asedio** (SW) | [Mangonel](../units/mangonel.md), [Trabuquete](../units/trebuchet.md) | edificios, tropas apiñadas |

Cada tipo de unidad tiene además una valoración de lo bien que se le da cada clase; esa valoración es lo que muestra el cursor de ataque.

El cursor de ataque te dice cómo pinta un enfrentamiento: **verde** cuando el objetivo le conviene claramente más a tu unidad que tu unidad al objetivo, **rojo** cuando es al revés, y sin color en los demás casos.

## Daño cuerpo a cuerpo <!-- #hand-to-hand-damage -->

Cada golpe causa:

> (ataque × investigación de armas + ataque × bonificación de altura + ataque × experiencia) × bonificación de ataque de la formación
> − armadura del lado golpeado × investigación de armadura × bonificación de armadura de la formación

y nunca menos de 0.

- **Armadura por lados.** Cada unidad tiene un valor de armadura al frente, a la izquierda, a la derecha y detrás. Para un golpe cuenta el lado de la víctima que mira al atacante. La mayoría de las unidades llevan la armadura sobre todo al frente, así que un golpe en el flanco o en la espalda suele entrar entero.
- **Altura.** Golpear desde arriba añade hasta la mitad del ataque; en llano o desde abajo, nada.
- **La experiencia** añade su propia parte del ataque (hasta +75 % o +100 %, consulta [experiencia](experience.md)).
- **La investigación** multiplica el ataque y la armadura (×1,15, ×1,3, ×1,45; [entrenamiento e investigación](upgrades-and-research.md#armour-and-weapons)).
- **Las formaciones** vuelven a multiplicar ambos ([formaciones](formations.md#bonuses)).
- **De tres en tres.** Como máximo, tres unidades luchan cuerpo a cuerpo contra un mismo enemigo; las demás buscan otra víctima cercana.
- **Carga.** La caballería galopa hacia su objetivo, pero una carga no causa por sí misma más daño. Solo lo hace el primer golpe de una cuña (más abajo).
- **El primer golpe de la cuña** causa el triple de daño ([formaciones](formations.md)). En una carga participan todos los jinetes, tanto en cuña como en línea, columna o círculo, no solo los de delante ([luchar en formación](formations.md#fighting)).
- **Caballería contra picas.** La caballería pesada que golpea de frente a infantería pesada en formación se aparta tras el golpe y se aleja, salvo que ataque en cuña.

## Proyectiles <!-- #missiles -->

- **El alcance** es el campo de visión de la unidad en metros (campo de visión × 5): un arquero ve y dispara a 70 m. El terreno más alto aumenta ambos ([niebla de guerra y visión](fog-of-war.md#how-far-a-unit-sees)).
- **Cadencia:** más o menos un disparo cada 3 s para un arquero, 4 s para un mosquetero, 7 s para un mangonel y 12 s para un trabuquete; cada vez un poco más rápido o más lento, al azar.
- **Puntería, no dados.** No se tira ningún dado para acertar: un proyectil da en lo que encuentra en su trayectoria. Cada disparo se desvía alrededor del objetivo, más cuanto más lejos esté y menos cuanta más experiencia tenga el tirador. Un arquero sin experiencia, a la distancia máxima, se desvía hasta 3 m; un mosquetero, hasta 5 m. Los disparos contra un edificio no se desvían: todos van al mismo punto.
- **Por encima de obstáculos.** Los arqueros y los lanzadores de jabalina disparan por encima de muros y colinas cuando no ven directamente su objetivo, pero con mucha menos precisión (el triple de dispersión). **Los mosqueteros necesitan una línea de visión despejada** y no disparan sin ella.
- **Daño:** el daño del proyectil × investigación, menos la armadura del lado en que golpea, pero siempre al menos 1. Disparar desde arriba añade un 5 % por metro de altura, hasta el doble. La infantería pesada en círculo sufre un 30 % menos por los proyectiles.
- **Alcance mínimo.** Los mangoneles no pueden disparar a menos de 15 m; los trabuquetes y las bombardas, a menos de 20 m; los lanzacohetes, a menos de 25 m.
- **Munición.** Las tropas de tiro llevan una reserva limitada (un arquero, 6 disparos; un mosquetero, 16); las máquinas de asedio, unos pocos. La reserva se repone sola, despacio. Un [carro de suministros](../units/supply-wagon.md), una torre, un fuerte, el cuartel o la armería la reponen más rápido. Las flechas incendiarias gastan munición deprisa.

## Daño en área y fuego amigo <!-- #splash-and-friendly-fire -->

- **Los proyectiles de todo tipo** (flechas, balas, jabalinas, bolas, cohetes) atraviesan los árboles y los campos, y también tus unidades y las de tus aliados. **Los edificios los detienen**, también los tuyos y los de tus aliados.
- **Las piedras de mangoneles, trabuquetes y bombardas** hieren a **todos los que estén a menos de 8 m** de donde caen, con una décima parte de su daño: también a tus unidades y a las de tus aliados.
- **Los cohetes** ignoran la armadura y dañan todo en un radio de 30 m, mucho más a menos de 10 m.
- Al recibir un disparo, el dueño del objetivo ve al tirador durante unos segundos, incluso en la niebla de guerra.

## Actitudes <!-- #stances -->

Se eligen en el panel de órdenes de la unidad ([órdenes](../commands/index.md)):

- **[No disparar](../commands/hold-fire.md)** / **[Disparar a discreción](../commands/fire-at-will.md)**: las tropas de tiro esperan una orden o disparan a lo que se pone a su alcance.
- **[Mantener la posición](../commands/hold-ground.md)**: la unidad no camina hacia sus objetivos.
- **[Hostigar](../commands/skirmish-mode.md)**: los arqueros y los mosqueteros retroceden ante los enemigos que se acercan, se mantienen a una distancia de más o menos la mitad de su alcance (un arquero, a unos 35 m) y disparan mientras se mueven.
- Las tropas de tiro obligadas a luchar cuerpo a cuerpo se defienden con una daga.

## Heridos y moribundos <!-- #wounded-and-dying -->

- Una unidad en formación que baja al **15 %** de sus puntos de vida abandona la formación y corre a la aldea o la residencia más cercana.
- Los campesinos entran en pánico cuando los golpean ([campesinos](peasants-and-work.md#danger)).
- No hay moral: los soldados no huyen en desbandada.

## Curación <!-- #healing -->

- **[Los carros de suministros](../units/supply-wagon.md)** curan y reabastecen a las unidades aliadas cercanas.
- **[Los monjes](../units/monk.md)** y algunas unidades santas curan.
- Una oveja sacrificada deja carne: una unidad herida puede comerla, 5 puntos de vida por bocado.

![Arqueros en línea disparando desde una colina contra la caballería](shot:mech-combat-archers-hill)

> **wkbai.** Las bajas se cuentan por unidad para el [historial de unidades](unit-history.md).
