---
title: Castillo pagano
order: 10
translation-of: e65965e7b636
---

# Castillo pagano

<!-- gen:facts -->
```facts
blueprint: Castle_Pagan
```

<!-- facts:static -->
| | |
|---|---|
| Solidez (estado del edificio) | 2000 |
| Ataque a distancia | 15 por flecha |
| Coste de reparación | 750 madera, 150 oro |
| Campo de visión | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El castillo pagano es el tercer nivel de tu casa señorial. El torreón se convierte por sí solo en este castillo cuando terminas un templo de la Luna. Tiene una solidez de 2000 y abre el tercer nivel de investigaciones de la herrería; con un castillo puedes además construir otra casa señorial.

## Efecto <!-- #what-it-does -->

- **Arqueros propios:** dentro viven cuatro arqueros. Cada 5 segundos más o menos, cada uno dispara una flecha. El alcance es el campo de visión del edificio (10, unos 50 m, un poco más desde un terreno elevado). Solo apuntan a unidades enemigas, nunca a edificios: a la más cercana, con un objetivo por cada dos disparos. Las flechas causan 15 de daño, más si el objetivo está más abajo (hasta el doble), y las [armas de infantería ligera](../upgrades/light-infantry-iron-tipped-weapon.md) de la herrería les dan más fuerza.
- **Refugio para los campesinos:** 50 plazas. [Refugio (tocar la campana)](../commands/ring-bell.md) envía a cada campesino al más cercano de tus edificios con sitio a menos de 200 m; [Refugio (llamar a los campesinos)](../commands/recall-peasants.md) los devuelve al trabajo que dejaron. A los soldados no se les puede ordenar que entren (solo Artos puede). Tras investigar la [ballesta](../upgrades/crossbow.md), disparan todos los que están dentro, incluidos los campesinos refugiados.
- **Almacena mercancías:** los campesinos y las carretas entregan aquí, directamente en tus reservas. Si un enemigo destruye el edificio, se lleva una parte de tus reservas ([sacos y pérdidas](../mechanics/resources.md#sacks-and-losses)).
- **Milicia:** [Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md) arma a todos los campesinos de una vez; [Devolver a toda la milicia al campo](../commands/demob-all-militia.md) los manda de vuelta al trabajo.
- **Munición:** tus arqueros, mosqueteros, máquinas de asedio y demás tropas que gastan munición, y también los de tus aliados, recuperan 10 cada 5 segundos más o menos mientras estén a menos de 25 m del edificio; a menos de 50 m con la [logística](../upgrades/logistics.md).
- **Al caer:** por debajo del 10 % de su solidez, todos los que están dentro salen corriendo ilesos.

## Defensa <!-- #defence -->

- **Solidez:** 2000.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 0,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Procede de:** construir: [Templo de la Luna](black-mass.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Campesino](../units/peasant.md), [Carreta](../units/cart.md)
- **Construirlo desbloquea:** [Casa señorial](manor.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Atacar (fuerte)](../commands/fort-attack.md)
- [Sacar la guarnición](../commands/ungarrison.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Refugio (tocar la campana)](../commands/ring-bell.md)
- [Refugio (llamar a los campesinos)](../commands/recall-peasants.md)
- [Reclutar a todos los campesinos en la milicia](../commands/conscript-all-peasants.md)
- [Devolver a toda la milicia al campo](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Usa [Refugio (tocar la campana)](../commands/ring-bell.md) para poner a salvo a los campesinos durante un saqueo.
- Una segunda [casa señorial](manor.md) en otro lugar te da otro sitio donde entrenar campesinos y almacenar mercancías; además reparte tus reservas, así que perder una residencia te cuesta menos.
