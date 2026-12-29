---
title: Händler
order: 10
translation-of: 062614bf8f6b
---

# Händler

<!-- gen:icon -->
![Händler](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 20 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 8 alle 1,5 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The merchant turns your wood into gold. Trained at the [Warehouse](../buildings/warehouse-stone.md) for 100 food and 20 gold, it works a [Shop](../buildings/shop-stone.md) half as well again as a peasant does, then carries the money home. It has 80 hit points and no real fighting value.

## Fähigkeiten <!-- #abilities -->

- **[Trade at Shop](../commands/shop.md):** at one of your own Shops that nobody else is using, each round of trade (about 2.75 seconds) uses 1 wood from your stock and earns 0.42 gold (a peasant earns 0.28). The merchant carries up to 20 gold, about 48 wood's worth.
- **Banks:** on the way home it stops at your [Bank](../buildings/bank.md) if one is within 60 m (or nearer than the Village), which raises the load by half, to 30 gold.
- It stops when you run out of wood or the Shop is paused.

## Stark gegen <!-- #strong-against -->

- Nothing: it fights only to defend itself (8-point blows).

## Schwach gegen <!-- #weak-against -->

- **Everything.** Raiders and light cavalry kill merchants quickly, and the [Archangel](michael.md) and similar demons make them flee.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Lagerhaus](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [Waren zu Gold machen](../commands/convert-goods-to-gold.md)
- [Im Laden handeln](../commands/shop.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Merchants are a steady source of gold when your mines run dry, as long as you have wood to spare.
- Build a Bank close to your Shops: it adds half to every load.
- Keep their route short and away from enemy patrols.
