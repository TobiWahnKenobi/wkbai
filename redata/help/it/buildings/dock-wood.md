---
title: Porto
order: 10
translation-of: 5dec0b20ba9e
---

# Porto

<!-- gen:icon -->
![Porto](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 200 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il porto costruisce navi: cocche per trasportare truppe e merci, e navi da guerra (corsari, brulotti, caracche, galeazze). Può anche gestire linee di rifornimento per mare o per terra.

## Effetto <!-- #what-it-does -->

- **Costruisce navi** (vedi l'elenco più sotto; [navi](../mechanics/naval.md)).
- **Ripara le navi:** una nave danneggiata si ripara in un porto ([Riparare (in porto)](../commands/docking.md)).
- **Linee di rifornimento:** le cocche trasportano merci da un porto all'altro, i carretti via terra ([linee di rifornimento](../mechanics/naval.md#supply-routes)).
- **Solo senza generali IA:** è disponibile solo quando non gioca nessuna IA ([porti](../mechanics/naval.md#docks-only-without-ai-generals)).

## Difesa <!-- #defence -->

- **Solidità:** 600.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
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
- **Addestra:** [Cocca](../units/cog.md), [Brulotto](../units/fire-boat.md), [Corsaro](../units/arrow-boat.md), [Galeazza](../units/bombard-boat.md), [Caracca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Stabilire una linea di rifornimento via mare](../commands/set-up-oversea-supply-route.md)
- [Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md)
- [Annullare la linea di rifornimento](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Serve solo nelle mappe con l'acqua.
- Con [Stabilire una linea di rifornimento via mare](../commands/set-up-oversea-supply-route.md) le cocche portano a casa merci da molto lontano.
