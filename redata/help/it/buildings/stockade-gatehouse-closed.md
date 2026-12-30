---
title: Porta della palizzata
order: 10
translation-of: ae471a0b742f
---

# Porta della palizzata

<!-- gen:icon -->
![Porta della palizzata](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La porta della palizzata è il varco in una palizzata di legno. Quando è aperta le tue unità passano; chiudila per tenere fuori il nemico.

## Effetto <!-- #what-it-does -->

- **Una porta nel muro.** Se è aperta ([Aprire (porta della palizzata)](../commands/open-stockade-gatehouse.md)) le tue truppe ci passano; se è chiusa ([Chiudere (porta della palizzata)](../commands/close-stockade-gatehouse.md)) sbarra la strada come il muro.
- **Non tira** e non può ospitare un presidio. Per coprirla, trasforma in torri i tratti di muro accanto.

## Difesa <!-- #defence -->

- **Solidità:** 50. Più fragile della palizzata intorno: è il primo bersaglio degli attaccanti.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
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
- [Aprire (porta della palizzata)](../commands/open-stockade-gatehouse.md)
- [Chiudere (porta della palizzata)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Aprire (porta della palizzata)](../commands/open-stockade-gatehouse.md) e [Chiudere (porta della palizzata)](../commands/close-stockade-gatehouse.md) la aprono e la chiudono.
