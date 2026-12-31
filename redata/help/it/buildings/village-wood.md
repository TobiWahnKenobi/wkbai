---
title: Villaggio
order: 10
translation-of: 13dc80f15342
---

# Villaggio

<!-- gen:icon -->
![Villaggio](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna |
| Tempo di costruzione | 30 s |
| Solidità (stato dell'edificio) | 400 |
| Costo di riparazione | 300 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il villaggio è un piccolo insediamento di contadini lontano dal maniero. Addestra contadini e carretti, accoglie le merci raccolte nei dintorni e le manda a casa con un carretto. Quasi tutti gli altri edifici richiedono prima un villaggio.

## Effetto <!-- #what-it-does -->

- **Deposito:** i contadini che lavorano nei dintorni consegnano qui invece di tornare fino a casa. Le merci restano nel deposito del villaggio.
- **Carretto:** quando è terminato, il maniero più vicino gli manda gratis un [carretto](../units/cart.md). Il carretto porta fino a 500 alla volta nelle tue scorte ([trasporto e consegna](../mechanics/resources.md#carrying-and-delivering)).
- **Addestra** contadini e carretti.
- **Perdite:** se viene distrutto mentre contiene merci, le lascia a terra in sacchi che i contadini di chiunque possono raccogliere.
- **Linea di rifornimento:** [Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md) assegna un percorso al carretto.

## Difesa <!-- #defence -->

- **Solidità:** 400.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 15% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** costruire: [Castello imperiale](castle-celestial.md), costruire: [Castello pagano](castle-pagan.md), costruire: [Castello rinascimentale](castle-tech.md), costruire: [Mastio imperiale](keep-celestial.md), costruire: [Mastio pagano](keep-pagan.md), costruire: [Mastio rinascimentale](keep-tech.md), costruire: [Maniero](manor.md), costruire: [Palazzo imperiale](palace-celestial.md), costruire: [Palazzo pagano](palace-pagan.md), costruire: [Palazzo rinascimentale](palace-tech.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Contadino](../units/peasant.md), [Carretto](../units/cart.md)
- **Costruirlo sblocca:** [Caserma](barracks-stone.md), [Chiesa](church-stone.md), [Porto](dock-wood.md), [Sede delle gilde](guildhall-stone.md), [Albero di maggio](maypole.md), [Bottega](shop-stone.md), [Scuderia](stables.md), [Fattoria normale](standard-farm.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md)
- [Annullare la linea di rifornimento](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Costruisci i villaggi accanto a buoni terreni agricoli, boschi o miniere per risparmiare strada.
- I carretti portano le merci del villaggio nelle tue scorte: proteggi la strada.
- Non lasciare che un villaggio si riempia lontano da casa: se cade, quello che contiene va al nemico.
- Sblocca la fattoria, la caserma, la scuderia, la chiesa, l'albero di maggio, la sede delle gilde, la bottega e il porto.
