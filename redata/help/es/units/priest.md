---
title: Sacerdote
order: 10
translation-of: 079456174683
---

# Sacerdote

<!-- gen:icon -->
![Sacerdote](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 150 comida, 150 madera |
| Consumo de comida | 4 |
| Puntos de vida | 80 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El sacerdote es el hombre santo imperial de la [iglesia](../buildings/church-stone.md), por 150 de comida y 150 de madera. Duplica el daño de tus tropas, abrasa a los demonios, desenmascara a espías y súcubos y hace que tus campesinos trabajen más. Solo tiene 80 puntos de vida y un golpe de 15, pero las flechas apenas le afectan: recibe una cuarta parte de su daño.

## Habilidades <!-- #abilities -->

- **Carga:** sus hechizos usan una barra de carga de 60, que recupera alrededor de 1 punto por segundo.
- **[Bendecir](../commands/bless.md)** (60 de carga, alcance 50 m): el objetivo y hasta 7 de sus aliados más cercanos a menos de 20 m hacen **el doble de daño**, cuerpo a cuerpo y con proyectiles, durante 30 segundos. La bendición también levanta una maldición. Un sacerdote con la orden de [proteger](../commands/guard.md) a una unidad la bendice por sí solo cuando tiene carga suficiente.
- **[Exorcizar demonios](../commands/exorcism.md)** (15 de carga, alcance 70 m): 100 de daño a una unidad demoníaca, repartido con las unidades demoníacas de ese jugador que estén a menos de 10 m de ella. Son unidades demoníacas la [súcubo](succubus.md), la [suma sacerdotisa](high-priestess.md), el [archidruida](arch-druid.md), los elementales, la [bestia fomoriana](rock-thrower.md), el [gusano de la muerte](infernal-engine.md), el [demonio araña](horde-spewer.md), la [horda aullante](gibbering-horde.md), el [behemot](behemoth.md) y [Abadón](abaddon.md).
- **[Quemar a un hereje](../commands/burn-heretic.md):** quema a un hereje que predica (un campesino poseído por un súcubo) y libera a los campesinos que lo escuchaban. No necesita carga.
- **Desenmascarar:** los espías, súcubos y campesinos poseídos del enemigo que entran en su campo de visión (25 m) pierden el disfraz.
- **Protección sagrada:** los hechizos enemigos (Hechizar, Poseer, Furia berserker) fallan con tus unidades a menos de 50 m de él.
- **[Rezar](../commands/pray-at-church.md):** señala una iglesia que nadie más esté usando. Mientras reza en ella, tus campesinos paran a rezar en esa iglesia cada siete entregas y vuelven pudiendo cargar 1 unidad más de bienes.
- **[Rezar por la virtud](../commands/pray-for-righteousness.md):** en tu catedral, o en un edificio donde se haga el sacrificio para invocar al Arcángel, lo acelera (0,3 cada 1,1 segundos).

## Fuerte contra <!-- #strong-against -->

- **Demonios y hechiceros paganos:** un exorcismo quita 100 puntos de vida a una [súcubo](succubus.md) solitaria (que tiene 100).
- **Espías y campesinos poseídos**, a los que desenmascara.
- **Arqueros:** sus flechas apenas lo arañan.

## Débil contra <!-- #weak-against -->

- **Cualquier soldado que llegue hasta él**, sobre todo la caballería y los mosqueteros (las balas hacen su daño completo menos su armadura de 5).
- Un demonio que está en grupo comparte el exorcismo con los demás, así que cada uno recibe menos.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Iglesia](../buildings/church-stone.md)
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
- [Alto](../commands/halt.md)
- [Exorcizar demonios](../commands/exorcism.md)
- [Interrogar](../commands/interrogate.md)
- [Quemar a un hereje](../commands/burn-heretic.md)
- [Bendecir](../commands/bless.md)
- [Atacar](../commands/attack.md)
- [Rezar](../commands/pray-at-church.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Rezar por la virtud](../commands/pray-for-righteousness.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Bendice](../commands/bless.md) tu primera línea justo antes del choque con el enemigo; 30 segundos de daño doble deciden casi todos los combates.
- Lleva un sacerdote en cada ejército que se enfrente a paganos: desenmascara a los súcubos y hace fallar sus hechizos.
- Exorciza a los demonios solitarios; contra una multitud, el daño se reparte demasiado.
- Pon a [rezar](../commands/pray-at-church.md) en casa a los sacerdotes inactivos.
