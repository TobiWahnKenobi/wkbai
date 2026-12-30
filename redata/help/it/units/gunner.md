---
title: Moschettiere
order: 10
translation-of: 45b44ca213fc
---

# Moschettiere

<!-- gen:icon -->
![Moschettiere](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 15 oro |
| Consumo di cibo | 1 |
| Punti vita | 50 |
| Armatura | 6 (fronte 2, fianchi 1, retro 0) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Attacco a distanza | 20 ogni 4,2 s, gittata 70 m |
| Danni agli edifici | 1 per proiettile |
| Velocità | 5,5 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The gunner fires a musket for 20 damage about every 4 seconds, out to 70 m. It costs 100 food and 15 gold at the [Barracks](../buildings/barracks-stone.md) and needs [Bombard Upgrade](../upgrades/gunpowder.md), [Gunpowder](../upgrades/celestial-gunpowder.md) or a [University](../buildings/university.md). It is hidden once you take a pure path (Statue of the Archangel or Wickerman). It has 50 hit points and armour 2 at the front.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Caserma](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (ricerca)](../upgrades/gunpowder.md) o [Polvere da sparo](../upgrades/celestial-gunpowder.md) o costruire: [Università](../buildings/university.md)
- Non sulle vie pure: il pulsante scompare appena costruisci uno di questi edifici: [Statua dell'Arcangelo](../buildings/michael-statue.md) o [L'Uomo di vimini](../buildings/wickerman.md).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Fuoco (proiettile)](../commands/fire-bullet.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fire (Bullet)](../commands/fire-bullet.md):** 20 damage, one shot every 3.4-5 s, range 70 m. It needs a clear line of sight: it does not fire over walls or hills.
- **Bullets go through arrow armour.** Siege engines, clerics and monsters that shrug off arrows take full damage from bullets.
- **Ammunition:** 16 shots. Ammunition comes back by itself at about 1 point a second, and faster within 25 m of a [Supply Wagon](supply-wagon.md) (50 m after [Logistics](../upgrades/logistics.md)).
- **[Skirmish](../commands/skirmish-mode.md):** steps back to 40 m from approaching enemies.
- **[Take Cart](../commands/take-cart.md).**
- The [Bayonet](../upgrades/upgrade-to-bayonet.md) research turns every gunner into a [Gunner (with Bayonet)](gunner-bayonet.md).

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Siege engines and clerics.** 15 a bullet to a mangonel, a bombard or a bishop, where an arrow does nothing.
- **Light troops**: 18 to an archer, 19 to a peasant or a javelin rider.
- **Armour, better than arrows do**: 8 to a knight's or a [Man-at-Arms](pikeman.md)'s front, against 3 for an arrow.

## Debole contro <!-- #weak-against -->

- **Archers**: the game rates archers better against gunners than the other way round, and archers can shoot over cover while the gunner needs a clear view.
- **Heavy cavalry.** A knight does 27 a blow: two blows. Heavy cavalry is rated well against all missile troops.
- **The heaviest armour**: 2 to a [Warrior of the Sun](pagan-pikeman.md), 1 to a [Behemoth](behemoth.md) or [Abaddon](abaddon.md).

## Consigli <!-- #tips -->

- Gunners are fragile (50 hit points): keep them behind a line.
- Use them against what arrows cannot hurt: engines, clerics and arrow-armoured monsters.
- Give them open ground; behind a hedge or a crest they will not fire.
