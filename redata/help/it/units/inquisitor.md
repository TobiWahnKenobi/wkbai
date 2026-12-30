---
title: Inquisitore
order: 10
translation-of: 3bec3818ffc0
---

# Inquisitore

<!-- gen:icon -->
![Inquisitore](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 50 oro |
| Consumo di cibo | 6 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Attacco a distanza | 30 ogni 5 s, gittata 70 m |
| Danni agli edifici | 25 per proiettile |
| Velocità | 4 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The inquisitor is the Imperial witch hunter from the [Cathedral](../buildings/cathedral-stone.md). He burns heretics, exorcises and banishes demons, and throws holy fire at enemies from 70 m. He has 100 hit points, armour 5 at the front and arrow armour.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Cattedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Statua dell'Arcangelo](../buildings/michael-statue.md)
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
- [Bruciare un eretico](../commands/burn-heretic.md)
- [Esorcizzare i demoni](../commands/exorcism.md)
- [Scacciare il demone](../commands/banish.md)
- [Interrogare](../commands/interrogate.md)
- [Fiamma sacra](../commands/holy-fire.md)
- [Pregare](../commands/pray-at-church.md)
- [Pregare per la rettitudine](../commands/pray-for-righteousness.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

His powers use his own charge bar of 90, which fills by itself at about 1 point a second. Supply Wagons do not fill it.

- **[Holy Flame](../commands/holy-fire.md):** 15 charge a shot, so 6 shots from full. About one shot every 5 s, range 70 m, a clear line of sight needed. 30 damage and 25 structure damage; units within 8 m of the hit take a tenth. **Against demons it does double damage.**
- **[Exorcise Demons](../commands/exorcism.md):** 15 charge, 70 m, on a demon only. 200 damage, shared among the demons of that player within 10 m of the target: a lone demon takes all 200.
- **[Banish Demon](../commands/banish.md):** 50 m, needs at least 20 charge. It costs 1 charge for every 17 hit points the demon has left; if you have enough, the demon is sent back to its owner's palace.
- **[Burn a Heretic](../commands/burn-heretic.md):** walks up to a peasant preaching heresy and burns him.
- **[Pray](../commands/pray-at-church.md)** at a Church (piety 4: worshippers bring back more) and **[Pray for Righteousness](../commands/pray-for-righteousness.md)** at a Cathedral, which fills the pool for the [Bishop](bishop.md)'s acts of God, about 0.9 a second per inquisitor.

Demons are the Gibbering Horde, Succubus, High Priestess, Arch Druid, Spider Demon, DeathWyrm, Fomorian Beast, the elementals, the Behemoth and Abaddon.

## Forte contro <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Pagan magic users and monsters.** Holy flame does 58 to an [Arch Druid](arch-druid.md) or a Spider Demon, 55 to a [Succubus](succubus.md) or a [High Priestess](high-priestess.md), 35 even to a Behemoth or Abaddon. An exorcism does up to 200.
- **Archers**: his arrow armour means an arrow does him nothing from the front. The game rates him well against archers and siege engines.

## Debole contro <!-- #weak-against -->

- **Ordinary soldiers.** Against a knight his holy flame does only 18, and he has 100 hit points: a knight does him 24 a blow, a bullet 15.
- **Running dry**: 6 shots, then about 15 s for each new one.

## Consigli <!-- #tips -->

- Send inquisitors after enemy succubi, druids, priestesses and monsters; that is where they pay.
- Save an exorcism for the biggest demon, or for a tight group of them.
- Keep heavy infantry in front of him; he cannot hold a line.
