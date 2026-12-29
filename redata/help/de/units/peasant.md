---
title: Bauer
order: 10
translation-of: 99d7b425cef8
---

# Bauer

<!-- gen:icon -->
![Bauer](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 50 Nahrung |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 1, Seiten 0, hinten 0) |
| Nahkampfangriff | 5 alle 2 s |
| Tempo | 4 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The peasant is the worker of your town. Peasants gather food, wood, stone and gold, carry it to a store (10 at a time), put up every building and repair what is damaged. At 50 food each they are cheap, and they cost no food upkeep, but with 80 hit points, armour 1 at the front and none elsewhere and a 5-point blow they die quickly to any soldier.

![Peasants chopping wood and farming](shot:gamedata-peasants-at-work)

## Fähigkeiten <!-- #abilities -->

- **[Conscript Peasant into Militia](../commands/convert-to-militia.md):** the peasant walks to your nearest Manor or Village and becomes [Militia](militia.md), at no cost.
- **[Extinguish Fire](../commands/extinguish.md):** peasants put out your burning buildings, two at most on each; a peasant picks the nearest fire within 70 m and then goes on to repair the building.
- **[Repair (Character)](../commands/repair-character.md):** mends your siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Wickerman Sacrifice](../commands/wickerman-sacrifice.md):** for a Pagan rite that needs victims, the peasant dances to its death; each one adds 10 to the rite.
- **Panic:** a peasant that is hurt, and not under an attack order, runs 15 m away from its attacker.
- **Danger from magic:** an enemy [Succubus](succubus.md) can possess a peasant and turn it into a heretic, whose preaching makes nearby peasants stop work. A [Priest](priest.md) ends it with [Burn a Heretic](../commands/burn-heretic.md).

## Stark gegen <!-- #strong-against -->

- Nothing. A peasant fights only to defend itself.

## Schwach gegen <!-- #weak-against -->

- **Everything.** Light cavalry and raiders are the worst: a [Vandavar Barbarian](vandavar.md) kills one in four blows, and kills of loaded workers hand their goods to the raider.
- The [Archangel](michael.md) and similar demons make peasants flee on sight.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Dorf](../buildings/village-wood.md), [Gutshof](../buildings/manor.md), [Heidnische Burg](../buildings/castle-pagan.md), [Heidnischer Bergfried](../buildings/keep-pagan.md), [Heidnischer Palast](../buildings/palace-pagan.md), [Imperiale Burg](../buildings/castle-celestial.md), [Imperialer Bergfried](../buildings/keep-celestial.md), [Imperialer Palast](../buildings/palace-celestial.md), [Renaissance-Bergfried](../buildings/keep-tech.md), [Renaissance-Burg](../buildings/castle-tech.md), [Renaissance-Palast](../buildings/palace-tech.md)
- **Entsteht aus:** [Wieder zum Bauern machen](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Gutshof](../buildings/manor.md), [Lagerhaus](../buildings/warehouse-stone.md), [Dorf](../buildings/village-wood.md), [Normaler Bauernhof](../buildings/standard-farm.md), [Laden](../buildings/shop-stone.md), [Bank](../buildings/bank.md), [Kaserne](../buildings/barracks-stone.md), [Übungspuppe](../buildings/training-dummy.md), [Ställe](../buildings/stables.md), [Waffenkammer](../buildings/armoury-stone.md), [Hafen](../buildings/dock-wood.md), [Handelsposten](../buildings/trading-post.md), [Taverne](../buildings/tavern-wood.md), [Halle der Krieger](../buildings/hall-of-warriors.md), [Schmiede](../buildings/blacksmith.md), [Maibaum](../buildings/maypole.md), [Gildenhaus](../buildings/guildhall-stone.md), [Kirche](../buildings/church-stone.md), [Heiliger Hain](../buildings/temple.md), [Windmühle](../buildings/windmill.md), [Sägewerk](../buildings/sawmill.md), [Kloster](../buildings/monastery.md), [Mondtempel](../buildings/black-mass.md), [Observatorium](../buildings/observatory.md), [Kathedrale](../buildings/cathedral-stone.md), [Der Weidenmann](../buildings/wickerman.md), [Arkanum](../buildings/arcanum.md), [Universität](../buildings/university.md), [Skriptorium](../buildings/scriptorium.md), [Statue des Erzengels](../buildings/michael-statue.md), [Wachturm](../buildings/watch-tower.md), [Fort](../buildings/fort-wood.md), [Heilige Festung](../buildings/fort-stone.md), [Palisadentorhaus](../buildings/stockade-gatehouse-closed.md), [Befestigtes Torhaus](../buildings/unaligned-gatehouse-closed.md), [Torhaus der Zinnenmauer](../buildings/technological-gatehouse-closed.md), [Torhaus der Wallmauer](../buildings/celestial-gatehouse-closed.md), [Palisade](../buildings/stockade.md), [Befestigte Mauer](../buildings/unaligned-wall.md), [Zinnenmauer](../buildings/technological-wall.md), [Wallmauer](../buildings/celestial-wall.md)
- **Kann werden zu oder herbeirufen:** [Miliz](militia.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Feuer löschen](../commands/extinguish.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Reparieren (Einheit)](../commands/repair-character.md)
- [Gebäude fertigstellen](../commands/finish-building.md)
- [Karren nehmen](../commands/take-cart.md)
- [Bauern zur Miliz einziehen](../commands/convert-to-militia.md)
- [Material sammeln](../commands/chop-tree.md)
- [Stein brechen](../commands/mine.md)
- [Gold abbauen](../commands/mine-gold.md)
- [Bauernhof](../commands/farm.md)
- [Im Laden handeln](../commands/shop.md)
- [Rohstoffsack aufheben (Bauer)](../commands/peasant-pick-up-sack.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Opfer im Weidenmann](../commands/wickerman-sacrifice.md)
- [Bauen](../commands/build.md)
- [Reparieren](../commands/repair.md)
- [Mauer fertigstellen](../commands/finish-wall.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Keep the Manor and Villages training peasants early on: more workers means more of everything later.
- When raiders come, [ring the Manor's bell](../commands/ring-bell.md) so the peasants take shelter, or arm them with [Conscript Peasant into Militia](../commands/convert-to-militia.md); bare peasants lose every fight.
- A peasant builds every town building; the [Sapper](sapper.md) builds the siege engines and traps instead.
- Against Pagans, keep a priest near the fields to unmask possessed peasants.
