---
title: Händler
order: 10
translation-of: 5feb42ec389e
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

Der Händler macht aus deinem Holz Gold. Er wird im [Lagerhaus](../buildings/warehouse-stone.md) für 100 Nahrung und 20 Gold ausgebildet, arbeitet in einem [Laden](../buildings/shop-stone.md) anderthalbmal so gut wie ein Bauer und trägt das Geld dann nach Hause. Er hat 80 Trefferpunkte und taugt nicht zum Kämpfen.

## Fähigkeiten <!-- #abilities -->

- **[Im Laden handeln](../commands/shop.md):** In einem deiner eigenen Läden, den gerade niemand sonst nutzt, verbraucht jede Handelsrunde (etwa 2,75 Sekunden) 1 Holz aus deinem Vorrat und bringt 0,42 Gold (bei einem Bauern 0,28). Der Händler trägt bis zu 20 Gold, das entspricht etwa 48 Holz.
- **Banken:** Auf dem Heimweg macht er in deiner [Bank](../buildings/bank.md) halt, wenn eine im Umkreis von 60 m liegt (oder näher als das Dorf); das erhöht die Ladung um die Hälfte auf 30 Gold.
- Er hört auf, wenn dir das Holz ausgeht oder der Handel im Laden angehalten wird.

## Stark gegen <!-- #strong-against -->

- Nichts: Er kämpft nur, um sich zu verteidigen (Schläge mit 8 Schaden).

## Schwach gegen <!-- #weak-against -->

- **Alles.** Plünderer und leichte Kavallerie töten Händler schnell, und vor dem [Erzengel](michael.md), [Abaddon](abaddon.md) und dem [Behemoth](behemoth.md) fliehen sie.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Lagerhaus](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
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
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Händler sind eine stetige Goldquelle, wenn deine Minen versiegen, solange du Holz übrig hast.
- Bau eine Bank nahe an deine Läden: Sie erhöht jede Ladung um die Hälfte.
- Halte ihren Weg kurz und weit weg von feindlichen Patrouillen.
