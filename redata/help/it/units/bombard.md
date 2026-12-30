---
title: Bombarda
order: 10
translation-of: 0060df1fe37a
---

# Bombarda

<!-- gen:icon -->
![Bombarda](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 100 legna, 50 oro |
| Consumo di cibo | 2 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,5, retro 0,5) |
| Attacco a distanza | 45 ogni 10 s, gittata 150 m |
| Danni agli edifici | 50 per proiettile |
| Velocità | 3,7 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The bombard is an early cannon: 45 damage (50 to buildings) every 10 seconds or so, from 20 m out to about 150 m. It needs [Bombard Upgrade](../upgrades/gunpowder.md) and is hidden once you take a pure path. It has only 100 hit points, armour 5 at the front and almost none behind, and starts on Hold Fire.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (ricerca)](../upgrades/gunpowder.md)
- Non sulle vie pure: il pulsante scompare appena costruisci uno di questi edifici: [Statua dell'Arcangelo](../buildings/michael-statue.md) o [L'Uomo di vimini](../buildings/wickerman.md).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Interrogare](../commands/interrogate.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Fuoco (bombarda)](../commands/fire-bombard.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fire (Bombard)](../commands/fire-bombard.md):** 45 damage and 50 structure damage, one shot every 8-12 s. It picks targets by itself out to about 140 m and fires from up to 150 m. It cannot hit anything closer than 20 m. Every unit within 8 m of the hit, yours included, takes a tenth of the damage.
- **Ammunition:** 3 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)). One shot takes about 43 s to come back on its own.
- **[Hold Fire](../commands/hold-fire.md):** it starts with fire held; give it [Fire at Will](../commands/fire-at-will.md) or a target.
- **Arrow armour:** arrows and javelins do only a quarter of their damage. It cannot climb slopes steeper than 30°.

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Towers, forts and buildings**: 50 structure a shot from outside their range.
- **Heavy targets.** A ball does 33 to a knight, 30 to an [Imperial Pikeman](man-at-arms.md) and still 20 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md), where arrows do nothing.
- **Archers**: their arrows do it nothing from the front.

## Debole contro <!-- #weak-against -->

- **Cavalry and anything that gets close.** Inside 20 m it cannot fire; a knight does 24 a blow and it has 100 hit points. Every kind of cavalry and infantry is rated well against it.
- **Gunners**: 15 a bullet.

## Consigli <!-- #tips -->

- Shell towers and forts from a safe distance.
- Bring a [Supply Wagon](supply-wagon.md): three shots go fast, and refilling alone is slow.
- Guard it with pikes or spears against cavalry.
