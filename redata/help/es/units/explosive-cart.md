---
title: Carreta explosiva
order: 10
translation-of: d9694f37b101
---

# Carreta explosiva

<!-- gen:icon -->
![Carreta explosiva](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 50 oro |
| Consumo de comida | 3 |
| Puntos de vida | 200 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 10 cada 2 s |
| Velocidad | 5 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La carreta explosiva es una bomba con ruedas: llévala junto a un objetivo y [detónala](../commands/trigger-explosives.md). Cuesta 200 de comida y 50 de oro en la [armería](../buildings/armoury-stone.md) y necesita un [observatorio](../buildings/observatory.md). Tiene 200 puntos de vida y armadura contra flechas, pero ningún ataque.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](../buildings/observatory.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Detonar](../commands/trigger-explosives.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Detonar](../commands/trigger-explosives.md):** enciende una mecha de 30 segundos; la barra de carga lleva la cuenta atrás. Mientras arde la mecha, la carreta acelera de 5 a 8. Después explota y desaparece.
- **La explosión** alcanza a todas las unidades y todos los edificios a menos de 30 m, incluidos los tuyos, a través de cualquier armadura: hasta 480 puntos de vida y 300 de solidez justo al lado, y cada vez menos hasta llegar a nada a los 30 m. El círculo que aparece al seleccionarla es de solo 20 m.
- **Las flechas incendiarias** de arqueros o brulotes la hacen explotar al instante, dos de cada tres veces, esté encendida o no.
- **En un barco:** si explota a bordo de una [coca](cog.md), la coca también queda destruida.
- **Armadura contra flechas:** las flechas y las jabalinas solo le hacen una cuarta parte de su daño.

## Fuerte contra <!-- #strong-against -->

- **Puertas fortificadas, muros y edificios**: 300 de solidez en el centro.
- **Formaciones apiñadas**: 480 en el centro matan a cualquiera, salvo a los monstruos más grandes.

## Débil contra <!-- #weak-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Que la alcancen por el camino.** Un caballero le hace 24 por golpe, y no puede defenderse.
- **Las flechas incendiarias**, que pueden hacerla volar en medio de tus propias tropas.

## Consejos <!-- #tips -->

- Enciende la mecha unos 30 s antes de que llegue al objetivo, y mantén a tus tropas a más de 30 m.
- Úsala contra puertas fortificadas y formaciones apiñadas.
- Mantenla lejos de los arqueros enemigos que tengan flechas incendiarias.
