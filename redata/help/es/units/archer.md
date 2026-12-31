---
title: Arquero
order: 10
translation-of: ece76fd146b8
---

# Arquero

<!-- gen:icon -->
![Arquero](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 60 comida, 20 madera |
| Consumo de comida | 1 |
| Puntos de vida | 50 |
| Armadura | 6 (frente 2, costados 1, retaguardia 0) |
| Ataque cuerpo a cuerpo | 15 cada 1,5 s |
| Ataque a distancia | 15 cada 3,2 s, alcance 70 m |
| Velocidad | 5,5 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El arquero es el soldado de tiro básico: 60 de comida y 20 de madera en el [cuartel](../buildings/barracks-stone.md), sin investigación previa. Dispara flechas de 15 cada 3,2 segundos hasta 70 m, pero solo tiene 50 puntos de vida y armadura 2 en el frente y 0 en la retaguardia.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Cuartel](../buildings/barracks-stone.md)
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
- [Capturar](../commands/capture.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Reponer munición](../commands/resupply.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Disparar una flecha](../commands/fire-arrow.md)
- [Comer carroña](../commands/eat-carrion.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Disparar una flecha](../commands/fire-arrow.md):** 15 de daño, más o menos una flecha cada 3,2 s, alcance 70 m. Cuando no ve directamente a su objetivo, lanza la flecha en parábola por encima de muros y colinas, con menos puntería.
- **Munición:** 6 flechas. La munición se repone sola a razón de alrededor de 1 punto por segundo, y más deprisa a menos de 25 m de un [carro de suministros](supply-wagon.md) (50 m con [Logística](../upgrades/logistics.md)). Una flecha tarda unos 14 s en reponerse sola.
- **Flechas incendiarias.** Tras investigar [Flechas incendiarias](../upgrades/flaming-arrow.md) (en la [casa de los gremios](../buildings/guildhall-stone.md)), los arqueros disparan por sí solos flechas encendidas a los edificios, los barcos y las carretas explosivas. Una flecha encendida gasta la munición de dos. El edificio alcanzado puede arder, según su protección contra el fuego, y el fuego se propaga a los edificios a menos de 25 m.
- **[Hostigar](../commands/skirmish-mode.md):** retrocede hasta 30 m de los enemigos que se acercan, sin dejar de disparar.
- **[Tomar la carreta](../commands/take-cart.md)** y **[Comer carroña](../commands/eat-carrion.md)** (un arquero herido puede comer carne de oveja).

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Tropas sin armadura.** Una flecha hace 14 a un campesino o a un lanzador de jabalina, 13 a un arquero o a un mosquetero y 13 a una cazadora a caballo.
- **Mosqueteros**: el juego considera más eficaces a los arqueros contra los mosqueteros que al revés, y los arqueros pueden disparar por encima de los obstáculos; los mosqueteros, no.
- **Caballería por el costado o por detrás**: 10 en el flanco de un caballero y 14 en su retaguardia, frente a 3 en el frente.

## Débil contra <!-- #weak-against -->

- **La armadura frontal.** El frente de un caballero recibe 3, el de un [hombre de armas](pikeman.md) 3 y el de un [piquero imperial](man-at-arms.md) 1.
- **Todo lo que tenga armadura contra flechas.** Las máquinas de asedio, los clérigos, los carros de suministros, los elementales, el Behemot, Abadón y el Arcángel solo reciben una cuarta parte del daño de una flecha: contra el frente de un mangonel eso es nada.
- **Caballería pesada.** Un caballero mata a un arquero en dos golpes (27 cada uno); el juego considera eficaz contra los arqueros a toda la caballería pesada.

## Consejos <!-- #tips -->

- Coloca a los arqueros detrás de lanceros o piqueros y deja que disparen por encima de la línea.
- Apunta a los flancos y a la retaguardia; de frente, las tropas con armadura apenas notan las flechas.
- En los combates largos, ten cerca un carro de suministros: 6 flechas se acaban pronto.
- Contra las armas de asedio usa mosqueteros o máquinas, no arqueros.
