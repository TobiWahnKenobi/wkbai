---
title: Taverna
order: 10
translation-of: e369d7f7075f
---

# Taverna

<!-- gen:icon -->
![Taverna](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 200 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Nella taverna ingaggi mercenari (costano solo oro e non consumano cibo) e spie. Richiede una bottega.

## Effetto <!-- #what-it-does -->

- **Ingaggia** mercenari e spie (vedi l'elenco più sotto). I mercenari non consumano cibo.
- **Diplomazia:** finché possiedi una taverna puoi aprire la finestra Diplomazia globale, con i rapporti di tutti con tutti ([diplomazia](../mechanics/diplomacy.md#the-windows)).

## Difesa <!-- #defence -->

- **Solidità:** 200.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 15% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Bottega](shop-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Mercenario](../units/mercenary.md), [Spia](../units/spy.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: spie](../commands/spy-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Ingaggia mercenari quando le tue fattorie non possono sfamare altri soldati.
