---
title: Puerta de la empalizada
order: 10
translation-of: ae471a0b742f
---

# Puerta de la empalizada

<!-- gen:icon -->
![Puerta de la empalizada](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La puerta de la empalizada es la entrada de una empalizada de madera. Tus unidades pasan cuando está abierta; ciérrala para dejar fuera al enemigo.

## Efecto <!-- #what-it-does -->

- **Una puerta en el muro.** Abierta ([Abrir (puerta de la empalizada)](../commands/open-stockade-gatehouse.md)), tus tropas la cruzan; cerrada ([Cerrar (puerta de la empalizada)](../commands/close-stockade-gatehouse.md)), corta el paso igual que el muro.
- **No dispara** ni admite guarnición. Convierte en torres los tramos de muro contiguos para cubrirla.

## Defensa <!-- #defence -->

- **Solidez:** 50. Es más débil que la valla que la rodea: es lo primero a por lo que van los atacantes.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Abrir (puerta de la empalizada)](../commands/open-stockade-gatehouse.md)
- [Cerrar (puerta de la empalizada)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Se maneja con [Abrir (puerta de la empalizada)](../commands/open-stockade-gatehouse.md) y [Cerrar (puerta de la empalizada)](../commands/close-stockade-gatehouse.md).
