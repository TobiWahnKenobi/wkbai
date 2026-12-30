---
title: Mercenario
order: 10
translation-of: 8ab09b0dc874
---

# Mercenario

<!-- gen:icon -->
![Mercenario](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 20 oro |
| Puntos de vida | 120 |
| Armadura | 8 (frente 10, costados 5, retaguardia 2) |
| Ataque cuerpo a cuerpo | 25 cada 3 s |
| Velocidad | 3 |
| Campo de visión | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El mercenario se paga solo con oro (20 de oro en la [taberna](../buildings/tavern-wood.md)) y no consume comida, así que viene bien cuando esta escasea. Es infantería pesada con 120 puntos de vida, un golpe de 25 cada 3 segundos y armadura 10 en el frente, 5 en los costados y 2 en la retaguardia. También puede prender fuego a los edificios.

## Habilidades <!-- #abilities -->

- **[Incendiar](../commands/arson.md):** el mercenario se planta 15 segundos junto a un edificio enemigo y le prende fuego. Si lo interrumpen, no arde nada. Un fuego recién prendido quita 5 de solidez de golpe y luego sigue ardiendo, cada vez con más fuerza, y se propaga a los edificios a menos de 25 m hasta que los campesinos lo apagan. Si das la orden a una formación, esta se deshace y cada miembro prende un fuego.

## Fuerte contra <!-- #strong-against -->

- **Edificios**, gracias al fuego, que hace mucho más que los 0,1 de daño a la solidez de cada golpe suyo.
- **Infantería ligera:** 23 por golpe a un [arquero](archer.md) o a un [mosquetero](gunner.md).

## Débil contra <!-- #weak-against -->

- **Infantería pesada regular.** Hace 17 cada 3 segundos a un [lancero](spearman.md); el lancero le devuelve 20 cada 2,5 segundos.
- **Caballería:** un [caballero](knight.md) hace 19 por golpe y el mercenario solo le devuelve 13.
- **El [Arcángel](michael.md), [Abadón](abaddon.md) y el [behemot](behemoth.md):** los mercenarios inactivos huyen de ellos.
- Ve poco (campo de visión 3) y es lento (velocidad 3).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Taberna](../buildings/tavern-wood.md)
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
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Contrata mercenarios cuando tus granjas no den para alimentar a más soldados.
- Úsalos para quemar edificios enemigos apartados mientras tu ejército mantiene ocupado al rival.
- Combínalos con unidades más rápidas que vean por ellos.
