---
title: Lanzacohetes
order: 10
translation-of: a64f5d62baec
---

# Lanzacohetes

<!-- gen:icon -->
![Lanzacohetes](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 500 madera, 500 oro |
| Tiempo de construcción | 80 s |
| Consumo de comida | 2 |
| Puntos de vida | 400 |
| Armadura | 5 (frente 5, costados 5, retaguardia 5) |
| Ataque cuerpo a cuerpo | 20 cada 6 s |
| Campo de visión | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El lanzacohetes dispara cohetes que ignoran la armadura. Un [zapador](sapper.md) lo construye por 500 de madera y 500 de oro en 80 segundos, después de investigar [Cohetes de guerra](../upgrades/rocketry.md). Tiene 400 puntos de vida y armadura 5, y sale enganchado: hay que emplazarlo para disparar, y mientras está emplazado no puede moverse.

## Habilidades <!-- #abilities -->

- **[Disparar cohete](../commands/fire-rocket.md):** con un alcance de 25 a 200 m. Un cohete quita 150 puntos de vida y 250 de solidez a todo lo que esté a menos de 10 m del impacto, y 60 puntos de vida y 80 de solidez a todo lo que esté a menos de 30 m. La unidad o el edificio en que impacta pierde otros 150 y 250. La armadura, las investigaciones y la protección contra flechas no cuentan, y también alcanza a tus unidades y a las aliadas.
- **Munición:** un cohete por cada barra de carga llena; la barra se llena en unos 38 segundos, y más deprisa cerca de un [carro de suministros](supply-wagon.md).
- **[Enganchar](../commands/limber.md)** (5 segundos) lo prepara para moverse a velocidad 3; **[Emplazar](../commands/unlimber.md)** vuelve a montarlo. Enganchado no puede disparar.
- Una vez emplazado, las flechas solo le hacen una cuarta parte de su daño.

## Fuerte contra <!-- #strong-against -->

- **Formaciones apiñadas:** un solo cohete puede destrozar un bloque entero de hombres.
- **Objetivos muy acorazados:** el [Arcángel](michael.md), los gigantes, los elefantes y la [legión de no muertos](undead-legion.md) reciben el daño completo.
- **Edificios:** 580 de solidez al edificio en que impacta.

## Débil contra <!-- #weak-against -->

- **Caballería:** un [caballero](knight.md) le hace 24 por golpe, y el lanzacohetes no puede disparar a menos de 25 m ni huir mientras está emplazado.
- **Cadencia lenta:** un cohete cada 38 segundos.
- **Tus propias tropas** cerca del objetivo.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Cohetes de guerra](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Interrogar](../commands/interrogate.md)
- [Enganchar](../commands/limber.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Disparar cohete](../commands/fire-rocket.md)
- [Alto](../commands/halt.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Emplazar](../commands/unlimber.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Engánchalo](../commands/limber.md) para moverlo y [emplázalo](../commands/unlimber.md) para disparar; piensa bien dónde lo vas a poner.
- Dispara a las formaciones enemigas antes de que tus tropas lleguen al choque, nunca en pleno cuerpo a cuerpo.
- Protégelo de cerca: una vez emplazado no puede escapar.
