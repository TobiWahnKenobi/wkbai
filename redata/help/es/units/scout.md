---
title: Explorador
order: 10
translation-of: f238741e37e9
---

# Explorador

<!-- gen:icon -->
![Explorador](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 60 comida |
| Consumo de comida | 1 |
| Puntos de vida | 50 |
| Armadura | 5 (frente 1, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 4 cada 2 s |
| Velocidad | 8 |
| Campo de visión | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The scout explores. It is fast (speed 8) and sees 100 m (sight 20), the farthest of any foot or horse unit, but has only 50 hit points and a 4-point blow. Train it at the [Trading Post](../buildings/trading-post.md) for 60 food. It can climb mountain slopes that other units can't.

## Habilidades <!-- #abilities -->

- **[Reconnoitre](../commands/recon.md):** the scout explores on its own, heading for the enemy's least explored base. When an enemy tower, fort, gatehouse, Manor-type building, archer or light horseman first sees it, it backs off 100 m and tries another way, and it avoids places where it was scared. Below half health it goes home to heal if you have a Supply Wagon or Monastery.
- **[Stop Exploring](../commands/stop-recon.md)** hands it back to you.
- **Warnings:** when it is not exploring on its own, it sounds the alarm whenever it sees an enemy soldier. It can't see through a spy's disguise.
- **[Telescope](../upgrades/telescope.md):** after this research (100 gold at the [Observatory](../buildings/observatory.md)) a scout that stands still raises its telescope and sees twice as far, 200 m.

## Fuerte contra <!-- #strong-against -->

- Nothing in a fight.

## Débil contra <!-- #weak-against -->

- **Everything.** Light cavalry rates scouts as an ideal target and is faster.
- **Towers:** with 50 hit points it doesn't last long near one.
- The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make idle scouts flee.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Puesto comercial](../buildings/trading-post.md)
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
- [Tomar la carreta](../commands/take-cart.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reconocer el terreno](../commands/recon.md)
- [Dejar de explorar](../commands/stop-recon.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Send it off with [Reconnoitre](../commands/recon.md) early on to find where the enemy builds.
- With the Telescope, park scouts on hilltops near the enemy's approach as a cheap watch post.
- Leave one standing near your border to warn you of attacks.
