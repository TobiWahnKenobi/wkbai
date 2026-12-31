---
title: Carica partita
order: 30
translation-of: ba703abaa134
---

# Carica partita <!-- #load-game -->

Apre un salvataggio o riproduce una partita registrata. Ci arrivi dal [menu principale](main.md) e dal [menu di gioco](ingame-menu.md).

![Carica partita con l'elenco dei salvataggi](shot:frontend-load)

## Le schede <!-- #the-tabs -->

- **Schermaglia:** tutti i salvataggi: i tuoi e gli scenari salvati inclusi nel gioco (come «Mastio di Marjoria»).
- **Campagna** e **Multigiocatore:** per ora grigie. I salvataggi non sono ancora divisi per modalità, quindi stanno tutti sotto «Schermaglia».
- **Registrazioni:** le partite registrate, vedi sotto.

## L'elenco <!-- #the-list -->

Una riga per ogni salvataggio, con il suo nome. Fai clic su una riga per selezionarla; un doppio clic carica subito la partita. La rotella del mouse fa scorrere l'elenco; se i salvataggi non ci stanno tutti, puoi usare anche la barra di scorrimento a destra.

## Registrazioni <!-- #replays -->

Le partite registrate con **Registra partita** nella [scheda Impostazioni](skirmish/settings.md#record-game) della sala della schermaglia, dalla più recente, in quattro colonne:

- **Nome:** il nome della registrazione (all'inizio la mappa, la data e l'ora).
- **Mappa:** la mappa su cui si è giocato.
- **Data:** quando è stata registrata.
- **Durata:** quanto è durata la partita.

Una registrazione rigioca l'intera partita nel gioco stesso, così com'è andata, senza nebbia di guerra. Durante la riproduzione puoi metterla in pausa, cambiarne la velocità e saltare in avanti; vedi [guardare una registrazione](help:ui/hud/replay).

![La scheda Registrazioni](shot:frontend-load-replays)

## Carica <!-- #load -->

Carica il salvataggio selezionato o avvia la registrazione selezionata. Un doppio clic su una riga fa lo stesso.

## Rinomina <!-- #rename -->

Solo nella scheda Registrazioni: dà un nuovo nome alla registrazione selezionata. Si apre una casella con il nome da cambiare; **OK** (o Invio) conferma il nuovo nome, **Annulla** (o Esc) lascia quello di prima. Cambia solo il nome mostrato, non la cartella della registrazione.

## Elimina <!-- #delete -->

Elimina il salvataggio selezionato, dopo averti chiesto conferma. Si possono eliminare solo i salvataggi fatti da te; per i salvataggi e i livelli del gioco non è possibile, e il pulsante resta grigio. Insieme al salvataggio spariscono anche i file che lo accompagnano.

## Inizia in pausa <!-- #start-paused -->

L'impostazione a destra di «Indietro», disattivata all'inizio. Attivata: un salvataggio o una registrazione aspetta appena caricato. Il salvataggio mostra il tempo atmosferico, il vento e la marea con cui è stato salvato, e riprende quando premi il tasto di pausa (P). La registrazione parte con il suo [tasto di pausa](../../controls/keys.md#replays) (all'inizio anch'esso P) o con il pulsante di riproduzione; un salto in avanti la fa avanzare e la lascia in pausa. È la stessa impostazione della sala della schermaglia: vedi [Inizia in pausa](skirmish/settings.md#start-paused).

## Indietro <!-- #back -->

Torna alla schermata da cui sei arrivato. Esc fa lo stesso.

## Consigli <!-- #tips -->

- I tuoi salvataggi si trovano nella tua cartella utente, `%APPDATA%\wkbai\saved\Save_Games`, mai nella cartella del gioco.
- Una partita multigiocatore salvata si riprende da [Multigiocatore > Carica partita](multiplayer/index.md#load-game), non da qui, così anche gli altri giocatori possono tornare al loro posto.

> wkbai: le registrazioni sono proprie di wkbai. I salvataggi usano il formato di testo del gioco originale.
