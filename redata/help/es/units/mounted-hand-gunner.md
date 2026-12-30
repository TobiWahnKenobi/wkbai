---
title: Dragón a caballo
order: 10
translation-of: b80021e41b3e
---

# Dragón a caballo

<!-- gen:icon -->
![Dragón a caballo](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 20 oro |
| Consumo de comida | 1 |
| Puntos de vida | 120 |
| Armadura | 7 (frente 1, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 22 cada 2 s |
| Ataque a distancia | 20 cada 4 s, alcance 75 m |
| Velocidad | 12 |
| Campo de visión | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El dragón a caballo es un jinete con arma de fuego: velocidad 12, 120 puntos de vida y un disparo de 20 cada 4 segundos con un alcance de 75 m, por 100 de comida y 20 de oro en el [establo](../buildings/stables.md). Requiere [Pólvora](../upgrades/celestial-gunpowder.md) y no está disponible en la senda pagana. Es caballería ligera, casi sin armadura (1 en el frente, nada en el resto).

## Habilidades <!-- #abilities -->

- **[Fuego (bala)](../commands/fire-bullet.md):** 13 disparos con la barra de carga llena; la barra recupera alrededor de 1 punto por segundo, y más deprisa cerca de un [carro de suministros](supply-wagon.md). Necesita ver el objetivo sin obstáculos y no dispara por encima de colinas ni de muros.
- **Las balas no son flechas:** las unidades a las que las flechas apenas afectan (máquinas de asedio, sacerdotes, el Arcángel) reciben el daño completo de una bala, menos su armadura.
- **[Hostigar](../commands/skirmish-mode.md):** cuando se acercan a menos de unos 37 m infantería pesada, caballería pesada o una bestia de asedio enemigas, cabalga hacia el lado contrario y sigue disparando. No hostiga cuando va en formación ni cuando tiene justo delante una cerca de estacas o infantería pesada tuyas. [Mantener la posición](../commands/hold-ground.md) lo desactiva.
- **[Seguir a la siguiente unidad seleccionada](../commands/follow.md)** lo mantiene junto a otra unidad.

## Fuerte contra <!-- #strong-against -->

- **Infantería pesada lenta**, el objetivo ideal de la caballería ligera: 12 por disparo a un [lancero](spearman.md) de frente, 19 por la espalda, y el lancero no puede alcanzarlo.
- **Máquinas de asedio y sacerdotes:** 15 por disparo a un [mangonel](mangonel.md), al que un arquero no hace nada.
- **Infantería ligera:** 18 por disparo a un [arquero](archer.md).

## Débil contra <!-- #weak-against -->

- **Caballería pesada:** un [caballero](knight.md) le hace 28 por golpe y lo mata en cinco.
- **Cualquier cuerpo a cuerpo:** su propio golpe es de 22, pero con armadura 1 pierde todos los combates de cerca.
- **Arqueros:** un [arquero](archer.md) le hace 14 por flecha.
- Las colinas, los muros y los bosques que le tapan la vista.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Establo](../buildings/stables.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Pólvora](../upgrades/celestial-gunpowder.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](../buildings/maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Seguir a la siguiente unidad seleccionada](../commands/follow.md)
- [Interrogar](../commands/interrogate.md)
- [Fuego (bala)](../commands/fire-bullet.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Entrenarse](../commands/train.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Acércate, dispara y retírate: es un incursor, no una unidad de línea. Deja activado Hostigar para que se aparte solo de las tropas pesadas.
- Dispara a las máquinas de asedio y a los clérigos enemigos, a los que los arqueros apenas hacen daño.
- Ten cerca a tus lanceros para rechazar a la caballería.
