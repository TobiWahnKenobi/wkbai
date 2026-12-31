---
title: Fantoccio da addestramento
order: 10
translation-of: d9a2412df57e
---

# Fantoccio da addestramento

<!-- gen:icon -->
![Fantoccio da addestramento](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 50 |
| Costo di riparazione | 50 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Con il fantoccio da addestramento i soldati si esercitano senza combattere: le unità mandate lì ad [allenarsi](../commands/train.md) lo colpiscono e acquistano lentamente [esperienza](../mechanics/experience.md). Richiede una caserma e costa solo 50 legna.

## Effetto <!-- #what-it-does -->

- **Quattro alla volta.** Un fantoccio ha quattro posti, due davanti e due dietro. Una quinta unità mandata lì prosegue fino al fantoccio più vicino con un posto libero entro 350 m, tuo o di un alleato; se non ce n'è, aspetta vicino a quello su cui hai fatto clic.
- **Quanto.** Ogni colpo aggiunge 0,0025 di esperienza. L'allenamento si ferma alla **metà** del massimo dell'unità: 0,375 per le semplici truppe iniziali (150 colpi), 0,5 per quasi tutte le altre (200 colpi). A quel punto l'unità smette da sola e annuncia di aver completato l'addestramento.
- **Chi.** Quasi tutti i soldati, a piedi e a cavallo: arcieri, lancieri, armigeri, cavalieri, truppe a cavallo, moschettieri, esploratori, mercenari, le truppe pagane. Contadini, miliziani, religiosi e macchine d'assedio non possono allenarsi.
- **Il pulsante Allenarsi** compare per i tuoi soldati quando possiedi un fantoccio. Una formazione mandata ad allenarsi si scioglie e i suoi membri si allenano uno per uno.
- **Subito ad allenarsi.** Metti il punto di raccolta di un edificio su un fantoccio: le nuove reclute cominciano ad allenarsi appena escono.
- **Quanto vale.** L'esperienza aggiunge la sua quota a ogni colpo corpo a corpo (a 0,5 la metà in più) e rende i tiri più precisi ([esperienza](../mechanics/experience.md#what-it-does)).

## Difesa <!-- #defence -->

- **Solidità:** 50.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 15% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md), [Zappatore](../units/sapper.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Caserma](barracks-stone.md)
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

- Costruiscine due o tre accanto alla caserma e metti su uno di essi il punto di raccolta della caserma.
- Allena anche la cavalleria: i cavalieri e le altre truppe a cavallo ci guadagnano quanto i soldati a piedi.
- Il fantoccio porta un'unità solo a metà strada; il resto dell'esperienza deve venire dalla battaglia.
- Anche il fantoccio di un alleato va bene per le tue truppe.
