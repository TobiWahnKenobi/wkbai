---
title: Fattoria normale
order: 10
translation-of: 4dd7492659b8
---

# Fattoria normale

<!-- gen:icon -->
![Fattoria normale](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 legna |
| Tempo di costruzione | 15 s |
| Solidità (stato dell'edificio) | 100 |
| Costo di riparazione | 50 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Dalla fattoria viene il tuo cibo. I contadini ne lavorano i campi; ogni soldato consuma cibo, quindi il numero di agricoltori decide quanto grande può essere il tuo esercito. La terra fertile rende di più, quella arida di meno.

## Effetto <!-- #what-it-does -->

- **Un solo agricoltore.** In una fattoria lavora un solo contadino alla volta; un secondo va alla fattoria libera più vicina.
- **Decide il terreno.** Su un terreno fertile diventa una fattoria fertile (1,5 cibo per ogni colpo di zappa), su un terreno arido una fattoria arida (0,5) ([le fattorie e il terreno](../mechanics/resources.md#farms-and-the-ground)).
- **Sostentamento.** Ogni agricoltore al lavoro copre 4 punti del consumo di cibo del tuo esercito, di più dopo le ricerche agricole ([sostentamento](../mechanics/population-and-food.md#the-food-support)).
- **Mulini.** Un [mulino a vento](windmill.md) entro 40 m dalla strada di casa dell'agricoltore ne raddoppia il carico. Selezionando una fattoria vedi il raggio d'azione dei tuoi mulini a vento.
- **Le frecce ci passano sopra**: non ferma i proiettili.

## Difesa <!-- #defence -->

- **Solidità:** 100. I campi sono facili da bruciare e facili da sostituire.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 20% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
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
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Tieni d'occhio il consumo di cibo: se una nuova unità manderebbe il cibo in rosso, viene rifiutata o ricevi un avviso.
- Con le ricerche agricole della sede delle gilde ([Aratro pesante](../upgrades/heavy-plough.md), [Finimenti](../upgrades/horse-harness.md), [Rotazione delle colture](../upgrades/crop-rotation.md)) ogni agricoltore sfama più unità.
