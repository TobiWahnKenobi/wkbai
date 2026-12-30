---
title: Puerta de la muralla
order: 10
translation-of: aa5c5ff63a69
---

# Puerta de la muralla

<!-- gen:facts -->
```facts
blueprint: Celestial Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera |
| Tiempo de construcción | 20 s |
| Solidez (estado del edificio) | 900 |
| Campo de visión | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La puerta de la muralla es la entrada de una muralla: solidez 900. Se abre para tus propias unidades y, cerrada, corta el paso.

## Efecto <!-- #what-it-does -->

- **Una puerta en el muro.** Abierta ([Abrir](../commands/open-celestial-gatehouse.md)), tus tropas la cruzan; cerrada ([Cerrar](../commands/close-celestial-gatehouse.md)), corta el paso igual que el muro.
- **No dispara** ni admite guarnición. Convierte en torres los tramos de muro contiguos para cubrirla.

## Defensa <!-- #defence -->

- **Solidez:** 900.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
- **Procede de:** [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada nuevo: no entrena unidades ni ofrece investigaciones.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Abrir (puerta de la muralla)](../commands/open-celestial-gatehouse.md)
- [Cerrar (puerta de la muralla)](../commands/close-celestial-gatehouse.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Mantenla cerrada cuando el enemigo ande cerca.
- Convierte los tramos de ambos lados en torres de la muralla.
