---
title: Scheda Impostazioni
order: 20
translation-of: a504bd2dd240
---

# Scheda Impostazioni <!-- #settings-tab -->

La mappa e le regole della partita. All'inizio i valori sono quelli predefiniti del gioco originale, tranne «Senza nebbia di guerra», che è disattivato.

![La scheda Impostazioni in modalità normale](shot:frontend-skirmish-settings)

## Anteprima della mappa <!-- #map-preview -->

L'immagine della mappa scelta, in alto a sinistra. Se una mappa non ha immagine, al suo posto c'è il nome.

## Filtro per giocatori <!-- #players-filter -->

**Tutte** elenca tutte le mappe; i pulsanti rotondi da **2** a **8** elencano solo quelle per quel numero di giocatori. La mappa scelta resta selezionata se si trova ancora nell'elenco filtrato.

## L'elenco delle mappe <!-- #the-map-list -->

Le mappe su cui giocare, nella forma «Quattro picchi (2)»: il nome, poi il numero di posizioni di partenza. Prima vengono le mappe per la schermaglia, poi le province della campagna Kingmaker come mappe per la schermaglia, poi, con i loro nomi, le mappe salvate con l'[editor di mappe](../map-editor.md) e altre [cartelle di mappa](../../editor/map-format.md) (solo con «Tutte»). Una mappa chiamata «N Player …» si trova invece fra quelle per la schermaglia ([Dare il nome giusto per la schermaglia](../../editor/saving.md#name-it-for-skirmish)). Una cartella di mappa può avere un suo giorno, stagioni e tempo: la partita comincia con questi al posto delle impostazioni della [scheda Stagioni e tempo](weather.md) che hai lasciato sui valori predefiniti ([il giorno e il tempo propri della mappa](../../editor/map-format.md#the-maps-own-day-and-weather)). Fai clic su una mappa per sceglierla; la [scheda Giocatori](players.md) riassegna le posizioni. Una mappa il cui nome non comincia con «N Player» riceve una posizione per ogni partenza che contiene.

**Preparazione della mappa:** una cartella di mappa nuova o modificata viene prima compilata ([la cartella build](../../editor/map-format.md#the-build-folder)). Fino alla fine, una finestra «Preparazione della mappa» con una barra di avanzamento e la fase in corso copre la sala: circa 40 secondi per una mappa grande, una sola volta dopo ogni modifica. Nel frattempo il gioco non si blocca.

## Cibo, legna e oro iniziali <!-- #start-food-wood-and-gold -->

Quanto ha ogni giocatore di ciascuna risorsa all'inizio (solo in modalità normale). Da 0 a 100.000; all'inizio 500 di cibo, 500 di legna e 200 d'oro. **-** e **+** vanno a passi di 100 (l'oro di 50); tieni premuto un pulsante per andare più in fretta, tieni premuto Maiusc per passi dieci volte più grandi.

## Limite di popolazione <!-- #population-limit -->

Il massimo di persone (contadini e soldati) che può avere ogni giocatore: da 10 a 10.000, all'inizio 200, a passi di 10 (100 con Maiusc). Solo in modalità normale.

## Risorse casuali <!-- #randomise-resource -->

Se la pietra e l'oro della mappa restano dove li ha messi il suo autore. **Disattivato:** restano lì. **Basso**, **Medio** (all'inizio) o **Alto:** vengono tolti e ridistribuiti a caso, vicino a ogni maniero e su tutta la mappa, in quella quantità. Un clic passa alla scelta successiva.

## Modalità normale e modalità Valhalla <!-- #standard-mode-and-valhalla-mode -->

I due tipi di partita:

- **MODALITÀ NORMALE:** ogni giocatore comincia con una città e costruisce un'economia e un esercito.
- **MODALITÀ VALHALLA:** ogni giocatore comincia con un maniero e un esercito comprato con i punti risorsa nella [scheda Arruolamento](army.md). Catturare e tenere le bandiere dà punti vittoria; il primo giocatore che raggiunge il limite vince, e chi perde tutte le unità è sconfitto. Al posto dei valori delle risorse compaiono i cinque propri del Valhalla.

## Punti risorsa <!-- #resource-points -->

Solo Valhalla: i punti con cui ogni giocatore arruola il suo esercito. Da 0 a 100.000, all'inizio 2.500, a passi di 250.

## Punti per vincere <!-- #victory-point-limit -->

Solo Valhalla: i punti vittoria che fanno vincere la partita. Ogni bandiera in tuo possesso ti dà punti ogni secondo. Da 1.000 a 1.000.000, all'inizio 10.000, a passi di 1.000.

## Cibo nel Valhalla <!-- #valhalla-mode-food -->

Solo Valhalla: il cibo che ogni giocatore ha per sfamare l'esercito. Da 0 a 1.000.000, all'inizio 20.000, a passi di 1.000.

## Vite per unità <!-- #unit-lives -->

Solo Valhalla: quante volte ritorna un'unità caduta. 0 è **Infinite**, il valore predefinito; altrimenti da 1 a 100.

