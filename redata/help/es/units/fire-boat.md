---
title: Brulote
order: 10
translation-of: 7a6e6c8c6365
---

# Brulote

<!-- gen:icon -->
![Brulote](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 200 madera |
| Consumo de comida | 2 |
| Puntos de vida | 70 |
| Armadura | 10 (frente 1, costados 1, retaguardia 1) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 30 cada 2 s, alcance 35 m |
| Daño a edificios | 5 por proyectil |
| Velocidad | 10 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El brulote es un barco rápido (velocidad 10) pero endeble, con 70 puntos de vida y armadura 1, que cubre de flechas encendidas los barcos y la orilla: tres cada 2 segundos, de 30 de daño cada una. Cuesta 100 de comida y 200 de madera en el [puerto](../buildings/dock-wood.md).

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

- **[Salva de flechas incendiarias](../commands/arrow-boat-attack.md):** cada 2 s dispara 3 flechas encendidas a los enemigos a menos de 35 m: 30 de daño y 5 de daño estructural cada una. No son flechas corrientes, así que la armadura contra flechas no sirve contra ellas. No incendian los edificios, pero pueden hacer explotar una [carreta explosiva](explosive-cart.md).
- **[Reparar (en el puerto)](../commands/docking.md):** a menos de 25 m de tu puerto se repara a razón de 10 puntos de vida por segundo, a cambio de 1 de madera por segundo.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Barcos a corta distancia.** 22 por flecha a un [corsario](arrow-boat.md), 20 al costado de una [coca](cog.md) y 8 incluso a una [galeaza](bombard-boat.md), tres flechas cada 2 s.
- **Tropas en la orilla**, incluidas las máquinas de asedio y los clérigos con armadura contra flechas: 18 al frente de un caballero, 25 al de un mangonel.

## Débil contra <!-- #weak-against -->

- **Corsarios.** Una andanada de tres virotes (25 cada uno) lo hunde.
- **Todo lo que devuelva los disparos**: 70 puntos de vida aguantan dos balas de galeaza o cinco flechas.
- **El alcance**: con 35 m tiene que acercarse mucho.

## Consejos <!-- #tips -->

- Manda varios a la vez: queman deprisa y mueren deprisa.
- Aprovecha su velocidad para acercarte a las galeazas y las cocas, y mantente lejos de los corsarios.
