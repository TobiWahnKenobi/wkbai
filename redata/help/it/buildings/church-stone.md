---
title: Chiesa
order: 10
translation-of: 154c2afb317b
---

# Chiesa

<!-- gen:icon -->
![Chiesa](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 250 legna |
| Tempo di costruzione | 40 s |
| Solidità (stato dell'edificio) | 500 |
| Costo di riparazione | 275 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La chiesa è il primo edificio imperiale: addestra sacerdoti e offre riparo a contadini e soldati. Costruendola imbocchi la via imperiale: edifici e unità pagani non sono più disponibili.

## Effetto <!-- #what-it-does -->

- **Preghiera.** Ogni sette consegne un contadino si riposa; sulla via del ritorno visita una chiesa tua o di un alleato entro 50 m, prega e da quel momento trasporta 12 invece di 10 ([chiesa e albero di maggio](../mechanics/peasants-and-work.md#church-and-maypole)). Selezionandola vedi il raggio di 50 m.
- **Devozione.** Metti un [sacerdote](../units/priest.md), un [vescovo](../units/bishop.md) o un [inquisitore](../units/inquisitor.md) a [pregare](../commands/pray-at-church.md) nella chiesa: i contadini che vi pregano trasportano poi 13, 14 o 15.
- **Rifugio:** 20 posti per le tue unità, che da qui non tirano. Quando suoni la campana i contadini corrono qui, se è l'edificio più vicino con posti liberi.
- **Addestra** sacerdoti.

## Difesa <!-- #defence -->

- **Solidità:** 500.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 7,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Sacerdote](../units/priest.md)
- **Costruirlo sblocca:** [Monastero](monastery.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Far uscire il presidio](../commands/ungarrison.md)
- [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Trova: sacerdoti](../commands/priest-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Pensaci bene prima di costruirla: ti preclude la via pagana per il resto della partita.
- Costruiscila vicino a dove lavorano i contadini, così ci passano davanti nel giorno di riposo.
- Un vescovo che vi prega vale due merci in più a viaggio per ogni contadino che la visita.
- Sblocca il monastero.
