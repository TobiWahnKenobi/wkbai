---
title: Creare campagne e missioni
order: 235
translation-of: 2483cbc6a02a
---

# Creare campagne e missioni <!-- #making-campaigns-and-missions -->

In wkbai una campagna è un file, `campaign.json`, e anche gli obiettivi, gli eventi scatenanti, le finestre di testo e i percorsi della telecamera di una missione possono stare in un file, `mission.json`. Entrambi sono testo semplice, quindi puoi creare una campagna senza gli strumenti dell'originale e distribuirla in una [mod](mods.md). La schermata della campagna elenca tutte le campagne che trova, Kingmaker per prima ([la schermata della campagna](help:ui/frontend/campaign)).

## campaign.json <!-- #campaignjson -->

Una campagna è il file `Campaigns\<id>\campaign.json`, dove `<id>` è il nome della campagna. Viene letta da una mod (formato 3, [mod](mods.md#mod-format-3)), da `saved\Campaigns\<id>\` nella tua [cartella utente](../files.md#your-own-folder) o dai dati del gioco.

- **Kingmaker** viene convertita dal file `Campaigns\Kingmaker.cam` dell'originale quando la carichi, quindi non viene copiato niente del gioco, e si gioca esattamente come prima: le stesse province, gli stessi confini, gli stessi generali e la stessa distribuzione. Un file `Kingmaker\campaign.json` in una mod o in `saved` prende il posto della conversione, quindi una mod può modificare Kingmaker.
- **Il suo tipo:** `conquest` (una mappa di territori confinanti, come Kingmaker), `chapters` (i nodi in ordine) o `branching` (ciò che viene dopo dipende da come si vince un nodo; sotto).
- **La campagna:** il suo nome, l'immagine della mappa della campagna (se manca, la mappa è un semplice pannello con i segni e i nomi dei nodi), la storia mostrata all'inizio, le opzioni di partenza (le risorse e i progressi iniziali di Kingmaker, o una partenza fissa), il primo nodo, se i nodi vinti si possono rigiocare, e che cosa passa da un nodo al successivo (gli oggetti trasferiti: tutti, nessuno o un elenco).
- **Un calendario:** un anno e una stagione di partenza, che avanzano di una stagione, di un anno o di alcune stagioni per ogni nodo vinto. La data è conservata nella campagna, e la sua stagione è quella in cui comincia il nodo.
- **L'ambiente:** giorno e notte, stagioni, tempo, latitudine e clima, nella stessa forma del blocco `environment` di una [cartella di mappa](../ui/editor/map-format.md), per l'intera campagna e per ogni nodo. Una campagna senza queste voci si gioca come Kingmaker, con tutto disattivato.
- **Un nodo** è una battaglia: il suo livello, il nome, il bonus e il testo della storia, la sua regione sulla mappa e il suo segno, i nodi confinanti, i nodi che devono essere vinti prima (`requires`), i nodi che sblocca (`unlocks`) e il livello di ogni generale IA (Recluta, Veterano, Élite; [avversari IA](ai-opponents.md)). I generali della storia si possono assegnare a nodi scelti; gli altri sono distribuiti per livello in base al seme della campagna.
- **Il testo** è scritto nel file, oppure indicato con la chiave di una riga dei testi del gioco (`Languages\Language.txt`, o le aggiunte di una mod).
- Un nodo è vinto quando il suo script chiama `CONQUER_LEVEL`. La campagna conserva allora il nodo, gli oggetti trasferiti e la nuova data. Rigiocare un nodo non cambia niente.

## Campagne ramificate <!-- #branching-campaigns -->

In una campagna ramificata (`campaign.json` versione 2) il modo in cui si vince un nodo decide quello successivo.

- **Esiti:** una missione si vince con un esito che ha un nome, per esempio `spared` o `razed`. Ogni esito di un nodo indica i nodi che vengono dopo, i flag che imposta e un finale proprio; `*` vale per ogni altro esito. Il nodo successivo può dipendere anche dai flag.
- **La fine:** quando l'esito con cui è stato vinto un nodo non porta da nessuna parte, quel ramo è finito, e la mappa della campagna dice che la campagna è giunta alla fine.
- **Introduzione e finale:** una campagna, e ogni nodo, può avere dei passi mostrati prima (introduzione) o dopo la prima vittoria (finale). Un passo è un testo in un riquadro con OK, un video (riprodotto come il video introduttivo) o un **livello cinematografico**: un livello giocato con una missione propria che non fa vincere niente; quando finisce, la mappa della campagna prosegue, e se lo lasci dal menu viene saltato.

## Esiti e flag <!-- #outcomes-and-flags -->

I flag sono numeri con un nome che passano da una missione all'altra, per esempio se hai mostrato clemenza. La partita di un nodo comincia con i flag della campagna; il suo script li legge e li imposta. Quando il nodo è vinto, i flag della partita e quelli dell'esito sono conservati nella campagna, insieme all'esito stesso. Un flag mai impostato vale 0. Come per gli oggetti, rigiocare un nodo non cambia niente.

## mission.json <!-- #missionjson -->

Un nodo può indicare un file `mission.json` (un nome da solo si riferisce alla cartella della campagna). Contiene:

- **Obiettivi**, ognuno con il suo testo e un segno sulla minimappa, mostrati, in grigio o nascosti, e segnati come raggiunti.
- **Eventi scatenanti**, controllati ogni secondo di tempo di gioco: all'inizio, dopo alcuni secondi, in base a un flag, a un oggetto di un giocatore, alle unità di un giocatore vicino a un luogo, quando gli oggetti di un alias non ci sono più, quando un obiettivo o un altro evento si è compiuto, e qualsiasi combinazione di questi (tutti, uno qualsiasi, nessuno). Un evento scatta una volta sola, o ogni secondo finché la condizione vale, e può essere disattivato all'inizio.
- **Azioni:** obiettivi e segni, finestre di testo di una o più pagine (con un massimo di 4 pulsanti, ognuno con azioni proprie, per una scelta), flag e oggetti impostati o aumentati, percorsi della telecamera, sequenze cinematografiche, eventi attivati e disattivati, azioni dopo alcuni secondi, vittoria con un esito, sconfitta, blocco del tempo e dell'interfaccia.
- **Percorsi della telecamera** fatti di posizioni chiave, ognuna con il punto in cui si trova la telecamera, il punto che guarda e i secondi per arrivarci.
- **Sequenze cinematografiche** (l'introduzione, il finale o qualsiasi azione): l'interfaccia è nascosta e il tempo fermo mentre la telecamera segue un percorso e appare una finestra di testo; finiscono con OK, con un pulsante o allo scadere del tempo del percorso.
- **Impostazioni:** un blocco sull'ambiente, applicato dopo quelli della campagna e del nodo.

Quando il nodo comincia, wkbai trasforma la missione in un normale script dei dati di gioco, quindi funziona come le missioni dell'originale: la [finestra degli obiettivi](help:ui/hud/objectives), le finestre di testo, i percorsi della telecamera e il blocco del tempo. Una partita salvata durante una missione conserva la missione, che dopo il caricamento prosegue; lo stesso vale per le registrazioni.

## Nuove parole per gli script <!-- #new-script-words -->

Gli script dei dati di gioco, compresi quelli di una missione, hanno quattro parole nuove:

| Parola | Tipo | Che cosa fa |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | azione | fa vincere il livello, come il `CONQUER_LEVEL` dell'originale, con un esito per una campagna ramificata (senza esito, come prima) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | azione | imposta un flag della campagna |
| `CAMPAIGN_FLAG "<name>"` | valore | un flag della campagna, 0 se non è mai stato impostato |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | valore | quanti personaggi dei giocatori si trovano entro quel numero di metri dal luogo |

## Controllare e convertire <!-- #checking-and-converting -->

Da un prompt dei comandi nella cartella di wkbai:

- `wkbai --campaign check <id>` carica una campagna e dice che cosa c'è di sbagliato; `wkbai --campaign list` elenca le campagne trovate, con la provenienza di ognuna.
- `wkbai --campaign convert` scrive la conversione di Kingmaker in `exported\Campaigns\Kingmaker\campaign.json`, nella tua cartella utente, come punto di partenza per la tua.
- `wkbai --mission check <mission.json>` controlla una missione; `wkbai --mission compile <mission.json>` ne scrive lo script dei dati di gioco in `exported\Missions`.

Un file sbagliato viene rifiutato con l'indicazione del motivo, e così anche una versione del formato più recente di quella che il tuo wkbai sa leggere.

## L'esempio: Jarl's Ford <!-- #the-sample-jarls-ford -->

Il codice sorgente di wkbai (non il gioco installato) contiene una campagna d'esempio, `samples\JarlsFord`: una mod di formato 3. Copia la cartella nella tua cartella delle mod e la schermata della campagna elencherà «Jarl's Ford» accanto a Kingmaker. Si gioca sulla mappa Quattro picchi dell'originale, quindi non contiene niente del gioco, e tutto il suo testo è nei suoi file.

- Quattro nodi: il guado, poi la dimora dello jarl o l'inseguimento, poi la corona.
- Il guado ha un testo d'introduzione e un livello cinematografico (la telecamera gira attorno al guado). Finisce con una scelta: risparmiare lo jarl (il flag `mercy` diventa 1 e poi viene la dimora) o bruciare la sua dimora (poi viene l'inseguimento), ognuna con un finale proprio.
- La dimora legge il flag: se c'è stata clemenza, gli uomini dello jarl portano oro e cibo. La corona, che chiude entrambi i rami, lo legge di nuovo per le sue ultime parole.

> wkbai: le campagne dell'originale sono file `.cam` e le loro missioni soltanto script dei dati di gioco; campaign.json, mission.json, le ramificazioni, i flag e le quattro parole per gli script sono propri di wkbai.
