---
title: Guerrero santo
order: 10
translation-of: 37a2c303dee1
---

# Guerrero santo

<!-- gen:icon -->
![Guerrero santo](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 20 oro |
| Consumo de comida | 2 |
| Puntos de vida | 180 |
| Armadura | 12 (frente 16, costados 9, retaguardia 6) |
| Ataque cuerpo a cuerpo | 37 cada 2,5 s |
| Velocidad | 8,5 |
| Campo de visión | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El guerrero santo es un caballero sagrado del [santo capítulo](../buildings/holy-chapter.md): 180 puntos de vida, un golpe de 37 cada 2,5 segundos, velocidad 8,5 y buena armadura por todos lados (16 en el frente, 9 en los costados, 6 en la retaguardia), por 100 de comida y 20 de oro. Es caballería pesada que además cura y combate a los demonios.

## Habilidades <!-- #abilities -->

- **[Curar](../commands/monastic-knight-heal.md):** cuesta 10 de carga por segundo y cura a un aliado a menos de 5 m a razón de 15 puntos de vida por segundo (25 tras investigar [Cirugía](../upgrades/surgery.md)). Una barra de carga llena (30) da para tres curas, 45 puntos de vida. Cuando el paciente está sano, pasa al aliado herido más cercano a menos de 30 m. Las máquinas de asedio y otras unidades reparables no se pueden curar así.
- **Se cura a sí mismo** cuando está inactivo, herido y sin enemigos a menos de 30 m, mientras le quede carga.
- **[Exorcizar demonios](../commands/exorcism.md):** 20 de daño a una unidad demoníaca a menos de 70 m, repartido con los demonios que acompañen al objetivo a menos de 10 m. Cuesta 15 de carga.
- **Protección sagrada:** los hechizos enemigos (Hechizar, Poseer, Furia berserker) fallan con tus unidades a menos de 50 m de un guerrero santo. A él mismo no se le puede hechizar.
- La barra de carga recupera alrededor de 1 punto por segundo.

## Fuerte contra <!-- #strong-against -->

- **Arqueros y mosqueteros:** 35 por golpe a un [arquero](archer.md).
- **Máquinas de asedio:** 32 por golpe a un [mangonel](mangonel.md).
- **Proyectiles:** las flechas pueden poco contra una armadura de 16 (un [arquero](archer.md) hace 1; una [cazadora del alba](pagan-archer.md), 4).
- **Hechiceros paganos y demonios** como la [súcubo](succubus.md), a la que golpea fuerte y cuyos hechizos bloquea.

## Débil contra <!-- #weak-against -->

- **Picas en formación, de frente:** un [guerrero del sol](pagan-pikeman.md) le hace 24 por golpe, y una línea formada lo obliga a retirarse tras un solo golpe si no va en cuña.
- **Monstruos y gigantes:** un [elemental de piedra](stone-elemental-large.md) o el [elefante de guerra imperial](war-elephant.md) le superan.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Santo capítulo](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Santo capítulo](../buildings/holy-chapter.md)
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
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repartir raciones (barón Artos, formación)](../commands/artos-formation-supply.md)
- [Curar](../commands/monastic-knight-heal.md)
- [Exorcizar demonios](../commands/exorcism.md)
- [Formar](../commands/formation.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Usa [Curar](../commands/monastic-knight-heal.md) entre combates para recomponer el ejército; déjalo inactivo fuera del alcance del enemigo y se curará solo.
- Cabalga con tu ejército contra los paganos: su presencia hace fallar los hechizos de los súcubos enemigos.
- Carga contra arqueros y máquinas en [cuña](../commands/formation.md): el primer golpe se triplica.
