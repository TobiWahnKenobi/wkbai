---
title: Demonio araña
order: 10
translation-of: 9d6e5bdffd05
---

# Demonio araña

<!-- gen:icon -->
![Demonio araña](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 comida, 25 oro |
| Consumo de comida | 3 |
| Puntos de vida | 500 |
| Armadura | 10 (frente 2, costados 0, retaguardia 0) |
| Ataque a distancia | 30 cada 4 s, alcance 30 m |
| Velocidad | 10 |
| Campo de visión | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El demonio araña es un monstruo pagano rápido del [círculo de piedras](../buildings/henge.md): velocidad 10, 500 puntos de vida y un chorro de ácido que quema todo lo que tiene delante. Apenas tiene armadura (2 en el frente, 0 en los demás lados) y carece de ataque cuerpo a cuerpo.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [El Hombre de mimbre](../buildings/wickerman.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Chorro de ácido](../commands/spew-acid.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Chorro de ácido](../commands/spew-acid.md):** todas las unidades y los edificios enemigos en un cono de 45° de ancho y 35 m de largo delante de él reciben 30 puntos de vida de daño y 50 de daño estructural. La armadura no cuenta. Lanza el chorro desde unos 30 m.
- **Reserva de ácido:** una barra de carga de 150 que empieza llena. Cada chorro cuesta 25, así que con la barra llena tiene para 6. Se rellena sola a razón de alrededor de 1 punto por segundo, y un [carro de suministros](supply-wagon.md) lo acelera.
- **[No disparar](../commands/hold-fire.md) / [Disparar a discreción](../commands/fire-at-will.md)** desactivan y activan el chorro automático.
- **Naturaleza demoníaca:** el fuego sagrado le hace el doble de daño y [Exorcizar demonios](../commands/exorcism.md) funciona contra él. Brote verde no puede convertirlo en árbol.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Tropas apiñadas.** 30 a cada hombre dentro del cono, a través de cualquier armadura: dos chorros matan a un bloque de arqueros o mosqueteros (50 puntos de vida).
- **Infantería pesada, máquinas de asedio y edificios.** Su daño fijo ignora la armadura, y 50 de daño estructural por chorro se notan en casas y muros. El juego lo considera eficaz contra la infantería pesada, la caballería y las máquinas de asedio.

## Débil contra <!-- #weak-against -->

- **Elementales**: el juego los considera eficaces contra él, y el resto de tu ejército apenas los inmuta.
- **Todo lo que llegue hasta él.** Con armadura 2, una flecha le hace 13 y un caballero 27. Cuando se le acaba el ácido, no puede defenderse.
- **[Inquisidores](inquisitor.md)**: 58 por llama sagrada y hasta 200 por exorcismo.

## Consejos <!-- #tips -->

- Aprovecha su velocidad: entra corriendo, rocía una formación densa o un bloque de arqueros y sal corriendo.
- Vigila la barra de carga; con menos de 25 está indefenso.
- Contra él, dispersa a tus tropas y manda a la caballería cuando se haya quedado sin ácido.
