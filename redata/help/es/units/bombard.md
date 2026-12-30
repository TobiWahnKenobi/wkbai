---
title: Bombarda
order: 10
translation-of: 0060df1fe37a
---

# Bombarda

<!-- gen:icon -->
![Bombarda](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 100 madera, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,5, retaguardia 0,5) |
| Ataque a distancia | 45 cada 10 s, alcance 150 m |
| Daño a edificios | 50 por proyectil |
| Velocidad | 3,7 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La bombarda es un cañón primitivo: 45 de daño (50 a los edificios) cada 10 segundos más o menos, desde 20 m hasta unos 150 m. Necesita la investigación [Bombarda](../upgrades/gunpowder.md) y se oculta cuando tomas una senda pura. Solo tiene 100 puntos de vida, armadura 5 en el frente y casi ninguna por detrás, y empieza con la orden No disparar.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (investigación)](../upgrades/gunpowder.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](../buildings/michael-statue.md) o [El Hombre de mimbre](../buildings/wickerman.md).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Fuego (bombarda)](../commands/fire-bombard.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Fuego (bombarda)](../commands/fire-bombard.md):** 45 de daño y 50 de daño estructural, un disparo cada 8–12 s. Elige objetivos por sí sola hasta unos 140 m y dispara a una distancia de hasta 150 m. No puede alcanzar nada a menos de 20 m. Todas las unidades a menos de 8 m del impacto, incluidas las tuyas, reciben una décima parte del daño.
- **Munición:** 3 disparos. La munición se repone sola a razón de alrededor de 1 punto por segundo, y más deprisa a menos de 25 m de un [carro de suministros](supply-wagon.md) (50 m con [Logística](../upgrades/logistics.md)). Un disparo tarda unos 43 s en reponerse solo.
- **[No disparar](../commands/hold-fire.md):** empieza sin permiso para disparar; dale la orden [Disparar a discreción](../commands/fire-at-will.md) o un objetivo.
- **Armadura contra flechas:** las flechas y las jabalinas solo le hacen una cuarta parte de su daño. No puede subir pendientes de más de 30°.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Torres, fuertes y edificios**: 50 de daño estructural por disparo desde fuera de su alcance.
- **Objetivos pesados.** Una bala hace 33 a un caballero, 30 a un [piquero imperial](man-at-arms.md) y aún 20 a un [Behemot](behemoth.md) o a [Abadón](abaddon.md), donde las flechas no hacen nada.
- **Arqueros**: sus flechas no le hacen nada de frente.

## Débil contra <!-- #weak-against -->

- **Caballería y todo lo que se acerque.** A menos de 20 m no puede disparar; un caballero le hace 24 por golpe y tiene 100 puntos de vida. El juego considera eficaz contra ella a toda la caballería y toda la infantería.
- **Mosqueteros**: 15 por bala.

## Consejos <!-- #tips -->

- Bombardea torres y fuertes desde una distancia segura.
- Lleva un [carro de suministros](supply-wagon.md): tres disparos se van enseguida, y reponerlos sin ayuda es lento.
- Protégela de la caballería con picas o lanzas.
