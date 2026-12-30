---
title: Palizzata
order: 10
translation-of: e7ef95f71f2a
---

# Palizzata

<!-- gen:icon -->
![Palizzata](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 30 legna |
| Tempo di costruzione | 5 s |
| Solidità (stato dell'edificio) | 100 |
| Costo di riparazione | 30 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La palizzata è la prima cinta: un recinto di legno economico (30 legna) e veloce da erigere, ma fragile (solidità 100). Dopo il [potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md) costruisci invece mura di pietra.

## Effetto <!-- #what-it-does -->

- **Cresce con la città.** Ogni nuovo edificio della città spinge la palizzata più in fuori intorno a sé ([piazzare un edificio](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Sbarrano la strada:** i nemici devono aprirsi una breccia o entrare da una porta.
- **Diventa di pietra** dopo il [potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md).

## Difesa <!-- #defence -->

- **Solidità:** 100.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 30% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Tracciane una linea trascinando con il tasto destro; per fare un angolo, trascina fuori dalla linea ([tracciare un muro](../controls/building-placement.md#laying-a-wall)).
- Inserisci nella linea una [porta](stockade-gatehouse-closed.md), così le tue unità possono passare.
- Brucia facilmente: ricerca le mura di pietra prima che il nemico abbia le frecce infuocate.
