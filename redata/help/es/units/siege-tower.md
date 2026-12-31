---
title: Torre de asedio
order: 10
translation-of: cb16bbfa7590
---

# Torre de asedio

<!-- gen:icon -->
![Torre de asedio](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 madera |
| Tiempo de construcción | 30 s |
| Consumo de comida | 1 |
| Puntos de vida | 600 |
| Armadura | 5 (frente 15, costados 15, retaguardia 15) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Velocidad | 3,5 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La torre de asedio lleva soldados de a pie al otro lado de un muro. Un [zapador](sapper.md) la construye en 30 segundos. Tiene 600 puntos de vida, armadura 15 por todos lados mientras está cerrada y solo recibe una cuarta parte del daño de las flechas.

## Habilidades <!-- #abilities -->

- **[Arrimar la torre de asedio al muro](../commands/siege-tower-dock-with-wall.md):** señala un tramo de empalizada o de muro de piedra. La torre avanza hasta él, se abre y queda de cara al muro. Si otra torre ya ocupa ese tramo, elige el tramo libre más cercano a menos de 25 m.
- **Mientras está abierta** no puede moverse y su armadura baja a 5 por todos lados.
- **[Subir por la torre de asedio](../commands/scale-siege-tower.md):** tus soldados de a pie suben uno tras otro por la torre abierta y bajan unos 10 m más allá, al otro lado del muro. Pueden subir arqueros, cazadoras, mosqueteros, lanceros, hombres de armas, guerreras del alba, mercenarios, bárbaros, zapadores y también exploradores; los jinetes, no. Solo pueden usarla las tropas de su dueño.
- **[Cerrar la torre de asedio](../commands/close-siege-tower.md)** la cierra para que pueda volver a moverse.

## Fuerte contra <!-- #strong-against -->

- **Muros:** hace pasar a las tropas al otro lado sin derribarlos.

## Débil contra <!-- #weak-against -->

- **Cualquier ataque mientras está abierta** (armadura 5).
- **Armas de asedio pesadas:** piedras de trabuquete, cohetes y minas.
- No tiene un ataque propio digno de ese nombre (5 por golpe).

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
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
- [Arrimar la torre de asedio al muro](../commands/siege-tower-dock-with-wall.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Cerrar la torre de asedio](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Limpia el muro de defensores con tropas de tiro antes de enviar a tus hombres.
- Manda a los que suben en un flujo continuo y haz que se reúnan al otro lado del muro antes de luchar.
- Usa [Cerrar la torre de asedio](../commands/close-siege-tower.md) en cuanto hayan pasado las tropas, para que recupere su armadura.
