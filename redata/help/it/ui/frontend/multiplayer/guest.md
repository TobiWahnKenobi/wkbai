---
title: Unirsi a una partita
order: 20
translation-of: ef531a1ae859
---

# Unirsi a una partita <!-- #joining-a-game -->

La sala dell'invitato: ciò che ha preparato l'ospitante, la chat e il tuo posto nella partita. L'ospitante decide la mappa e le regole; tu scegli una posizione, il tuo colore e la tua squadra, e dici quando sei pronto.

![La sala dell'invitato](shot:frontend-mpguest)

## Connessione <!-- #connection -->

La riga in alto: «Connessione a …» mentre si collega, «Connesso come» e il tuo nome una volta dentro, oppure, in rosso, che non c'è connessione o che l'ospitante ti ha respinto e perché (password errata, nessun posto libero, mod o versione non compatibili, partita bloccata).

## La sala dell'ospitante <!-- #the-hosts-lobby -->

Il nome della mappa, poi una riga per ogni posizione di partenza: numero, giocatore, colore, squadra e «pronto» per ogni invitato che lo è. La tua riga è arancione, l'ospitante e gli altri invitati sono in verde, i generali IA in giallo, le posizioni vuote in grigio.

Con un clic su una posizione libera (di un generale IA o vuota) la chiedi all'ospitante. Se cambi posizione, non risulti più pronto.

Sotto l'elenco: per quanto tempo ogni giocatore può mettere in pausa la partita («Ogni giocatore può mettere in pausa per 5 min ogni 30 min di gioco», oppure «In questa partita la pausa è disattivata»). La velocità di una partita multigiocatore è fissa. Vedi [Tempo di pausa](host.md#pause-time).

## La mappa dell'ospitante <!-- #the-hosts-map -->

Se l'ospitante gioca su una mappa che non hai, o su una mappa con lo stesso nome di una tua ma diversa, compare una domanda: «Per giocare con questo ospitante devi scaricare la mappa …», con le dimensioni. **Scarica** prende la copia dell'ospitante; la riga in alto a destra mostra a che punto è. **Annulla** esce dalla sala.

La copia scaricata resta separata dalle tue mappe (nella cartella `netmaps` della tua cartella utente) e serve solo per le partite sulla mappa di quell'ospitante: la tua mappa con lo stesso nome resta com'è. Viene conservata per le partite future e per le loro registrazioni (le ultime 16 mappe). Il suo elenco viene scritto per intero: se durante la scrittura il gioco si blocca o va via la corrente, l'elenco resta com'era. Finché non hai la mappa dell'ospitante non puoi dichiararti pronto né prendere un posto in una partita in corso, e l'ospitante non può iniziare. Quando ti unisci a una partita già in corso, prima arriva la mappa e solo dopo lo stato attuale della partita.

Se al caricamento la mappa dell'ospitante risulta danneggiata, il tuo computer la rifiuta con un messaggio «Errore:» e wkbai si chiude; non gioca mai su una mappa rovinata.

## Il tuo colore e la tua squadra <!-- #your-colour-and-team -->

Nella tua riga, un clic sul colore passa al colore successivo, un clic sulla squadra alla squadra successiva (da 1 a 4, o nessuna). Sono richieste: le applica la sala dell'ospitante, e le vedi un attimo dopo.

## Unirsi a una partita in corso <!-- #joining-a-running-game -->

Se la partita è già cominciata, l'elenco mostra invece i posti che puoi prendere: le parti giocate da un generale IA e quelle il cui giocatore è uscito. Fai clic su una per giocarla. **Guarda la partita** (se l'ospitante ammette spettatori) ti fa entrare come spettatore; accanto è indicato quanti posti da spettatore sono liberi. Se gli spettatori dell'ospitante guardano attraverso un [server di ritrasmissione](../../../multiplayer/spectator-relay.md), al suo posto trovi **Guarda tramite il server di ritrasmissione**, che ti porta lì: la partita si vede con qualche minuto di ritardo. Se hai inserito la password degli spettatori e non quella dei giocatori, puoi solo guardare. «Nessun posto libero.» significa che puoi solo guardare, o non puoi entrare affatto. Il tuo computer riceve lo stato attuale della partita e si mette in pari in pochi secondi.

## Chat <!-- #chat -->

La metà destra della schermata: i messaggi della sala. Scrivi nella riga in basso e premi Invio per mandare il messaggio.

## Arruolamento <!-- #army-enlistment -->

In una partita Valhalla: al posto della chat apre il tuo riquadro [Arruolamento](../skirmish/army.md); premilo di nuovo per tornare alla chat. L'ospitante riceve il tuo esercito man mano che lo cambi.

## Pronto <!-- #ready -->

Dice all'ospitante che sei pronto; poi il pulsante diventa **Non pronto**, per ripensarci. L'ospitante può iniziare solo quando tutti gli invitati sono pronti.

## Indietro <!-- #back -->

Esce dalla sala della partita. Esc fa lo stesso.

> wkbai: la sala dell'invitato è propria di wkbai; quella dell'originale passava per GameSpy.
