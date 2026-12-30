---
title: Salvataggi e registrazioni
order: 220
translation-of: 5dcc459c965d
---

# Salvataggi e registrazioni <!-- #saves-and-replays -->

## Salvare <!-- #saving -->

- **Salva partita** e **Salva con nome** si trovano nel menu di gioco (Esc). I salvataggi vanno nella tua cartella personale (`saved\Save_Games` in `%APPDATA%\wkbai`), mai nella cartella del gioco.
- Un salvataggio contiene tutta la partita: ogni unità e ogni edificio con i suoi ordini (le pattuglie con le loro tappe e la prossima, il bersaglio del punto di raccolta di un edificio con il luogo in cui è stato visto l'ultima volta), le scorte e le ricerche dei giocatori, i rapporti, le offerte e lo stato dell'IA. Conserva anche i segni degli obiettivi sulla minimappa e, per un giocatore passato a un generale IA, che tipo di giocatore era prima, così chi ne riprende il posto lo gioca come prima. Una partita caricata riparte da dov'era: una formazione che si sta schierando o è in marcia prosegue con ogni membro al suo posto e al suo passo; un'unità che aspetta la fine di un'azione che non si può interrompere (un lanciarazzi che si aggancia, la salita da una torre d'assedio, la miccia di un carretto esplosivo) riceve comunque il suo ordine successivo; l'attacco a un nemico irraggiungibile viene comunque abbandonato; le unità inattive attivano ancora gli script che le aspettano, chi si allena si allontana ancora dal suo fantoccio, un contadino all'albero o nel campo continua proprio come avrebbe fatto, un'unità conserva la sua statura (e le sue frecce partono dalla stessa altezza), una freccia o un colpo in volo prosegue il volo, e un esercito dell'IA che ha smesso di inseguire un nemico in fuga lo lascia ancora in pace per il resto dei suoi 30 secondi; si conservano anche i valori che gli script del gioco tengono per ogni giocatore riguardo a un altro. Il [raggio visivo notturno](day-night.md#night-sight) resta corto com'era, e una [breve rivelazione](fog-of-war.md#brief-reveals) finisce quando sarebbe finita; un generale IA conserva il carattere e le impostazioni. Salvando di nuovo una partita caricata si ottiene lo stesso file. wkbai tiene le proprie aggiunte accanto al file di salvataggio: le impostazioni dell'IA, il tempo e la stagione, i travestimenti, la storia delle unità e la cronologia. Se ghiaccio, maree o correnti dei fiumi sono attivi, una partita caricata li ha fin dal primo istante, e così anche un invitato che si unisce, per la prima volta o di nuovo, a una partita in corso.
- **Caricare** (dal menu principale o dal menu di gioco) riporta la visuale di ogni giocatore umano alla sua posizione di partenza.
- **Eliminare:** dalla schermata Carica partita puoi eliminare i tuoi salvataggi; quelli del gioco non si possono eliminare.
- **Multigiocatore:** salva solo l'ospitante, e ogni invitato quando l'ospitante lascia una partita in corso ([multigiocatore](multiplayer.md#the-host)). Un salvataggio conserva i generali IA con cui si è giocato.

wkbai scrive i salvataggi nel formato di testo dell'originale e legge i salvataggi dell'originale.

## Che cosa un salvataggio non conserva <!-- #not-kept-by-a-save -->

- Il piano in corso dell'IA riparte da capo dopo il caricamento (città, eserciti e ordini restano).
- Le finestre di testo del gioco aperte al momento del salvataggio non tornano.
- Le unità e gli edifici che i dati di gioco non hanno (un salvataggio da una mappa o da una mod fatta per altri dati) vengono tralasciati, con tutto ciò che contengono; il resto della partita si carica.
- Un salvataggio danneggiato (una riga mancante, un numero fuori dai limiti) si carica comunque, senza ciò che non si può leggere. Uno troncato al punto da aver perso i dati di gioco o il livello non si può giocare: wkbai dice «Il salvataggio … è danneggiato o non è un salvataggio» e si chiude.

## Registrazioni <!-- #recordings -->

> **wkbai.** Registrare le partite e rivederle è possibile solo in wkbai.

- Attiva **Registra partita** nelle impostazioni della sala. Registra anche l'ospitante di una partita multigiocatore e, in una partita in lockstep, ogni invitato. Un invitato può anche registrare per conto suo le partite a cui si unisce ([l'opzione](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- Una registrazione non è un filmato: conserva l'inizio e ogni ordine dato, così la partita si può rigiocare esattamente com'è andata. Una partita di 25 minuti senza ordini umani occupa pochi byte; una con i tuoi un po' di più.
- Poiché la partita viene rigiocata, una registrazione fatta con un'altra versione di wkbai può andare diversamente dalla partita originale. Vale per le registrazioni della 0.9.2 o precedenti con giocatori IA o con tiri: ora l'IA gioca in modo diverso e i proiettili colpiscono le unità molto più spesso.
- Le registrazioni si trovano in `saved\Recordings`, una cartella per partita.
- Se non si può continuare a scrivere una registrazione (per esempio perché il disco è pieno), questa finisce all'ultima parte scritta per intero e la partita prosegue; il [log](../troubleshooting.md#the-log) lo segnala. La si può poi rivedere fino a quel punto. Una registrazione che non riesce nemmeno a cominciare non lascia nulla nell'elenco.

## Rivedere una partita <!-- #watching-a-replay -->

Apri **Carica partita → Registrazioni** ([comandi delle registrazioni](../ui/hud/replay-controls.md)). L'elenco mostra nome, mappa, data e durata di ogni registrazione; con *Rinomina* le dai un nome a tua scelta.

- Guardi dal punto di vista del giocatore registrato, **senza nebbia di guerra**, e non puoi dare ordini.
- **Comandi:** pausa e riproduzione (P), velocità da 0,5× a 16× (+ e − del tastierino numerico) e un salto in avanti. Una registrazione non può tornare indietro.
- **La barra di avanzamento** segna le battaglie della partita (rosso) e i nuovi insediamenti (bianco); fai clic su un segno per saltare a quel punto.
- **Gli annunci** in alto: battaglie e assedi, edifici finiti, distrutti o catturati, giocatori sconfitti e unità addestrate, con segni sulla minimappa. **L** apre il registro completo; fai clic su una voce per spostare lì la visuale.
- Una registrazione danneggiata si vede senza ciò che non si può leggere (un ordine per un'unità che non c'è viene tralasciato). Se non si può leggere affatto, viene rifiutata con un messaggio «Errore:» e wkbai si chiude.

![Una registrazione con i suoi comandi, la barra di avanzamento e l'annuncio di una battaglia](shot:mech-replay-viewer)
