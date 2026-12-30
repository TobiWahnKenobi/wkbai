---
title: Contadino
order: 10
translation-of: cd5a37419540
---

# Contadino

<!-- gen:icon -->
![Contadino](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 cibo |
| Punti vita | 80 |
| Armatura | 5 (fronte 1, fianchi 0, retro 0) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 4 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The peasant is the worker of your town. Peasants gather food, wood, stone and gold, carry it to a store (10 at a time), put up every building and repair what is damaged. At 50 food each they are cheap, and they cost no food upkeep, but with 80 hit points, armour 1 at the front and none elsewhere and a 5-point blow they die quickly to any soldier.

![Peasants chopping wood and farming](shot:gamedata-peasants-at-work)

## Abilità <!-- #abilities -->

- **[Conscript Peasant into Militia](../commands/convert-to-militia.md):** the peasant walks to your nearest Manor or Village and becomes [Militia](militia.md), at no cost.
- **[Extinguish Fire](../commands/extinguish.md):** peasants put out your burning buildings, two at most on each; a peasant picks the nearest fire within 70 m and then goes on to repair the building.
- **[Repair (Character)](../commands/repair-character.md):** mends your siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Wickerman Sacrifice](../commands/wickerman-sacrifice.md):** for a Pagan rite that needs victims, the peasant dances to its death; each one adds 10 to the rite.
- **Panic:** a peasant that is hurt, and not under an attack order, runs 15 m away from its attacker.
- **Danger from magic:** an enemy [Succubus](succubus.md) can possess a peasant and turn it into a heretic, whose preaching makes nearby peasants stop work. A [Priest](priest.md) ends it with [Burn a Heretic](../commands/burn-heretic.md).

## Forte contro <!-- #strong-against -->

- Nothing. A peasant fights only to defend itself.

## Debole contro <!-- #weak-against -->

- **Everything.** Light cavalry and raiders are the worst: a [Vandavar Barbarian](vandavar.md) kills one in four blows, and kills of loaded workers hand their goods to the raider.
- The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make peasants flee on sight.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Castello imperiale](../buildings/castle-celestial.md), [Castello pagano](../buildings/castle-pagan.md), [Castello rinascimentale](../buildings/castle-tech.md), [Maniero](../buildings/manor.md), [Mastio imperiale](../buildings/keep-celestial.md), [Mastio pagano](../buildings/keep-pagan.md), [Mastio rinascimentale](../buildings/keep-tech.md), [Palazzo imperiale](../buildings/palace-celestial.md), [Palazzo pagano](../buildings/palace-pagan.md), [Palazzo rinascimentale](../buildings/palace-tech.md), [Villaggio](../buildings/village-wood.md)
- **Proviene da:** [Rimandare nei campi](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruisce:** [Maniero](../buildings/manor.md), [Magazzino](../buildings/warehouse-stone.md), [Villaggio](../buildings/village-wood.md), [Fattoria normale](../buildings/standard-farm.md), [Bottega](../buildings/shop-stone.md), [Banca](../buildings/bank.md), [Caserma](../buildings/barracks-stone.md), [Fantoccio da addestramento](../buildings/training-dummy.md), [Scuderia](../buildings/stables.md), [Armeria](../buildings/armoury-stone.md), [Porto](../buildings/dock-wood.md), [Stazione commerciale](../buildings/trading-post.md), [Taverna](../buildings/tavern-wood.md), [Sala dei guerrieri](../buildings/hall-of-warriors.md), [Fucina](../buildings/blacksmith.md), [Albero di maggio](../buildings/maypole.md), [Sede delle gilde](../buildings/guildhall-stone.md), [Chiesa](../buildings/church-stone.md), [Bosco sacro](../buildings/temple.md), [Mulino a vento](../buildings/windmill.md), [Segheria](../buildings/sawmill.md), [Monastero](../buildings/monastery.md), [Tempio della Luna](../buildings/black-mass.md), [Osservatorio](../buildings/observatory.md), [Cattedrale](../buildings/cathedral-stone.md), [L'Uomo di vimini](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Università](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Statua dell'Arcangelo](../buildings/michael-statue.md), [Torre di guardia](../buildings/watch-tower.md), [Forte](../buildings/fort-wood.md), [Fortezza santa](../buildings/fort-stone.md), [Porta della palizzata](../buildings/stockade-gatehouse-closed.md), [Porta delle mura fortificate](../buildings/unaligned-gatehouse-closed.md), [Porta delle mura merlate](../buildings/technological-gatehouse-closed.md), [Porta dei bastioni](../buildings/celestial-gatehouse-closed.md), [Palizzata](../buildings/stockade.md), [Mura fortificate](../buildings/unaligned-wall.md), [Mura merlate](../buildings/technological-wall.md), [Bastioni](../buildings/celestial-wall.md)
- **Può trasformarsi in, o far apparire:** [Milizia](militia.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Spegnere l'incendio](../commands/extinguish.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Riparare (unità)](../commands/repair-character.md)
- [Terminare l'edificio](../commands/finish-building.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Arruolare contadini nella milizia](../commands/convert-to-militia.md)
- [Raccogliere materiali](../commands/chop-tree.md)
- [Estrarre pietra](../commands/mine.md)
- [Estrarre oro](../commands/mine-gold.md)
- [Coltivare](../commands/farm.md)
- [Commerciare alla bottega](../commands/shop.md)
- [Raccogliere il sacco di risorse (contadino)](../commands/peasant-pick-up-sack.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Sacrificio all'Uomo di vimini](../commands/wickerman-sacrifice.md)
- [Costruire](../commands/build.md)
- [Riparare](../commands/repair.md)
- [Terminare il muro](../commands/finish-wall.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Keep the Manor and Villages training peasants early on: more workers means more of everything later.
- When raiders come, [ring the Manor's bell](../commands/ring-bell.md) so the peasants take shelter, or arm them with [Conscript Peasant into Militia](../commands/convert-to-militia.md); bare peasants lose every fight.
- A peasant builds every town building; the [Sapper](sapper.md) builds the siege engines and traps instead.
- Against Pagans, keep a priest near the fields to unmask possessed peasants.
