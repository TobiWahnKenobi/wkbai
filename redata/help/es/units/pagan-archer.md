---
title: Cazadora del alba
order: 10
translation-of: 1db6a7ebc47c
---

# Cazadora del alba

<!-- gen:icon -->
![Cazadora del alba](game:interface/icons/characters/pagan_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pagan Archer
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 madera |
| Consumo de comida | 1 |
| Puntos de vida | 60 |
| Armadura | 6 (frente 3, costados 1, retaguardia 0) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Ataque a distancia | 20 cada 4 s, alcance 70 m |
| Velocidad | 5 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La cazadora del alba es la arquera pagana: una flecha de 20 cada 4 segundos con un alcance de 70 m y 60 puntos de vida, por 100 de comida y 50 de madera en el [salón de los guerreros](../buildings/hall-of-warriors.md). Es infantería ligera, casi sin armadura (3 en el frente, 1 en los costados, nada en la retaguardia).

## Habilidades <!-- #abilities -->

- **[Disparar una flecha](../commands/fire-arrow.md):** 10 flechas con la barra de carga llena, que recupera alrededor de 1 punto por segundo. Si no ve bien el objetivo, lanza la flecha por encima del obstáculo, con menos puntería.
- **[Hostigar](../commands/skirmish-mode.md):** retrocede ante la infantería pesada, la caballería pesada o las bestias de asedio enemigas que estén a menos de unos 35 m, sin dejar de disparar (no cuando va en formación ni cuando tiene justo delante infantería pesada tuya). [Mantener la posición](../commands/hold-ground.md) lo desactiva.

## Fuerte contra <!-- #strong-against -->

- **Tropas ligeras:** 18 por flecha a un [arquero](archer.md), 19 a un campesino.
- **Caballería por el costado o por la espalda:** un [caballero](knight.md) recibe 15 por el costado y 19 por la espalda (8 de frente).
- **Lanceros:** 12 por flecha a un [lancero](spearman.md) de frente.

## Débil contra <!-- #weak-against -->

- **Caballería pesada que llega hasta ella:** la infantería ligera es uno de los mejores objetivos de la caballería pesada; un [caballero](knight.md) le hace 26 por golpe y la mata en tres.
- **Unidades a prueba de flechas:** las máquinas de asedio, los sacerdotes, el [Arcángel](michael.md) y los gigantes reciben una cuarta parte del daño de las flechas, y su armadura suele absorberlo por completo.
- **Frentes acorazados:** 2 por flecha a un [guerrero del sol](pagan-pikeman.md), 1 a la [legión de no muertos](undead-legion.md).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Salón de los guerreros](../buildings/hall-of-warriors.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Salón de los guerreros](../buildings/hall-of-warriors.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar una flecha](../commands/fire-arrow.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Mantenla detrás de una línea de guerreras del alba o piqueros y deja que Hostigar la haga retroceder.
- Dispara desde terreno elevado: cada metro por encima del objetivo añade un 5 % de daño.
- Al construir [el Hombre de mimbre](../buildings/wickerman.md), todas tus cazadoras del alba se convierten en [cazadoras del sol](pagan-archer-upgrade.md), más fuertes.
