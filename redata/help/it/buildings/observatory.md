---
title: Osservatorio
order: 10
translation-of: 45328e26ec7a
---

# Osservatorio

<!-- gen:icon -->
![Osservatorio](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 300 oro |
| Tempo di costruzione | 140 s |
| Solidità (stato dell'edificio) | 1000 |
| Costo di riparazione | 300 legna, 300 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'osservatorio guarda lontano e progetta grandi opere: offre le ricerche [Trabucco](../upgrades/trebuchet.md) e [Cannocchiale](../upgrades/telescope.md) e può creare posti d'osservazione che svelano terre distanti. Trasforma il tuo mastio nel castello rinascimentale e sblocca molti edifici e unità avanzati.

## Effetto <!-- #what-it-does -->

- **Ricerche:** [Trabucco](../upgrades/trebuchet.md) e [Cannocchiale](../upgrades/telescope.md).
- **Posti d'osservazione:** la carica sale di 2 ogni 1,9 secondi, fino a 100 (circa 95 secondi). Quando è completa, il pulsante del posto d'osservazione ti fa scegliere un punto qualsiasi della mappa: vedi circa 40 m intorno per circa 20 secondi, mentre la visuale si restringe. Poi la carica riparte da capo. Non può farlo mentre ricerca.
- **Castello rinascimentale:** una volta terminato, trasforma il tuo mastio nel castello rinascimentale.

## Difesa <!-- #defence -->

- **Solidità:** 1000.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Segheria](sawmill.md) o costruire: [Mulino a vento](windmill.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Ricerche qui:** [Trabucco](../upgrades/trebuchet.md), [Cannocchiale](../upgrades/telescope.md)
- **Costruirlo sblocca:** [Carretto esplosivo](../units/explosive-cart.md), [Arcanum](arcanum.md), [Banca](bank.md), [Scriptorium](scriptorium.md), [Università](university.md), [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Costruire](../commands/build.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Dai un'occhiata alla città nemica prima di attaccare: un [posto d'osservazione](observation-point.md) ti mostra che cosa c'è.
- Con un osservatorio si sbloccano la banca, l'università, lo scriptorium (con una cattedrale) e l'arcanum (con un tempio della Luna).
