---
title: Ospitare una partita
order: 10
translation-of: 20be6c3ceda5
---

# Ospitare una partita <!-- #hosting-a-game -->

La sala dell'ospitante è la [sala della schermaglia](../skirmish/index.md) con in più gli invitati che si sono uniti, una chat e alcune impostazioni. La partita gira sul computer dell'ospitante; quelli degli invitati la mostrano e inviano i loro ordini.

![La sala dell'ospitante con due invitati](shot:frontend-mphost)

## Gli invitati <!-- #the-guests -->

L'elenco accanto alla storia del generale, sotto «Giocatore (il tuo nome, ospitante)»: tutti gli invitati che si sono uniti. Per un invitato con una posizione vedi il numero e se è **pronto** o **non pronto**; per uno senza posizione solo il nome. «In attesa di altri giocatori…» significa che non è ancora arrivato nessuno.

- **Assegnare un posto a un invitato:** seleziona una posizione nell'elenco delle posizioni di partenza, poi fai clic sull'invitato. Un invitato può anche prendersi da sé una posizione libera (di un generale IA o vuota) dalla propria schermata.
- **Rimuovi:** compare in fondo alla riga sotto il mouse; un clic scollega quell'invitato.

## Chat <!-- #chat -->

Sotto gli invitati: i messaggi della sala. Scrivi nella riga in basso e premi Invio per mandare il messaggio.

## Offri su <!-- #offer-on -->

La riga in basso a sinistra: dove viene offerta la partita. La rete locale è sempre spuntata. Puoi spuntare ogni servizio di ricerca partite online che hai configurato, per elencare la partita anche lì; uno non ancora disponibile mostra il suo stato, e se ci passi sopra il mouse vedi di più. Se un servizio perde la connessione, wkbai accede di nuovo e rimette la partita in elenco da solo. Per configurare un servizio: le opzioni [Online](../../../options/online.md) e [Ospitare un server Nakama](../../../multiplayer/nakama-server.md).

## Giocatori agenti nella partita <!-- #agent-players-in-the-game -->

Quando un invitato (o tu) lascia giocare un programma con il controllo da agente, una riga gialla in basso ne riporta il nome, in tutte le schede. La vedono tutti quelli che sono nella sala.

## Le impostazioni dell'ospitante <!-- #the-hosts-settings -->

Nella [scheda Impostazioni](../skirmish/settings.md) l'ospitante trova anche queste:

## Blocca server <!-- #lock-server -->

Attivato: non può più unirsi nessun invitato. Chi è già dentro resta. Se ospiti una nuova partita, il blocco si toglie.

## L'IA sostituisce i giocatori che escono <!-- #ai-takes-over-players-who-leave -->

Attivato all'inizio: quando un invitato lascia una partita in corso, un generale IA prende il comando della sua parte, con « (IA)» dopo il nome. Un altro invitato può poi prendere quel posto. Disattivato: quella parte non la gioca più nessuno.

## Ammetti spettatori <!-- #allow-spectators -->

Disattivato all'inizio. Attivato: gli invitati senza posizione possono guardare la partita, e ci si può unire a una partita in corso per guardarla. **al massimo** stabilisce quanti: da 1 a 12, all'inizio 4 (fino a 200 tramite un server di ritrasmissione). Gli spettatori vedono tutta la mappa e leggono i messaggi rivolti a tutti i giocatori; ciò che scrivono arriva solo agli altri spettatori.

**Spettatori: come invitati** o **tramite il server di ritrasmissione** stabilisce dove guardano: come tuoi invitati, in diretta, o su un [server di ritrasmissione](../../../multiplayer/spectator-relay.md), che mostra loro la partita in ritardo (**Ritardo**) e se ne fa carico al posto del tuo computer. La password **Spettatori** nella schermata Multigiocatore permette di guardare ma non di giocare ([password](../../../multiplayer/spectator-relay.md#passwords)).

## Tempo di pausa <!-- #pause-time -->

**Pausa: 5 min a testa** e **ogni 30 min** (all'inizio): ogni giocatore, anche l'ospitante, può mettere in pausa la partita per tanti minuti ogni tanti minuti di gioco. Fai clic su uno dei due pulsanti per scorrere le scelte; con **Pausa: no** nessuno può mettere in pausa.

- Il tempo viene scalato a chi ha messo in pausa. Chiunque può premere P per riprendere, e non costa nulla.
- Quando un giocatore ha esaurito il suo tempo di pausa, la partita riprende da sola, e quel giocatore non può mettere di nuovo in pausa finché non comincia l'intervallo successivo. Durante la pausa il tempo di gioco è fermo, quindi una pausa lunga non fa passare prima un intervallo.
- Se un giocatore esce mentre la partita è ferma per la sua pausa, non la fa aspettare: la partita riprende subito.
- Quando la partita riprende da sola, la chat di tutti i giocatori dice perché («Anna ha esaurito il tempo di pausa (5 min ogni 30): la partita continua», oppure che Anna è uscita durante la pausa).
- Durante la pausa, la riga sotto la barra superiore dice chi l'ha chiesta e quanto tempo di pausa gli resta.
- In una partita multigiocatore la velocità di gioco non si può cambiare: resta quella normale, e i tasti + e − del tastierino numerico non fanno nulla.

## Mod <!-- #mods -->

Come devono essere le mod degli invitati (un clic passa alla scelta successiva):

- **Mod: stessa logica di gioco dell'ospitante** (all'inizio): le mod che cambiano le regole devono essere uguali alle tue; quelle che cambiano solo l'aspetto o i suoni sono libere.
- **Mod: l'ospitante invia le sue:** un invitato a cui mancano le tue mod che cambiano le regole ne riceve da te i file per questa partita, e alla fine torna alle sue mod.
- **Mod: nessuna ammessa:** gli invitati non possono avere alcuna mod.
- **Mod: solo quelle dell'ospitante:** gli invitati possono avere solo le mod che hai attive tu (o quelle indicate nell'impostazione [`modAllowList`](../../../options/config-file.md#modallowlist)).

Un invitato che non soddisfa la regola viene respinto con una spiegazione.

## Versioni <!-- #builds -->

Quale wkbai devono usare gli invitati (un clic passa alla scelta successiva):

- **Versioni: tutte quelle con questa versione di rete:** qualsiasi wkbai che usi la stessa versione di rete. È il minimo indispensabile: un invitato con un'altra versione di rete viene sempre respinto, con una spiegazione.
- **Versioni: quella dell'ospitante** (all'inizio): la stessa versione che hai tu, senza modifiche.
- **Versioni: identica a quella dell'ospitante:** un programma identico al tuo, verificato con un controllo quando l'invitato si collega.

## Giocatori agenti <!-- #agent-players -->

**Giocatori agenti: ammessi** (all'inizio) o **non ammessi**: se possono unirsi invitati la cui partita è giocata da un programma con il [controllo da agente](../../../options/agent-control.md).

## Inizia <!-- #start -->

Fa cominciare la partita quando ogni invitato ha una posizione (o può guardare) ed è pronto; vedi [perché Inizia è grigio](../skirmish/index.md#why-start-is-grey).

## Indietro <!-- #back -->

Chiude la sala e smette di ospitare: tutti gli invitati vengono scollegati. Esc fa lo stesso.

## Consigli <!-- #tips -->

- La modalità trucchi non è mai disponibile nel multigiocatore.
- Una partita multigiocatore salvata si ospita dalla scheda «Carica partita» della schermata Multigiocatore, vedi [la sala della partita salvata](mpload.md).

> wkbai: «Blocca server» viene dall'originale. Gli spettatori, l'IA che sostituisce chi esce, l'ingresso nelle partite in corso e i controlli su mod e versioni sono propri di wkbai.
