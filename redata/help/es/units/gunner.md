---
title: Mosquetero
order: 10
translation-of: 45b44ca213fc
---

# Mosquetero

<!-- gen:icon -->
![Mosquetero](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 15 oro |
| Consumo de comida | 1 |
| Puntos de vida | 50 |
| Armadura | 6 (frente 2, costados 1, retaguardia 0) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Ataque a distancia | 20 cada 4,2 s, alcance 70 m |
| Daño a edificios | 1 por proyectil |
| Velocidad | 5,5 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El mosquetero dispara un mosquete de 20 de daño más o menos cada 4 segundos, hasta 70 m. Cuesta 100 de comida y 15 de oro en el [cuartel](../buildings/barracks-stone.md) y necesita la investigación [Bombarda](../upgrades/gunpowder.md), la investigación [Pólvora](../upgrades/celestial-gunpowder.md) o una [universidad](../buildings/university.md). Se oculta cuando tomas una senda pura (Estatua del Arcángel u Hombre de mimbre). Tiene 50 puntos de vida y armadura 2 en el frente.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Cuartel](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (investigación)](../upgrades/gunpowder.md) o [Pólvora](../upgrades/celestial-gunpowder.md) o construir: [Universidad](../buildings/university.md)
- No en las sendas puras: el botón desaparece en cuanto construyes uno de estos edificios: [Estatua del Arcángel](../buildings/michael-statue.md) o [El Hombre de mimbre](../buildings/wickerman.md).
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
- [Fuego (bala)](../commands/fire-bullet.md)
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

## Habilidades <!-- #abilities -->

- **[Fuego (bala)](../commands/fire-bullet.md):** 20 de daño, un disparo cada 3,4–5 s, alcance 70 m. Necesita una línea de visión despejada: no dispara por encima de muros ni colinas.
- **Las balas atraviesan la armadura contra flechas.** Las máquinas de asedio, los clérigos y los monstruos a los que las flechas no inmutan reciben todo el daño de las balas.
- **Munición:** 16 disparos. La munición se repone sola a razón de alrededor de 1 punto por segundo, y más deprisa a menos de 25 m de un [carro de suministros](supply-wagon.md) (50 m con [Logística](../upgrades/logistics.md)).
- **[Hostigar](../commands/skirmish-mode.md):** retrocede hasta 40 m de los enemigos que se acercan.
- **[Tomar la carreta](../commands/take-cart.md).**
- La investigación [Bayoneta](../upgrades/upgrade-to-bayonet.md) convierte a todos los mosqueteros en [mosqueteros con bayoneta](gunner-bayonet.md).

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Máquinas de asedio y clérigos.** 15 por bala a un mangonel, a una bombarda o a un obispo, donde una flecha no hace nada.
- **Tropas ligeras**: 18 a un arquero, 19 a un campesino o a un lanzador de jabalina.
- **La armadura, mejor que las flechas**: 8 al frente de un caballero o de un [hombre de armas](pikeman.md), frente a los 3 de una flecha.

## Débil contra <!-- #weak-against -->

- **Arqueros**: el juego considera más eficaces a los arqueros contra los mosqueteros que al revés, y los arqueros pueden disparar por encima de los obstáculos, mientras que el mosquetero necesita ver a su objetivo.
- **Caballería pesada.** Un caballero le hace 27 por golpe: dos golpes. El juego considera eficaz contra todas las tropas de tiro a la caballería pesada.
- **Las armaduras más pesadas**: 2 a un [guerrero del sol](pagan-pikeman.md), 1 a un [Behemot](behemoth.md) o a [Abadón](abaddon.md).

## Consejos <!-- #tips -->

- Los mosqueteros son frágiles (50 puntos de vida): mantenlos detrás de una línea.
- Úsalos contra lo que las flechas no pueden dañar: máquinas, clérigos y monstruos con armadura contra flechas.
- Dales terreno abierto; detrás de un seto o de una loma no disparan.
