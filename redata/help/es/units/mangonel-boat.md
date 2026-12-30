---
title: Carraca
order: 10
translation-of: bbc892ecab4a
---

# Carraca

<!-- gen:icon -->
![Carraca](game:interface/icons/characters/unaligned_Mangonel_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera, 70 oro |
| Consumo de comida | 3 |
| Puntos de vida | 600 |
| Armadura | 15 (frente 19, costados 19, retaguardia 19) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 35 cada 8 s, alcance 150 m |
| Daño a edificios | 25 por proyectil |
| Velocidad | 6 |
| Campo de visión | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La carraca es un barco de guerra con catapulta: 600 puntos de vida, armadura 19 por todos lados y piedras de 35 de daño (25 contra edificios) cada 8 segundos más o menos, con un alcance de 15 a 150 m. Se construye en el [puerto](../buildings/dock-wood.md) por 600 de madera y 70 de oro. No lleva pasajeros.

## Habilidades <!-- #abilities -->

- **[Fuego (mangonel)](../commands/fire-mangonel.md):** nunca se queda sin piedras. Cada piedra hiere además a todas las unidades a menos de 8 m del punto de impacto, también a las tuyas y a las de tus aliados: les hace una décima parte de su daño, menos la armadura de cada una.
- **[Reparar (en el puerto)](../commands/docking.md):** en un puerto tuyo o de un aliado, una carraca dañada recupera 10 puntos de vida por segundo, a cambio de 1 de madera cada vez, hasta quedar como nueva.

## Fuerte contra <!-- #strong-against -->

- **Edificios y tropas en la costa**, desde 150 m, fuera del alcance de casi todas las torres.
- **Arqueros en tierra:** las flechas pueden poco contra una armadura de 19.

## Débil contra <!-- #weak-against -->

- **Fuego enemigo desde cerca:** no puede alcanzar nada que esté a menos de 15 m.
- Es mala luchadora en el abordaje: su propio golpe cuerpo a cuerpo es de 20.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Puerto](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Arcanum](../buildings/arcanum.md) o construir: [Armería](../buildings/armoury-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Fuego (mangonel)](../commands/fire-mangonel.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Reparar (en el puerto)](../commands/docking.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Úsala para machacar los edificios de la costa desde fuera de su alcance.
- Entre un ataque y otro, llévala a un puerto para repararla.
- Cuidado con el daño en área cuando tus propias tropas luchen en la playa.
