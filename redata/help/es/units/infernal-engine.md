---
title: Gusano de la muerte
order: 10
translation-of: 5f4770f7e4b0
---

# Gusano de la muerte

<!-- gen:icon -->
![Gusano de la muerte](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 comida, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 500 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 70 cada 5 s, alcance 60 m |
| Daño a edificios | 60 por proyectil |
| Velocidad | 3,5 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The DeathWyrm is the Pagan war machine from the [Henge](../buildings/henge.md): 500 hit points and three ranged attacks, a stone that hits for 70 (60 to buildings), a poison cloud and a patch of slime. It costs 400 food and 50 gold. It is slow (speed 3.5), has armour 5 at the front and almost none behind, and does not fire on its own until you tell it to.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Gusano de la muerte](../upgrades/infernal-engine.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Escupir cálculo biliar](../commands/spit-projectile.md)
- [Arrojar bilis venenosa](../commands/poison-bile.md)
- [Lanzar babas](../commands/squirt-ichor.md)
- [Reponer munición](../commands/resupply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

All three attacks reach 60 m and draw on a charge bar of 60 that starts empty and refills by itself at about 1 point a second.

- **[Spit Gallstone](../commands/spit-projectile.md):** 2 charge a shot. 70 damage and 60 structure damage, minus armour. Every unit within 8 m of the hit, yours included, takes a tenth of that.
- **[Squirt Poison Bile](../commands/poison-bile.md):** 30 charge. Every unit within 15 m of where it lands, of any side, loses 10 hit points every 3 s, 8 times (up to 80 in about 24 s).
- **[Squirt Slime](../commands/squirt-ichor.md):** 50 charge. A 15 m patch where everyone loses 2 hit points a second and slows to a crawl (speed 1) for about 31 s.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Everything at range.** 70 a stone: 58 against a knight, 55 against an [Imperial Pikeman](man-at-arms.md).
- **Blobs of troops.** Poison bile and slime hit whole formations, through armour, and the slime holds them in place for your other weapons.
- **Buildings**: 60 structure damage a stone.

## Débil contra <!-- #weak-against -->

- **Cavalry and fast troops.** Every kind of cavalry is rated very well against it; a knight does 24 a blow from the front and 28 from behind.
- **Archers and gunners**: it has no arrow armour, so an arrow does 10 and a bullet 15.
- **Your own troops near the target**: bile and slime hurt your units as much as the enemy's.

## Consejos <!-- #tips -->

- Keep it behind your line and order it to fire; it waits for orders.
- Slime a formation, then shoot it with stones while it crawls.
- Keep your own troops out of the bile and slime.
