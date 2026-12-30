---
title: Coca
order: 10
translation-of: 11258b803fbc
---

# Coca

<!-- gen:icon -->
![Coca](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 25 comida, 150 madera, 10 oro |
| Consumo de comida | 1 |
| Puntos de vida | 700 |
| Armadura | 5 (frente 25, costados 10, retaguardia 5) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Velocidad | 6 |
| Campo de visión | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La coca es el barco de transporte: lleva tropas, carretas y máquinas por el agua y puede transportar mercancías entre puertos. Tiene 700 puntos de vida y armadura 25 en la proa, 10 en los costados y 5 en la popa, y ningún arma. Cuesta 25 de comida, 150 de madera y 10 de oro en el [puerto](../buildings/dock-wood.md).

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
- [Entregar recursos (coca, puerto de destino)](../commands/cog-set-up-drop-off-dock.md)
- [Reparar (en el puerto)](../commands/docking.md)
- [Embarcar a la siguiente unidad seleccionada](../commands/pick-up-passenger.md)
- [Desembarcar](../commands/unload-passengers.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Pasajeros.** Caben 40: un soldado o un jinete cuenta como 1, una carreta como 3, y un ariete, una bombarda o una carreta explosiva como 5. Los demás barcos, el Arcángel y Abadón no pueden subir a bordo.
  - **[Subir a bordo](../commands/board-vessel.md)** (en la unidad) o **[Embarcar a la siguiente unidad seleccionada](../commands/pick-up-passenger.md)** (en la coca): las unidades embarcan a menos de 6 m; la coca espera a los que van a embarcar hasta a 40 m de distancia.
  - **[Desembarcar](../commands/unload-passengers.md):** cada pasajero baja en la tierra más cercana. La coca debe estar junto a un terreno por el que las tropas puedan caminar.
  - **Hundimiento.** Si la coca se hunde en alta mar, todos los que van a bordo se ahogan; cerca de la orilla, llegan a tierra.
- **[Entregar recursos (coca, puerto de destino)](../commands/cog-set-up-drop-off-dock.md):** una línea de suministro por mar. La coca espera en tu puerto hasta que haya 50 mercancías o más, carga hasta 500, las lleva al almacén de ultramar del puerto (o a tu puerto más cercano que tenga camino al palacio) y vuelta a empezar.
- **[Reparar (en el puerto)](../commands/docking.md):** a menos de 25 m de tu puerto se repara a razón de 10 puntos de vida por segundo, a cambio de 1 de madera por segundo.

## Fuerte contra <!-- #strong-against -->

- Nada: no tiene ataque.

## Débil contra <!-- #weak-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Barcos de guerra.** La bala de una [galeaza](bombard-boat.md) le hace 25 en la proa y 40 en el costado; un [brulote](fire-boat.md) le hace 20 por flecha en el costado, tres flechas cada 2 s.
- **Carretas explosivas a bordo**: si una explota, la coca queda destruida.

## Consejos <!-- #tips -->

- Despeja el agua con barcos de guerra antes de enviar una coca cargada.
- Vuelve la proa hacia el enemigo: armadura 25 en el frente, frente a 10 en los costados.
- Desembarca a las tropas donde la orilla sea llana y abierta, o no podrán bajar.
