---
title: Trabuquete
order: 10
translation-of: a4452e819bf2
---

# Trabuquete

<!-- gen:icon -->
![Trabuquete](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 500 madera |
| Tiempo de construcción | 40 s |
| Consumo de comida | 2 |
| Puntos de vida | 300 |
| Armadura | 5 (frente 5, costados 5, retaguardia 5) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Ataque a distancia | 75 cada 12 s, alcance 160 m |
| Daño a edificios | 65 por proyectil |
| Velocidad | 2 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El trabuquete es una enorme catapulta de asedio: piedras de 75 de daño (65 contra edificios) cada 12 segundos más o menos, con un alcance de 20 a 160 m. Un [zapador](sapper.md) lo construye por 200 de comida y 500 de madera tras investigar [Trabuquete](../upgrades/trebuchet.md) en el [observatorio](../buildings/observatory.md); tarda 40 segundos en construirlo. Un trabuquete construido así tiene 400 puntos de vida (los 300 de la tabla son de otra versión que hay en los datos del juego), armadura 5 por todos lados y **no puede moverse**.

![Un trabuquete lanzando piedras a una torre enemiga](shot:gamedata-trebuchet)

## Habilidades <!-- #abilities -->

- **[Fuego (trabuquete)](../commands/fire-trebuchet.md):** no se acerca a un objetivo que esté fuera de alcance ni dispara a nada que esté a menos de 20 m. Cada piedra hiere además a todas las unidades a menos de 8 m del punto de impacto, también a las tuyas y a las de tus aliados: les hace una décima parte de su daño, menos la armadura de cada una.
- **Munición:** con la barra de carga llena tiene cuatro piedras; la barra recupera alrededor de 1 punto por segundo, y mucho más deprisa cerca de un [carro de suministros](supply-wagon.md). Por eso, tras las cuatro primeras, lanza más o menos una piedra cada 33 segundos.
- **[Fuego griego](../upgrades/greek-fire.md) y [Proyectiles explosivos](../upgrades/grapeshot.md):** tras estas investigaciones lanza ollas incendiarias o metralla, un disparo por cada barra llena. El fuego griego incendia los edificios a menos de 10 m.
- Las flechas solo le hacen una cuarta parte de su daño.
- Si eliminas un trabuquete, recuperas la mitad de su madera y su comida, menos si está dañado.

## Fuerte contra <!-- #strong-against -->

- **Torres, fuertes y muros:** con sus 160 m de alcance dispara desde más lejos que ellos.
- **Otras máquinas de asedio**, el objetivo preferido de las armas de asedio en este juego.
- **Tropas concentradas:** 67 por piedra a un [lancero](spearman.md) de frente, 60 a un [piquero imperial](man-at-arms.md).

## Débil contra <!-- #weak-against -->

- **Caballería:** un [caballero](knight.md) le hace 24 por golpe, y el trabuquete no puede huir ni disparar de cerca.
- **Mosqueteros:** las balas le hacen 15 por disparo.
- **Los lanzacohetes** (200 m) lo superan en alcance, y los trabuquetes enemigos lo igualan.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Trabuquete](../upgrades/trebuchet.md)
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
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Fuego (trabuquete)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Su alcance le permite destruir torres y fuertes sin ponerse a tiro.
- Una vez construido no puede moverse: haz que el zapador lo construya donde vayas a usarlo, a menos de 160 m del objetivo.
- Deja lanceros con él; está indefenso ante los jinetes.
