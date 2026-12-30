---
title: Raccogliere materiali
order: 10
translation-of: 1f10e4cf3e27
---

# Raccogliere materiali

<!-- gen:icon -->
![Raccogliere materiali](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## Ruolo <!-- #role -->

Manda i [contadini](../units/peasant.md) a tagliare legna, che diventa materiali. Fai clic destro su un albero; il cursore mostra il simbolo del taglio della legna.

## Funzionamento <!-- #how-it-works -->

- **Bersaglio:** un albero che ha ancora legna e meno di cinque taglialegna.
- **Velocità:** 1 di legna a colpo, un colpo ogni 2 secondi. Un contadino completa il suo carico di 10 in circa 20 secondi.
- **Gli alberi si esauriscono:** un albero senza più legna scompare. Il taglialegna passa allora all'albero più vicino in cui c'è posto per lui, entro 25 m da dove stava tagliando.
- **Ritorno:** a carico completo va al tuo [maniero](../buildings/manor.md) (o mastio, castello, palazzo), [magazzino](../buildings/warehouse-stone.md) o [villaggio](../buildings/village-wood.md) più vicino, poi torna a prenderne altra ([Consegnare risorse](deliver-resources-to-deliverable-building.md)).
- **Segheria:** se entro 40 m lungo il tragitto c'è una [segheria](../buildings/sawmill.md) tua o di un alleato, vi si ferma per 6 secondi e il suo carico vale il doppio (×2,5 dopo la [segheria avanzata](../upgrades/advanced-sawmill.md)).
- **Giorno di riposo:** ogni sette viaggi visita una chiesa o un albero di maggio nelle vicinanze, se ce n'è uno ([chiesa e albero di maggio](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Limiti:** al massimo cinque taglialegna per albero. Un'unità [posseduta](possess.md) non può ricevere l'ordine.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

## Consigli <!-- #tips -->

- I boschi vicini a un villaggio o al maniero fanno risparmiare strada; una segheria ai margini del bosco raddoppia ogni carico.
- Se metti il punto di raccolta di un edificio su un albero, i suoi nuovi contadini vanno subito a lavorare lì.
