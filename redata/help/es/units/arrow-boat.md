---
title: Corsario
order: 10
translation-of: 84496ca1d322
---

# Corsario

<!-- gen:icon -->
![Corsario](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 400 madera |
| Consumo de comida | 3 |
| Puntos de vida | 300 |
| Armadura | 10 (frente 8, costados 8, retaguardia 8) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 26 cada 4 s, alcance 70 m |
| Velocidad | 8 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El corsario es un barco de guerra lleno de arqueros: 300 puntos de vida, armadura 8 por todos lados y andanadas de tres virotes de 26 cada uno. Cuesta 100 de comida y 400 de madera en el [puerto](../buildings/dock-wood.md). Nunca se queda sin virotes.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Puerto](../buildings/dock-wood.md)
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
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Salva de flechas incendiarias](../commands/arrow-boat-attack.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Reparar (en el puerto)](../commands/docking.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Salva de flechas incendiarias](../commands/arrow-boat-attack.md):** por su cuenta dispara 3 virotes cada 4 s contra las 3 unidades enemigas más cercanas, como máximo, a menos de 70 m. Si le das un objetivo, le clava los 3 virotes cada 5 s.
- Sus virotes cuentan como flechas: lo que tenga armadura contra flechas solo recibe una cuarta parte.
- **[Reparar (en el puerto)](../commands/docking.md):** a menos de 25 m de tu puerto se repara a razón de 10 puntos de vida por segundo, a cambio de 1 de madera por segundo.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Brulotes.** Tres virotes hacen 25 cada uno a los 70 puntos de vida de un brulote: una andanada lo hunde.
- **Tropas en la orilla.** 24 por virote a un arquero, 14 a un caballero, y de tres en tres.
- **Cocas por el costado** (16 por virote) y todo lo que no tenga armadura.

## Débil contra <!-- #weak-against -->

- **[Galeazas](bombard-boat.md)**: su armadura 22 solo deja pasar 4 de cada virote, mientras que cada bala de la galeaza hace 42.
- **Máquinas de asedio y clérigos en la orilla**, con su armadura contra flechas.
- **Brulotes en masa**, si no puede hundirlos antes: cada uno le hace 22 por flecha, tres flechas cada 2 s.

## Consejos <!-- #tips -->

- Despeja los barcos enemigos y las tropas de la orilla antes de que desembarquen tus cocas.
- Úsalo para cazar brulotes; deja las galeazas para las tuyas.
- Entre combate y combate, mándalo a repararse al puerto.
