---
title: Spion
order: 10
translation-of: f07182205d80
---

# Spion

<!-- gen:icon -->
![Spion](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 50 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 120 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Tempo | 3 |
| Sichtweite | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The spy works behind enemy lines. It goes about disguised as a peasant, hides in carts, sets fire to buildings, blows open gates and lures enemy peasants to your side. It costs 100 food and 50 gold at the [Tavern](../buildings/tavern-wood.md), has 120 hit points and sees 50 m, but fights no better than a peasant (15-point blow, armour 5).

## Fähigkeiten <!-- #abilities -->

- **Disguise:** a spy always looks like a peasant to the enemy, and enemy soldiers don't attack it on their own. It is unmasked when an enemy [Priest](priest.md) or Bishop (25 m), Inquisitor (70 m), High Priestess (30 m), Arch Druid (35 m) or spy (50 m) sees it; then everyone attacks it. When it can no longer see any of them it disguises itself again. Scouts and towers don't see through it. More in [disguises and spies](../mechanics/disguises-and-spies.md).
- **[Enter Cart](../commands/enter-cart.md):** the spy hides in a cart, one spy a cart, and rides along unseen. It climbs out when the cart delivers its load or is destroyed. Every 4 seconds you get a glimpse of where the cart is.
- **[Blow Open Gates](../commands/blow-open-gates.md):** 10 seconds at an enemy gatehouse destroy it outright.
- **[Spy on Infantry](../commands/spy-on-infantry.md):** 5 seconds at an enemy Barracks or Hall of Warriors reveal all of that player's foot soldiers on the map for a short while.
- **[Arson Attack](../commands/arson.md):** 15 seconds at an enemy building set it on fire.
- **[Start Mission](../commands/start-mission.md):** once you have built a [Monastery](../buildings/monastery.md), every 20 seconds the nearest enemy peasant within 25 m comes to pray with the spy, walks to your Monastery and becomes your [Archer](archer.md), [Squire](mounted-spearman.md) or [Spearman](spearman.md) (while you are under your population limit). [Stop converting enemy Peasants](../commands/stop-mission.md) ends it.

## Stark gegen <!-- #strong-against -->

- **Gatehouses and buildings**, through its tricks rather than its blade.
- **Enemy peasants**, which its mission turns into your soldiers.

## Schwach gegen <!-- #weak-against -->

- **Clergy and casters** that unmask it, and then any soldier.
- In open fight it loses to almost everything.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Taverne](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Kann werden zu oder herbeirufen:** [Bogenschütze](archer.md), [Knappe](mounted-spearman.md), [Speerkämpfer](spearman.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [Karren besteigen](../commands/enter-cart.md)
- [Halt](../commands/halt.md)
- [Tore aufsprengen](../commands/blow-open-gates.md)
- [Infanterie ausspionieren](../commands/spy-on-infantry.md)
- [Verhören](../commands/interrogate.md)
- [Brandstiftung](../commands/arson.md)
- [Angreifen](../commands/attack.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Besetzen](../commands/garrison.md)
- [Munition auffüllen](../commands/resupply.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Heilige Mission](../commands/start-mission.md)
- [Feindliche Bauern nicht mehr bekehren](../commands/stop-mission.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Open an enemy gate with [Blow Open Gates](../commands/blow-open-gates.md) just as your army arrives.
- Ride into an enemy town in a cart, then slip out when it delivers.
- Check for enemy priests before you send a spy in: one in sight blows its cover.
- Your own priests and spies unmask enemy spies; keep one near your Barracks and gates.
