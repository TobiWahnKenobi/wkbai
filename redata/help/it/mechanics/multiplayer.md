---
title: Multigiocatore
order: 210
translation-of: cc8760a46149
---

# Multigiocatore <!-- #multiplayer -->

Una partita multigiocatore segue le regole di una schermaglia. Questa pagina spiega che cosa cambia quando si gioca con altre persone. Come si ospita una partita e come ci si unisce è spiegato nelle [schermate multigiocatore](help:ui/frontend/multiplayer).

## L'ospitante <!-- #the-host -->

- **Ogni computer calcola la partita** (lockstep, attivo per impostazione predefinita: [Ospita le partite in lockstep](../options/online.md#host-games-in-lockstep)). Gli ordini di tutti vanno all'ospitante, che li trasmette a turni a ogni computer con una frazione di secondo d'anticipo: così tutti i computer li eseguono nello stesso istante e ottengono la stessa partita. Il traffico è poco: circa 1 kB al secondo in una partita a sei con generali IA.
- **La verifica:** ogni pochi passi l'ospitante confronta la sua partita con quella di ciascun invitato. Un invitato la cui partita è diversa ne esce (un generale IA gioca al suo posto) e può [unirsi di nuovo](#during-the-game) subito; gli altri continuano a giocare.
- **Se l'opzione è disattivata,** la partita gira solo sul computer dell'ospitante: gli altri gli inviano i loro ordini e ricevono ciò che accade (da 7 a 9 kB al secondo nella stessa partita).
- **Se l'ospitante lascia** una partita in corso, la partita finisce e ogni invitato la salva (`saved\Save_Games\Host left <date time>.sav`). Uno di loro può ospitare quel salvataggio dal menu Multigiocatore e gli altri si uniscono di nuovo. Se l'ospitante lascia una partita già conclusa, questa termina e basta.
- **Fino a 8 giocatori**, tra persone e generali IA.
- **Ogni giocatore comanda solo la propria parte:** un invitato non può dare ordini, eliminare o costruire con le unità e gli edifici di un altro giocatore.
- **È l'ospitante a salvare** (e gli invitati quando l'ospitante se ne va). Caricando una partita multigiocatore salvata si apre la sua sala: ogni giocatore salvato va all'invitato con lo stesso nome, oppure lo assegna l'ospitante; quelli che nessuno prende sono giocati da generali IA.
- **I generali IA dell'ospitante:** i generali creati dall'ospitante nell'[Editor dei generali IA](help:ui/frontend/generaleditor) vengono inviati a ogni invitato per la partita (i file dell'invitato restano come sono). Un salvataggio li conserva: una partita caricata usa quindi i generali con cui è cominciata, anche su un computer che non li ha. Il file di un generale oltre i 4 MB (uno modificato pesa pochi kB) non viene inviato; il file di log dell'ospitante lo indica, e gli invitati usano il proprio.
- **La modalità trucchi** non è mai disponibile se ci sono invitati.

## Prima dell'inizio <!-- #before-the-start -->

- Ogni persona deve scegliere un colore diverso da quello degli altri e premere Pronto.
- Le squadre, Consenti la diplomazia e Visuale di squadra stabiliscono i rapporti ([diplomazia](diplomacy.md)).
- **I porti** ci sono solo se non gioca nessun generale IA ([navi](naval.md)).
- **Password** e **Blocca server** tengono fuori gli estranei: un server bloccato rifiuta nuovi invitati; chi è già dentro resta.

## Durante la partita <!-- #during-the-game -->

