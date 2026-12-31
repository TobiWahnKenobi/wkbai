---
title: Pulsanti degli ordini
order: 40
translation-of: 1412ea89ce81
---

# Pulsanti degli ordini <!-- #command-buttons -->

Gli ordini che puoi dare alla selezione appaiono come pulsanti quadrati. Dove compaiono dipende da che cosa è selezionato:

| Selezione | Pulsanti |
|---|---|
| Unità o una formazione | I loro ordini, lungo il [bordo del pannello di selezione](#knuckle-buttons). |
| Un'unità che sa costruire (un contadino) | In più il [menu di costruzione](#build-menu) in alto a sinistra. |
| Un edificio | Le sue [colonne di addestramento e ricerca](#train-and-research) in alto a sinistra, e gli altri ordini lungo il bordo. |
| Una formazione | In più il [disco delle formazioni](#formation-buttons), rotondo, nella finestra del pannello. |

I pulsanti si riferiscono sempre al **primo** oggetto selezionato. Se sono selezionate più unità, l'ordine di un pulsante va a tutte quelle che lo conoscono.

In una registrazione non ci sono pulsanti degli ordini: una registrazione non accetta ordini.

## L'aspetto di un pulsante <!-- #how-a-button-looks -->

- **Normale:** l'ordine si può dare.
- **Illuminato:** il mouse ci sta sopra; **premuto** finché tieni giù il tasto del mouse.
- **Grigio:** ora non si può dare (troppo poco oro, il momento sbagliato, un edificio che manca). La descrizione comandi dice perché.
- **In attesa:** l'ordine è possibile, ma non ancora (per esempio un incantesimo che si ricarica); lo indica l'immagine di attesa propria del pulsante.

La descrizione comandi è il suggerimento dei dati di gioco per quell'ordine: il primo motivo per cui non si può dare, altrimenti un avvertimento, altrimenti che cosa fa.

## Fare clic su un pulsante <!-- #clicking-a-button -->

| Clic | Ordini comuni | Addestramento (in un edificio) | Ricerca |
|---|---|---|---|
| **Sinistro** | Lo dà subito, e le unità lasciano ciò che stavano facendo | Addestra un'unità in più | La avvia (o la mette in coda) |
| **Maiusc + sinistro** | Lo aggiunge dopo gli ordini attuali | Addestra **dieci** unità in più | – |
| **Ctrl + sinistro** | Lo esegue per primo, poi si torna agli ordini attuali | – | – |
| **Destro** | Lo toglie: annulla quell'ordine | Toglie un'unità dalla coda | La annulla |
| **Maiusc + destro** | – | Ne toglie **dieci** | – |

Alcuni pulsanti non danno subito un ordine:

- **I pulsanti di costruzione** fanno cominciare il [piazzamento dell'edificio](../../controls/building-placement.md).
- **Schierarsi** riunisce i soldati selezionati in una nuova [formazione](../../controls/formations.md). Ne servono almeno 8.

Gli incantesimi e gli atti di Dio si danno solo con i loro pulsanti: il clic destro non li sceglie mai, quindi il clic destro di un sacerdote su un nemico non spreca un incantesimo.

## I pulsanti delle nocche <!-- #knuckle-buttons -->

Gli ordini della selezione stanno sulle sei «nocche» lungo il bordo del pannello in basso a sinistra: la prima a sinistra, poi oltre la cima e giù per il lato destro. Dal settimo in poi proseguono in fila a destra del sesto.

![I pulsanti degli ordini attorno al pannello di selezione, con un lanciere selezionato](shot:hud-knuckle-buttons)

## Menu di costruzione <!-- #build-menu -->

![Il menu di costruzione, scheda Edifici economici](shot:hud-build-menu)

Un'unità che sa costruire ha in alto a sinistra, sotto la barra superiore, un menu incorniciato con tre schede in cima:

- **Edifici militari:** caserma, scuderia, torri e simili;
- **Edifici di allineamento:** gli edifici della tua fede (edifici civili);
- **Edifici economici:** case, fattorie, depositi e commercio (la scheda aperta all'inizio).

Gli edifici della scheda aperta sono disposti in due colonne. Fai clic su uno per cominciare a [piazzarlo](../../controls/building-placement.md). Per il costruttore successivo la scheda resta come l'hai lasciata.

## Addestramento e ricerca <!-- #train-and-research -->

![Una caserma che addestra lancieri, con la coda e la barra di avanzamento](shot:hud-train-queue)

Un edificio selezionato mostra due colonne in alto a sinistra:

- **a sinistra: le unità che addestra** (gli ordini «Spawn»);
- **a destra: ciò che ricerca.**

Su un pulsante con qualcosa in coda:

- **il numero** in basso a sinistra dice quante unità sono in attesa, compresa quella in lavorazione;
- **una barra rossa** lungo il lato superiore mostra a che punto è quella in corso.

Gli addestramenti si aggiungono sempre in fondo alla coda. Per costi e tempi vedi [Addestramento e ricerca](help:mechanic/training).

### L'ordine per le nuove unità <!-- #new-units-order -->

Quando un edificio ha un ordine per le unità che produce (un punto di raccolta, o «vai a tagliare legna là»), l'immagine dell'ordine appare nell'angolo in basso a sinistra dello schermo. Per darlo, con l'edificio selezionato, fai clic destro sul terreno o su un bersaglio: vedi [Ordini](../../controls/orders.md#a-buildings-new-units).

## Pulsanti delle formazioni <!-- #formation-buttons -->

![Il disco delle formazioni nel pannello di selezione, con una Linea selezionata](shot:hud-formation-buttons)

Quando è selezionata una formazione, la finestra del [pannello di selezione](selection-panel.md) contiene il disco delle formazioni, come nel gioco originale: un cerchio diviso in quattro quarti, ognuno con la sua forma disegnata a punti.

| Quarto | Forma |
|---|---|
| In alto a sinistra | **Colonna**: punti in una fila verticale |
| In alto a destra | **Linea**: punti in una fila orizzontale |
| In basso a sinistra | **Cuneo**: un triangolo di punti |
| In basso a destra | **Cerchio**: un rombo di punti |

- Il quarto della forma in uso è premuto (più chiaro).
- Se punti un quarto, si illumina e indica il nome della sua forma.
- Un quarto la cui forma ora non è possibile è grigio; se lo punti, ti dice perché (un esercito fantasma non può cambiare forma).
- Fai clic su un quarto per cambiare la forma della formazione; vedi [Formazioni](../../controls/formations.md#the-four-shapes).

Gli ordini della formazione (Sciogliere, la carica e gli altri) restano sulle [nocche](#knuckle-buttons) lungo il bordo.
