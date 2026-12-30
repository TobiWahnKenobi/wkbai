---
title: Abadón
order: 10
translation-of: af20b6aa1322
---

# Abadón

<!-- gen:facts -->
```facts
blueprint: Abaddon
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 500 comida, 250 oro |
| Consumo de comida | 20 |
| Puntos de vida | 800 |
| Armadura | 50 (frente 25, costados 15, retaguardia 15) |
| Ataque cuerpo a cuerpo | 100 cada 2 s |
| Daño a edificios | 150 por golpe |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

Abadón es el señor de los demonios de la senda pagana pura, la réplica pagana al [Arcángel](michael.md). Sale del [Hombre de mimbre](../buildings/wickerman.md) después de [Invocar a Abadón](../upgrades/sacrifice-for-abaddon.md): 800 puntos de vida, armadura 25 en el frente y 15 en los demás lados, golpes de 100 y 150 de daño a los edificios por golpe. Es lento (velocidad 4), no se lo puede curar, poseer ni transportar en barco, y solo puedes tener uno a la vez.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Procede de:** construir: [El Hombre de mimbre](../buildings/wickerman.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Abadón: atacar al jugador del objetivo](../commands/abaddon-attack-player-of-target.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Lucha por su cuenta.** En cuanto aparece, forma su propio ejército y ataca sin órdenes a los enemigos que estén a menos de 100 m. Primero va a por los edificios religiosos (catedral, iglesia, santo capítulo, scriptorium, monasterio) y después a por todo lo demás. [Abadón: atacar al jugador del objetivo](../commands/abaddon-attack-player-of-target.md) decide a qué jugador enemigo persigue.
- **Golpes de barrido.** Cada golpe alcanza también a otras 4 unidades enemigas como máximo a menos de 5 m de su víctima, con todo el daño.
- **Pisotón.** Cuando su barra de carga está llena (80 puntos, tarda unos 76 s) y hay enemigos a la vista, da un pisotón: cada unidad y cada edificio enemigo en un radio de 15 m recibe 16 puntos por cada metro que esté dentro de ese círculo, hasta 240 justo a su lado. La armadura no cuenta. Después la barra se vacía.
- **Quema a los infieles.** La primera vez que ve a una unidad enemiga, un rayo la alcanza y le hace 85. Si eso la mata, la víctima estalla en llamas.
- **Terror.** Los campesinos que lo ven huyen, y también los milicianos, lanceros, exploradores, bárbaros, mercenarios, mercaderes, lanzadores de jabalina, escuderos y jinetes de batalla que estén inactivos. Cada uno de ellos no puede volver a asustarse de él hasta pasados 60 s.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Todo lo que va a pie o a caballo.** Con 100 por golpe mata de una vez a un arquero o a un campesino, y a un caballero en dos golpes (88 cada uno), y el barrido alcanza además a los que lo rodean.
- **Flechas y jabalinas.** Tiene armadura contra proyectiles pequeños: las flechas y las jabalinas solo le hacen una cuarta parte de su daño, y contra su armadura de 15–25 eso se queda en nada.
- **Edificios religiosos y ciudades.** 150 de daño estructural por golpe, más el pisotón.

## Débil contra <!-- #weak-against -->

- **El poder sagrado.** [Exorcizar demonios](../commands/exorcism.md), la orden del [inquisidor](inquisitor.md), hace hasta 200 de daño a un demonio, y su [Llama sagrada](../commands/holy-fire.md) hace el doble de daño a los demonios (60 antes de la armadura, es decir, 35 por disparo).
- **El [Arcángel](michael.md)** (75 por golpe, 50 tras la armadura) y las máquinas pesadas. La bala de una [bombarda](bombard.md) aún le hace 20; la de un mosquetero, solo 1.
- **Lentitud y tamaño.** Con velocidad 4 no puede alcanzar a la caballería ni perseguir a los arqueros, y los proyectiles lo van desgastando.

## Consejos <!-- #tips -->

- Mándalo contra las iglesias y la catedral del enemigo, y haz que tu ejército avance detrás de su pisotón.
- Mantenlo lejos de los inquisidores: mátalos antes con tus propias tropas.
- Contra Abadón no malgastes flechas. Usa mosqueteros, bombardas, inquisidores e infantería pesada por los costados, y mantén a los campesinos fuera de su vista.
