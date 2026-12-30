---
title: Porta dei bastioni
order: 10
translation-of: aa5c5ff63a69
---

# Porta dei bastioni

<!-- gen:facts -->
```facts
blueprint: Celestial Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 900 |
| Raggio visivo | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La porta dei bastioni è il varco nei bastioni: solidità 900. Si apre per le tue unità e, quando è chiusa, sbarra la strada.

## Effetto <!-- #what-it-does -->

- **Una porta nel muro.** Se è aperta ([Aprire](../commands/open-celestial-gatehouse.md)) le tue truppe ci passano; se è chiusa ([Chiudere](../commands/close-celestial-gatehouse.md)) sbarra la strada come il muro.
- **Non tira** e non può ospitare un presidio. Per coprirla, trasforma in torri i tratti di muro accanto.

## Difesa <!-- #defence -->

- **Solidità:** 900.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Aprire (porta dei bastioni)](../commands/open-celestial-gatehouse.md)
- [Chiudere (porta dei bastioni)](../commands/close-celestial-gatehouse.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Tienila chiusa quando il nemico è vicino.
- Trasforma in torri dei bastioni i tratti ai due lati.
