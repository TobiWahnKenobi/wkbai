---
title: Verme della morte
order: 10
translation-of: 5f4770f7e4b0
---

# Verme della morte

<!-- gen:icon -->
![Verme della morte](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 400 cibo, 50 oro |
| Consumo di cibo | 2 |
| Punti vita | 500 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 70 ogni 5 s, gittata 60 m |
| Danni agli edifici | 60 per proiettile |
| Velocità | 3,5 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The DeathWyrm is the Pagan war machine from the [Henge](../buildings/henge.md): 500 hit points and three ranged attacks, a stone that hits for 70 (60 to buildings), a poison cloud and a patch of slime. It costs 400 food and 50 gold. It is slow (speed 3.5), has armour 5 at the front and almost none behind, and does not fire on its own until you tell it to.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Cerchio di pietre](../buildings/henge.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Verme della morte](../upgrades/infernal-engine.md)
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](../buildings/church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Sputare un calcolo](../commands/spit-projectile.md)
- [Spruzzare bile velenosa](../commands/poison-bile.md)
- [Spruzzare melma](../commands/squirt-ichor.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

All three attacks reach 60 m and draw on a charge bar of 60 that starts empty and refills by itself at about 1 point a second.

- **[Spit Gallstone](../commands/spit-projectile.md):** 2 charge a shot. 70 damage and 60 structure damage, minus armour. Every unit within 8 m of the hit, yours included, takes a tenth of that.
- **[Squirt Poison Bile](../commands/poison-bile.md):** 30 charge. Every unit within 15 m of where it lands, of any side, loses 10 hit points every 3 s, 8 times (up to 80 in about 24 s).
- **[Squirt Slime](../commands/squirt-ichor.md):** 50 charge. A 15 m patch where everyone loses 2 hit points a second and slows to a crawl (speed 1) for about 31 s.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it.

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Everything at range.** 70 a stone: 58 against a knight, 55 against an [Imperial Pikeman](man-at-arms.md).
- **Blobs of troops.** Poison bile and slime hit whole formations, through armour, and the slime holds them in place for your other weapons.
- **Buildings**: 60 structure damage a stone.

## Debole contro <!-- #weak-against -->

- **Cavalry and fast troops.** Every kind of cavalry is rated very well against it; a knight does 24 a blow from the front and 28 from behind.
- **Archers and gunners**: it has no arrow armour, so an arrow does 10 and a bullet 15.
- **Your own troops near the target**: bile and slime hurt your units as much as the enemy's.

## Consigli <!-- #tips -->

- Keep it behind your line and order it to fire; it waits for orders.
- Slime a formation, then shoot it with stones while it crawls.
- Keep your own troops out of the bile and slime.
