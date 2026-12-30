---
title: Cattedrale
order: 10
translation-of: 04233f82097e
---

# Cattedrale

<!-- gen:icon -->
![Cattedrale](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna, 150 oro |
| Tempo di costruzione | 200 s |
| Solidità (stato dell'edificio) | 1000 |
| Costo di riparazione | 600 legna, 150 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The cathedral trains bishops and inquisitors and researches [Shield of God](../upgrades/masonry.md), [Surgery](../upgrades/surgery.md), the [Crusade](../upgrades/crusade.md) and the [Crossbow](../upgrades/crossbow.md). It turns your Keep into the Imperial Castle.

## Effetto <!-- #what-it-does -->

- **Piety.** After the [Crusade](../upgrades/crusade.md) every Cathedral gathers piety: 1.4 every 1.9 seconds (about 44 a minute). Each holds up to 100 before the Crusade, 400 after it, 1000 after [Witch Hunt](../upgrades/malleus-maleficarum.md) and 1200 once you build the [Statue of the Archangel](michael-statue.md).
- **Acts of God.** [Bishops](../units/bishop.md) spend the piety of all your cathedrals together: [Inflict Vision](../commands/inflict-vision.md) 100, [Inflict Plague](../commands/inflict-plague.md) 300, [Inflict Blindness](../commands/inflict-blindness.md) 400, [Inflict Earthquake](../commands/inflict-earthquake.md) 900 (after Witch Hunt), [Inflict Lightning](../commands/inflict-lightning.md) 700 (with the Statue). The [Bishop's page](../units/bishop.md) has them all.
- **Imperial Castle:** finishing it turns your Keep into the Imperial Castle.

## Difesa <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** fireproof. Flaming arrows don't set it alight; a spy's arson, Greek fire and lightning still can.
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Monastero](monastery.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Vescovo](../units/bishop.md), [Inquisitore](../units/inquisitor.md)
- **Ricerche qui:** [Scudo di Dio](../upgrades/masonry.md), [Chirurgia](../upgrades/surgery.md), [Crociata](../upgrades/crusade.md), [Balestra](../upgrades/crossbow.md)
- **Costruirlo sblocca:** [Vescovo](../units/bishop.md), [Scriptorium](scriptorium.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md), [Potenziamento: Santo capitolo](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: vescovi](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- The Crusade opens the Statue of the Archangel and the first acts of God.
- One Cathedral holds 400 piety: build more to save up for the great acts.
- The [Crossbow](../upgrades/crossbow.md) makes everyone in your forts and towers shoot.
