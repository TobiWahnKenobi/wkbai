---
title: Strumenti per sviluppatori e trucchi
order: 90
translation-of: dbccd16ab578
---

# Strumenti per sviluppatori e trucchi <!-- #developer-and-cheat-tools -->

Queste finestre sono per chi crea mod, per chi fa prove e per i curiosi. Mostrano, e permettono di cambiare, l'intero stato della partita: perciò sono **tasti dei trucchi** e funzionano solo

- in **giocatore singolo**,
- non in una registrazione,
- con la **modalità trucchi** attivata nelle impostazioni della schermaglia, o in un livello aperto per la modifica.

Altrove i tasti non fanno nulla. Sono semplici finestre di lavoro: puoi spostarle e cambiarne le dimensioni. Come l'[editor di mappe](#map-editor), sono nella [lingua](help:option/language) che hai scelto, dove quella lingua ha i loro testi. I nomi presi dai file del gioco (oggetti, proprietà, ordini) restano come sono nei file.

## Finestra del server (Ctrl+F1) <!-- #server-window-ctrlf1 -->

Azione [Finestra del server](keys.md#cheat-keys-cheat-mode-only). La partita come la conosce il server, cioè com'è davvero, nebbia di guerra o no:

- **Messaggi del server:** che cosa ha detto il server.
- **Albero degli oggetti (server):** ogni oggetto della partita, giocatore per giocatore.
- **Proprietà dell'oggetto (server):** l'oggetto scelto nell'albero: le sue proprietà (valori), gli associati, gli ordini e i compiti.
- **Altre finestre**, per esempio le caselle della mappa.

Quando è aperta, la finestra del server occupa lo schermo al posto del gioco. **Ctrl+F1** la richiude, sempre. (F1 da solo apre la guida.)

## Debugger (F2) <!-- #debugger-f2 -->

Azione [Debugger](keys.md#cheat-keys-cheat-mode-only). La partita come la vede il tuo schermo:

- **Messaggi del client**, **Albero degli oggetti (client)** e **Proprietà dell'oggetto (client)**, come sopra, per ciò che sa il tuo client. Un clic sinistro sul campo di battaglia sceglie l'oggetto sotto il mouse.
- **Telecamera:** dove si trova e dove guarda.
- **Piazzamento:** scegli un oggetto qualsiasi dei dati di gioco e piazzalo per un giocatore qualsiasi.
- **Diagnostica** e **Comandi:** le schede di quest'ultima danno ordini, creano unità e fanno sorgere edifici.
- **Debug dell'interfaccia client:** oggetti disegnati, fotogrammi al secondo e tempi dei fotogrammi, **Modalità sviluppo** (seleziona qualsiasi cosa, mostra i segnaposto dell'editor), il terreno visibile o no, la direzione del sole e il bump mapping.
- **Prove dei suoni ambientali** (in Debug dell'interfaccia client): scegli **Piccolo incendio boschivo**, **Grande incendio boschivo (ruggisce)** o **Caduta di un fulmine**, poi fai clic sulla mappa per farne partire uno lì (un clic destro o Esc chiude lo strumento; solo l'ospitante, con i trucchi attivati); un tuono davanti alla telecamera a 0,3, 1, 2,5 o 6 km, senza fulmine; i versi degli animali e i suoni del villaggio a richiesta (gabbiano, gufo, lupo, picchio, anatra, pecora, un'onda che si infrange, il crepitio del fuoco, colpi d'ascia, una campana di chiesa); e **In riproduzione**, cioè che cosa sta suonando l'[ambiente](../options/ambience.md) in quel momento.

## Pannello dell'ambiente (F9) <!-- #environment-panel-f9 -->

Azione [Pannello dell'ambiente](keys.md#cheat-keys-cheat-mode-only). Il giorno e la notte, le stagioni e il tempo di wkbai, come sono adesso (ora, stagione, tempo, temperatura, nuvole, pioggia, neve, umidità del suolo, ghiaccio, livello dell'acqua, luna), con i comandi per cambiarli all'istante. La rigidità di una stagione impostata qui (per esempio un inverno inclemente) vale subito per l'anno in corso, non solo dal prossimo. **Tipi di nebbia** attiva o disattiva i [tipi di nebbia](../mechanics/seasons-weather.md#the-kinds-of-fog) (con le stagioni attive), e quattro cursori al di sotto fissano l'intensità del tempo nebbioso, della nebbia mattutina, della nebbia marina e delle nubi sulle colline; tutto a sinistra decide di nuovo il tempo. Con le stagioni attive, **Nuvolosità** fissa quante nuvole ci sono, e **Banchi di nubi** quanto sono distribuite in modo irregolare ([banchi e schiarite](../options/graphics/sky-weather.md#clouds)): 0% un cielo uniforme, 100% l'intensità abituale, 200% la massima. **Base delle nuvole** fissa a che altezza stanno le nuvole basse (da 100 a 400 m), e **Sviluppo delle nuvole** quanto crescono in altezza (dal 25% al 200% di quanto è consueto con quel tempo; le nubi temporalesche mantengono la propria altezza). **Tempo successivo** mostra il tempo che segue a questo (**Non ancora estratto** finché non è deciso) e permette di sceglierlo, in una partita con un [clima](../mechanics/climate.md); **Veli in anticipo** fissa quanta parte delle nubi alte che arrivano [prima della pioggia](../options/graphics/sky-weather.md#clouds) c'è nel cielo. Muovere un cursore ne fissa il valore per tutti i giocatori della partita, e il valore viene salvato con essa; il pulsante lì accanto (**Casuale**, **Dall'aria**, **Dall'ora** o **Dal tempo**) lo restituisce al tempo. Il vento può soffiare da uno qualsiasi dei 16 punti della bussola. In fondo c'è la [marea](../mechanics/tides.md): il suo livello attuale, se sale o scende, quanto è vicina alla marea viva e le ore che mancano alla prossima alta e bassa marea; **Maree** le attiva o disattiva, ed **Escursione costa aperta** imposta per la partita l'escursione di marea viva di una costa aperta.

## Tempi dei fotogrammi <!-- #frame-timings -->

**Ctrl+F12** (azione [Tempi dei fotogrammi](keys.md#windows-and-tools), senza bisogno dei trucchi): quanto tempo ha richiesto ogni fotogramma al processore e alla scheda grafica negli ultimi secondi, e la quota di ogni parte del fotogramma. Serve a scoprire che cosa rallenta una mappa grande.

La riga sotto i grafici dice come arrivano i tempi della scheda grafica:

- **«Tempi GPU in ritardo di 2 fotogrammi»**: di quanto arrivano dopo l'immagine; qualche fotogramma è normale. Quando non ne arrivano per più di 60 fotogrammi, la riga diventa arancione: **«Nessun nuovo tempo GPU da ... fotogrammi»**.
- **«... di ... fotogrammi misurati»**: quanti fotogrammi hanno i tempi della scheda.
- **«saltati, GPU troppo in ritardo»**: fotogrammi senza tempi, perché la scheda aveva ancora troppi fotogrammi precedenti da finire.
- **«illeggibili»**: fotogrammi di cui la scheda non ha restituito i tempi.
- **«passate oltre il limite»**: parti di un fotogramma rimaste senza un tempo della scheda, perché il fotogramma ne ha troppe o disegna quella parte molto spesso. Una parte che non l'ha mai ricevuto mostra «-» nella tabella.

Le ultime tre compaiono solo quando ce n'è qualcuna.

## Editor di mappe <!-- #map-editor -->

**F8** (azione [Editor di mappe](keys.md#windows-and-tools)) apre l'editor di mappe sul livello in corso, in giocatore singolo, in un livello aperto per la modifica (menu principale, Editor, Editor di mappe). Vedi [l'editor di mappe](help:ui/editor).

## Controllo da agente <!-- #agent-control -->

wkbai può lasciare che un programma (un «agente», per esempio un assistente IA) giochi attraverso lo schermo, quando è attivato in **Opzioni > Controllo da agente**. Mentre è attivo:

- lo schermo dell'agente ha una scritta e una cornice, e ogni giocatore vede in cima allo schermo «[AGENT] Controllo da parte di agenti attivo per:» con i nomi;
- **Ctrl+Alt+F12** (azione [Controllo da agente: prendi i comandi](keys.md#game)) toglie mouse e tastiera all'agente; premilo di nuovo per restituirglieli.

Vedi [Controllo da agente](help:option/agentControl).
