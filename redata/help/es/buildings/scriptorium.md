---
title: Scriptorium
order: 10
translation-of: 4a6a1ec14114
---

# Scriptorium

<!-- gen:icon -->
![Scriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 madera, 200 oro |
| Tiempo de construcción | 80 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 400 madera, 200 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El Scriptorium investiga el [fuego griego](../upgrades/greek-fire.md), la [pólvora](../upgrades/celestial-gunpowder.md), la [caza de brujas](../upgrades/malleus-maleficarum.md) y la bayoneta. Necesita una catedral y un observatorio, y convierte tu castillo en un palacio.

## Efecto <!-- #what-it-does -->

- **Investigación:** fuego griego, pólvora, caza de brujas y bayoneta (consulta la lista de abajo).
- **Palacio:** al terminarlo, tu castillo se convierte en un palacio: imperial si tu castillo es imperial; si no, renacentista ([las cinco sendas](../mechanics/alignment.md#the-five-paths)).

## Defensa <!-- #defence -->

- **Solidez:** 500.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 2,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](observatory.md)
- construir: [Catedral](cathedral-stone.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Fuego griego](../upgrades/greek-fire.md), [Pólvora](../upgrades/celestial-gunpowder.md), [Caza de brujas](../upgrades/malleus-maleficarum.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Con el [fuego griego](../upgrades/greek-fire.md), tus trabuquetes incendian los edificios.
