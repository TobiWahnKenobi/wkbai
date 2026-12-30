---
title: Ordini
order: 40
translation-of: d125d23f6566
---

# Ordini <!-- #orders -->

## Il clic destro <!-- #the-right-click -->

Con delle unità selezionate, fai **clic destro** dove vuoi che agiscano. Il [cursore](../ui/hud/cursors.md) mostra in anticipo quale ordine darai: muovere sul terreno libero, attaccare su un nemico, abbattere su un albero, consegnare sul tuo magazzino, e così via. Ogni unità selezionata che può eseguire quell'ordine lo riceve; le altre continuano come prima.

Quando sono possibili più ordini, **E** sceglie il successivo prima che tu faccia clic ([Più di un ordine](../ui/hud/cursors.md#more-than-one-order)).

Gli ordini che non hanno bisogno di un bersaglio si danno con i [pulsanti degli ordini](../ui/hud/command-panel.md).

## Subito, dopo o per primo <!-- #now-after-or-first -->

| Tieni premuto | L'ordine |
|---|---|
| Nulla | Sostituisce tutto ciò che le unità stavano facendo |
| **Maiusc** | Si aggiunge in fondo alla loro coda: un percorso di più spostamenti, o «costruisci questo, poi quello» |
| **Ctrl** | Viene eseguito per primo; poi tornano a ciò che stavano facendo |

Gli stessi tasti valgono con i pulsanti degli ordini e quando piazzi gli edifici.

## Un gruppo mandato in un punto <!-- #a-group-sent-to-one-place -->

Più unità mandate in un punto non si fermano tutte lì sopra: si dispongono intorno in anelli a 3 m l'uno dall'altro. Le formazioni mantengono invece la loro forma (vedi [Formazioni](formations.md)).

## Orientamento con il trascinamento destro <!-- #facing-with-a-right-drag -->

![Un trascinamento destro: la bandiera a destinazione, la linea bianca indica l'orientamento](shot:controls-right-drag)

Premi il pulsante destro sul terreno, tienilo premuto e trascina nella direzione in cui le unità devono guardare:

- la bandiera dell'ordine sta sul punto dal momento in cui premi;
- dopo 2,5 m di trascinamento, una breve linea bianca che parte dalla bandiera mostra l'orientamento;
- rilascia: le unità vanno lì e si girano da quella parte. Una formazione assume l'orientamento già mentre arriva in marcia.

Senza trascinamento, restano rivolte nella direzione in cui camminavano.

## Bandiere <!-- #flags -->

Uno spostamento sul terreno pianta una bandiera dove vanno le unità (sull'acqua una boa). Resta finché non sono arrivate o non si fermano. Con Maiusc ogni punto del percorso riceve la sua bandiera; un'unità mandata altrove con un nuovo ordine semplice dimentica le vecchie bandiere.

## Le nuove unità di un edificio <!-- #a-buildings-new-units -->

Seleziona un edificio che addestra unità e fai clic destro:

- **sul terreno:** le sue nuove unità vanno lì. Finché è selezionato, la bandiera del punto di raccolta mostra dove;
- **su un bersaglio** (un albero, una miniera, un nemico): le sue nuove unità vanno a occuparsene.

Finché l'edificio è selezionato, l'immagine dell'ordine compare nell'angolo in basso a sinistra dello schermo.

## Pattugliare <!-- #patrol -->

Tieni premuto **R** e fai clic destro: le unità selezionate vanno avanti e indietro tra il punto in cui si trova ciascuna e quello indicato, finché non ricevono un altro ordine. **Maiusc + R** + clic destro aggiunge un altro punto alla loro pattuglia. Mentre tieni premuto R, il cursore mostra il segno della pattuglia (o del punto di passaggio).

Le pattuglie sono per unità e formazioni, non per gli edifici. Un salvataggio dimentica i punti della pattuglia: dopo il caricamento, le unità finiscono soltanto il tragitto in corso.

## Seguire e proteggere <!-- #follow-and-guard -->

- **Tieni premuto F** e fai clic destro su un'unità: la selezione la segue.
- **Tieni premuto G** e fai clic destro su un'unità o un edificio: la selezione gli fa la guardia.

Sono gli ordini Seguire e Proteggere dei dati di gioco, dati dove il bersaglio li permette.

## Alt <!-- #halt -->

**H** ferma subito la selezione. Una formazione fermata si schiera di nuovo dove si trova.

## Distruggere ciò che è tuo <!-- #destroying-your-own -->

**Canc** distrugge tutto ciò che è selezionato, subito e senza chiedere conferma. Usalo per togliere fondamenta messe male, o comunque con cautela.

> wkbai: ogni unità dice la propria risposta a un attacco o a un altro ordine, quindi un gruppo numeroso può sembrare un coro.