## Bandiere catturabili <!-- #capturable-flags -->

Solo Valhalla: quante bandiere da contendersi vengono piazzate sulla mappa. Da 0 a 20, all'inizio 4.

## Squadre vicine <!-- #team-placement -->

Se nella scheda Giocatori sono scelte delle squadre, i compagni partono da posizioni vicine sulla mappa invece che da quelle dell'elenco. Ogni giocatore mantiene il suo colore. Disattivato all'inizio.

## Inizia in pausa <!-- #start-paused -->

Propria di wkbai, disattivata all'inizio, solo in giocatore singolo. Attivata: la partita aspetta appena caricata, e sullo schermo compare «La partita è in pausa. Premi P per iniziare.» (con il tuo [tasto di pausa](../../../controls/keys.md#game), se l'hai cambiato). Finché non premi il tasto, IA, unità, tempo atmosferico e orologio restano fermi. Intanto puoi guardarti intorno e dare ordini; le tue unità si mettono in marcia appena la partita comincia, ma il prezzo di un'unità che addestri viene scalato subito.

È un'unica impostazione per tutte le partite in giocatore singolo: le schermaglie, la [campagna](../campaign-map.md#start-paused), i [tutorial](../tutorial.md#start-paused), i [salvataggi e le registrazioni](../load.md#start-paused) e un livello ricominciato. Si trova in ognuna di queste schermate e viene salvata subito per tutte le partite successive. Le partite multigiocatore, i brevi livelli cinematici di una campagna e l'editor di mappe non aspettano mai.

## Pezzo del re <!-- #king-piece -->

Solo in modalità normale. Ogni giocatore riceve un re davanti al suo maniero, con uno stendardo; se il tuo re muore, hai perso. Disattivato all'inizio.

## Senza nebbia di guerra <!-- #clear-fog-of-war -->

Attivato: tutti vedono l'intera mappa per tutta la partita. Disattivato (il valore predefinito di wkbai): vedi solo ciò che vedono le tue unità e i tuoi edifici, e le zone già esplorate restano in penombra. Vedi [nebbia di guerra](help:mechanic/fog-of-war).

## Consenti la diplomazia <!-- #allow-diplomacy -->

Attivato e senza squadre: i giocatori possono cambiare le loro relazioni durante la partita (offrire alleanze, fare la pace, dichiarare guerra). Con le squadre, invece, queste restano invariate per tutta la partita in ogni caso, e i compagni possono mandarsi tributi. Vedi [diplomazia](help:mechanic/diplomacy).

## Visuale di squadra <!-- #team-reconnaissance -->

Attivato: ogni giocatore comincia con la ricerca che permette agli alleati di vedere ciò che vedono le unità degli altri.

## Tribù barbare <!-- #barbarian-tribes -->

Attivato: una o due capanne barbare compaiono in luoghi casuali raggiungibili da un maniero. I barbari sono un giocatore a sé, ostile a tutti. Le guardie di un villaggio escono dal cerchio di capanne per combattere i nemici che si avvicinano, e i suoi razziatori partono dal margine del villaggio.

## IA aggressiva <!-- #aggressive-ai -->

Proprio di wkbai, attivato all'inizio: i generali IA tengono meno contadini e attaccano ogni volta che possono permettersi un esercito. Disattivato: giocano come li fanno giocare i soli script dell'originale. Una [IA Lua](players.md#ai) lo richiede attivato.

## Contadini gratis per l'IA <!-- #free-peasants-for-the-ai -->

Proprio di wkbai, attivato all'inizio (in modalità normale, con «IA aggressiva» attivato): per i primi 20 minuti ogni generale IA riceve ogni 30 secondi 50 di cibo, il prezzo di un contadino. Ne ricevono tutti la stessa quantità, 2.000 di cibo in tutto; i giocatori umani non ricevono nulla. Disattivato: i generali IA cominciano alle tue stesse condizioni. In entrambi i casi, un'IA rimasta con meno di 4 contadini e troppo poco cibo per addestrarne uno riceve il cibo per il prossimo. Una partita salvata prima che wkbai avesse questa impostazione continua senza contadini gratis.

## Registra partita <!-- #record-game -->

Proprio di wkbai, disattivato all'inizio: la partita viene registrata, per riguardarla da [Carica partita > Registrazioni](../load.md#replays). Una registrazione contiene solo le impostazioni e gli ordini dati, quindi resta piccola.

## Nel multigiocatore <!-- #in-multiplayer -->

La sala dell'ospitante ha altre impostazioni in questa scheda, vedi [la sala dell'ospitante](../multiplayer/host.md#the-hosts-settings): «Blocca server», «L'IA sostituisce i giocatori che escono», «Ammetti spettatori» e le regole per le mod, le versioni e i giocatori agenti degli invitati.

> wkbai: ci sono tutti gli interruttori e i valori dell'originale, con le stesse impostazioni predefinite, tranne «Senza nebbia di guerra», che wkbai lascia disattivato.
