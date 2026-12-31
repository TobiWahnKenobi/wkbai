---
title: Sala dei guerrieri
order: 10
translation-of: d8bf9687c1eb
---

# Sala dei guerrieri

<!-- gen:icon -->
![Sala dei guerrieri](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 50 oro |
| Tempo di costruzione | 80 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 400 legna, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La sala dei guerrieri addestra la fanteria pagana: guerriere dell'alba, cacciatrici e guerrieri del sole, e più avanti la legione di non morti. Richiede un tempio della Luna e non è disponibile sulla via imperiale.

## Effetto <!-- #what-it-does -->

- **Addestra** i soldati a piedi pagani (vedi l'elenco più sotto).
- **Punto di raccolta:** mettilo su un [fantoccio da addestramento](training-dummy.md) e i nuovi guerrieri cominciano subito ad allenarsi.

## Difesa <!-- #defence -->

- **Solidità:** 600.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Tempio della Luna](black-mass.md)
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Guerriera dell'alba](../units/pagan-spearwoman.md), [Cacciatrice dell'alba](../units/pagan-archer.md), [Cacciatrice del sole](../units/pagan-archer-upgrade.md), [Guerriero del sole](../units/pagan-pikeman.md), [Legione di non morti](../units/undead-legion.md)
- **Costruirlo sblocca:** [Cacciatrice dell'alba](../units/pagan-archer.md), [Guerriera dell'alba](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Richiede il tempio della Luna: proteggi anche quello, perché ti dà pure il castello.