- **Chat:** Invio (o Tab) apre una riga per tutti; Tab nella riga la limita ai tuoi alleati ([Chat](../ui/hud/chat.md#typing-a-message)).
- **Un giocatore che esce:** con *L'IA sostituisce i giocatori che escono* (attivo per impostazione predefinita) un generale IA casuale prende in mano la sua città e il suo esercito, e tutti ne vengono informati. Altrimenti la parte di quel giocatore resta inattiva.
- **Unirsi a una partita in corso:** un invitato che si collega più tardi può prendere il posto di un giocatore guidato dall'IA (o abbandonato dalla persona che lo guidava), oppure guardare. Riceve la partita così com'è e si mette in pari in pochi secondi.
- **Cominciare insieme:** l'orologio resta fermo finché l'ospitante e tutti gli invitati che giocano non hanno caricato la mappa, così la partita comincia per tutti alla sua ora di inizio. L'ospitante aspetta la propria schermata per tutto il tempo necessario, e poi un invitato fino a 3 minuti.
- **Attesa:** quando il computer o la connessione di un invitato trattiene la partita per più di un secondo, tutti vedono «In attesa: <nome>…» con i secondi. Dopo un minuto quell'invitato esce dalla partita, come chi ha una partita diversa. Un invitato che non riceve nulla dall'ospitante vede «In attesa dell'ospitante…». Se il computer di un invitato non invia nulla per 15 secondi durante la partita, l'ospitante lo scollega.
- **Escluso o scollegato:** un invitato che è stato tolto dalla partita, o che ha perso la connessione, vede una finestra che ne spiega il motivo, con **Unisciti di nuovo** (alla stessa partita) e **Menu principale**. Se la partita è stata fermata per tutti, c'è solo **Menu principale**.
- **Gli spettatori** (se l'ospitante li ammette, fino a un numero stabilito) vedono tutta la mappa e le statistiche di ogni giocatore, ma non possono intervenire. L'ospitante può mandarli a un [server di ritrasmissione](../multiplayer/spectator-relay.md), che mostra loro la partita con qualche minuto di ritardo, così ciò che vedono non può aiutare un giocatore. Leggono la chat rivolta a tutti i giocatori (non quella agli alleati); la loro arriva solo agli altri spettatori ([la chat degli spettatori](../ui/hud/chat.md#spectators-chat)).
- **L'ospitante controlla gli ordini degli invitati:** un ordine verso un punto che non può trovarsi sulla mappa (un movimento, un edificio, una pattuglia, un punto di raccolta) viene rifiutato, e così un punto di raccolta su un'unità o un edificio che non c'è. Se un invitato invia molti più messaggi di quanti un giocatore possa inviarne, quelli in eccesso vengono scartati; le brevi raffiche, per esempio un ordine a una selezione numerosa, vanno bene. Un invitato può rispondere solo alle finestre di testo del gioco che gli sono state mostrate, e interrompere solo le riprese che gli sono state mostrate. In ogni caso tutti i computer giocano la stessa partita.
- **Valgono le opzioni dell'ospitante:** un'opzione che cambia lo svolgimento del gioco, come [Formazioni miste migliorate](../options/controls/mouse.md#improved-mixed-formations), è per tutti gli invitati quella dell'ospitante. L'impostazione dell'invitato non viene cambiata e torna a valere nelle sue partite.
- **I giocatori sconfitti** possono restare a guardare; in quel caso vedono tutto, e la loro chat arriva solo a chi guarda, quindi non possono riferire ai giocatori ciò che vedono.

## Mod e versioni <!-- #mods-and-versions -->

- Tutti devono avere una versione di wkbai compatibile. L'ospitante sceglie il grado di severità: la stessa versione di rete, lo stesso programma (predefinito) o una copia identica. La versione di rete deve essere in ogni caso la stessa, e cambia quando le partite del vecchio e del nuovo wkbai non si svolgerebbero più allo stesso modo; un invitato che ne ha un'altra viene respinto, e gli vengono indicate le due versioni. È cambiata dopo la 0.9.2, quindi questo wkbai non può giocare online con la 0.9.2 o precedenti. La regola più semplice: tutti installano la stessa versione.
- **La mappa**: un invitato che non ha la mappa dell'ospitante (una cartella di mappa propria di wkbai), o ne ha una diversa con lo stesso nome, scarica nella sala la copia dell'ospitante; poi tutti i computer giocano la stessa mappa. Vedi [unirsi a una partita](../ui/frontend/multiplayer/guest.md#the-hosts-map). La prima volta che un computer carica una partita, crea le [transizioni del terreno](../ui/editor/map-format.md#generated-transitions), e può volerci un po', con un contatore nella schermata di caricamento; intanto gli invitati restano collegati all'ospitante.
- **Le mod che cambiano le regole** (dati di gioco, mappe, livelli) devono corrispondere a quelle dell'ospitante, a meno che questi non invii le sue agli invitati per la partita. Le mod che cambiano solo l'aspetto o i suoni sono libere. L'ospitante può anche non ammettere mod, o ammettere solo le proprie. Vedi [mod](mods.md#mods-in-multiplayer). Se un file di mod, un'IA o una mappa ricevuti hanno il nome che Windows dà a un dispositivo (`CON`, `NUL`, `COM1.lua` e simili), vengono tralasciati; le mod di un ospitante possono contare al massimo 100000 file.

> **wkbai.** Il servizio GameSpy dell'originale non esiste più da tempo; wkbai ha un suo sistema per trovare le partite e un suo protocollo di rete, quindi non può giocare contro il gioco originale. Il lockstep, la possibilità di unirsi a partite in corso, gli spettatori, il subentro dell'IA e il controllo della versione sono propri di wkbai.

![Una sala multigiocatore con due persone e un generale IA](shot:mech-multiplayer-lobby)
