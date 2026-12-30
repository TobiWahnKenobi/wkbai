---
title: Bottega
order: 10
translation-of: c15ae95f8e9a
---

# Bottega

<!-- gen:icon -->
![Bottega](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 300 |
| Costo di riparazione | 100 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La bottega è il luogo in cui il commercio trasforma le merci in oro. Ci vanno a commerciare contadini e mercanti.

## Effetto <!-- #what-it-does -->

- **Un solo bottegaio.** Vi commercia un contadino alla volta ([Commerciare alla bottega](../commands/shop.md)); gli altri che mandi lì cercano una bottega libera.
- **Materiali in oro.** Ogni giro preleva 1 unità di materiali dalle tue scorte e rende 0,28 oro ([oro](../mechanics/resources.md#gold)). Un [mercante](../units/merchant.md) come bottegaio rende la metà in più.
- **Banca.** Con una [banca](bank.md) entro 60 m dal percorso del bottegaio, l'oro vale 1,5 volte tanto. Selezionando una bottega vedi le tue banche.
- Si ferma quando finiscono i materiali.

## Difesa <!-- #defence -->

- **Solidità:** 300.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Villaggio](village-wood.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruirlo sblocca:** [Taverna](tavern-wood.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Smettere di commerciare alla bottega](../commands/pause-shopping.md)
- [Riprendere di commerciare alla bottega](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Smettere di commerciare alla bottega](../commands/pause-shopping.md) e [Riprendere di commerciare alla bottega](../commands/continue-shopping.md) fermano e riavviano il commercio, per quando i materiali ti servono.
- Costruisci più botteghe intorno a una sola banca.
- Una bottega sblocca la taverna.
