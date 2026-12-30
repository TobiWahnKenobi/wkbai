---
title: Magazzino
order: 10
translation-of: b28e9ca4b5de
---

# Magazzino

<!-- gen:icon -->
![Magazzino](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 800 |
| Costo di riparazione | 150 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il magazzino conserva le merci e fornisce mercanti e carri di rifornimenti. Richiede una sede delle gilde.

## Effetto <!-- #what-it-does -->

- **Deposito:** contadini e carretti consegnano qui, direttamente nelle tue scorte, come al maniero. Un magazzino vicino a un luogo di lavoro lontano fa risparmiare lunghi tragitti.
- **Fornisce** mercanti e carri di rifornimenti.
- **Perdite:** se un nemico lo distrugge, si prende una parte delle tue scorte, come con un maniero ([sacchi e perdite](../mechanics/resources.md#sacks-and-losses)).

## Difesa <!-- #defence -->

- **Solidità:** 800.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Sede delle gilde](guildhall-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Mercante](../units/merchant.md), [Carro di rifornimenti](../units/supply-wagon.md)
- **Ricerche qui:** [Logistica](../upgrades/logistics.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- I carri di rifornimenti che escono da qui assicurano cibo e munizioni a un esercito in campagna.
- Ricerca qui [Logistica](../upgrades/logistics.md).
- I mercanti di ritorno da una stazione commerciale possono consegnare qui.
