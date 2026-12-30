---
title: Sede delle gilde
order: 10
translation-of: f769ea00f5da
---

# Sede delle gilde

<!-- gen:icon -->
![Sede delle gilde](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La sede delle gilde è il luogo in cui la città impara i mestieri. Qui ricerchi i miglioramenti dell'agricoltura, i forti di legno, le frecce infuocate e i potenziamenti delle mura; inoltre sblocca la fucina, il magazzino, il mulino a vento e la segheria.

## Effetto <!-- #what-it-does -->

- **Ricerche:** agricoltura (più sostentamento per ogni agricoltore), il forte, le frecce infuocate e i tre potenziamenti delle mura (vedi l'elenco più sotto).
- **Sblocca** la fucina, il magazzino, il mulino a vento e la segheria.

## Difesa <!-- #defence -->

- **Solidità:** 600.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 2,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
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
- **Ricerche qui:** [Finimenti](../upgrades/horse-harness.md), [Aratro pesante](../upgrades/heavy-plough.md), [Rotazione delle colture](../upgrades/crop-rotation.md), [Forte (ricerca)](../upgrades/fort-wood.md), [Frecce infuocate](../upgrades/flaming-arrow.md), [Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md), [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)
- **Costruirlo sblocca:** [Fucina](blacksmith.md), [Segheria](sawmill.md), [Magazzino](warehouse-stone.md), [Mulino a vento](windmill.md), [Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Costruiscila presto: ne hanno bisogno quasi tutti gli edifici economici successivi.
- Le ricerche delle mura vanno in ordine: [Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md), poi [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md), poi [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md).
