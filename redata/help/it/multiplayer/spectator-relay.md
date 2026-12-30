---
title: Il server di ritrasmissione per spettatori
order: 62
parent: options
translation-of: 19e05ce0d9c1
---

# Il server di ritrasmissione per spettatori <!-- #the-spectator-relay -->

Un server di ritrasmissione è un piccolo programma, `wkbai-relay`, che trasmette una partita ai suoi spettatori. L'ospitante gli invia la partita una volta sola; il server la invia a ogni spettatore, fino a 200. Per la connessione e il computer dell'ospitante, 200 spettatori non pesano più di uno.

Il server mostra la partita **in ritardo**: di due minuti, se non cambi nulla. Così un giocatore non può aprire una seconda copia di wkbai come spettatore, né chiedere a un amico che guarda, per sapere dov'è il nemico in quel momento.

## Guardare tramite un server di ritrasmissione <!-- #watching-through-a-relay -->

Nella sala dell'ospitante, con **Ammetti spettatori** attivato, il pulsante accanto ad **al massimo** sceglie da dove guardano gli spettatori:

- **Spettatori: come invitati** (predefinito): si uniscono all'ospitante come gli invitati, fino a 12. Vedono la partita in diretta.
- **Spettatori: tramite il server di ritrasmissione**: guardano sul server impostato in [Opzioni > Online](../options/online.md#spectator-relay) dell'ospitante, fino a 200, con **il ritardo** previsto. In questo caso gli invitati dell'ospitante non possono guardare; la schermata dei posti li manda invece al server di ritrasmissione.

Quando la partita comincia, il computer dell'ospitante si collega al server di ritrasmissione e vi mette la partita. Se il server non è raggiungibile, la partita prosegue senza, e l'ospitante riprova ogni 10 secondi. Se il server è pieno, l'ospitante riprova un minuto dopo; se l'ID di partita che chiede è ancora in uso lì (una rivincita con lo stesso ID mentre l'ultima partita sta ancora finendo il suo ritardo), l'ospitante riprova quando quella partita è finita; se il server rifiuta la partita in modo definitivo (una chiave del server errata), la chat dell'ospitante dice perché e la partita prosegue senza spettatori. Un server che resta irraggiungibile o rifiuta viene segnalato una sola volta nella chat dell'ospitante, non a ogni tentativo (il log li riporta tutti). La partita dei giocatori non aspetta mai il server di ritrasmissione: né per trovarlo né per congedarsi; a fine partita l'ospitante aspetta al massimo 4 secondi un server che non risponde.

## Il ritardo <!-- #the-delay -->

**Ritardo: 120 s** (predefinito): con quanto ritardo rispetto ai giocatori gli spettatori vedono la partita. Fai clic per passare tra 0, 30, 60, 120, 180, 300 e 600 secondi. Con 0 lo spettatore vede la partita in diretta, e la sala ti avverte.

Il computer dell'ospitante trattiene la partita per tutto quel tempo prima di inviare qualcosa al server di ritrasmissione. Quindi nemmeno chi gestisce il server vede mai la partita in diretta. Quando la partita finisce, o l'ospitante la lascia per tornare al menu, il suo computer invia in una volta gli ultimi minuti, e il server li trattiene per il resto del ritardo: gli spettatori vedono anche la fine.

## Guardare <!-- #watching -->

Uno spettatore può guardare una partita su un server di ritrasmissione in tre modi:

- In **Multigiocatore > Cerca partite** seleziona una partita in corso che ha «(ritrasmissione)» nella colonna dei giocatori, e fai clic su **Guarda**.
- Unisciti all'ospitante: la schermata dei posti mostra **Guarda tramite il server di ritrasmissione** al posto di **Guarda la partita**.
- Scrivi `relay address/game id/host key` (indirizzo del server, ID della partita, chiave dell'ospitante) in **Indirizzo ospitante** (per esempio `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) e fai clic su **Guarda (ritrasmissione)**, o premi Invio. La chat dell'ospitante mostra la riga intera quando la partita è sul server («per guardarla usa ...»): passala agli altri così com'è.

Se la partita ha una password per gli spettatori, scrivila prima in **Password**. Se l'ospitante invia le sue mod agli invitati (**Mod: l'ospitante invia le sue**), il server di ritrasmissione le invia anche agli spettatori, solo per quella partita, come fa l'ospitante con un invitato. Viene tralasciato ogni file che ha il nome di un dispositivo di Windows (`CON`, `NUL`, `COM1.lua` e simili) o un nome che Windows non può creare, e da una partita non si accettano più di 100000 file. Il tuo computer carica la partita com'era qualche minuto fa e recupera il distacco. Poi prosegue al ritmo della partita, sempre indietro del ritardo. Gli spettatori vedono l'intera mappa e le statistiche di ogni giocatore, come gli altri spettatori. Possono scrivere solo agli altri spettatori del server. Non possono dare ordini: il server non passa niente da uno spettatore all'ospitante.

Se il server di ritrasmissione respinge uno spettatore, il computer di quest'ultimo dice sempre perché prima di fermarsi: una password errata, nessuna partita del genere sul server (forse non è ancora iniziata), l'ospitante assente per un momento, un'altra versione del gioco, nessun posto libero per spettatori, troppi tentativi o connessioni da un solo indirizzo, o una mappa propria dell'ospitante più grande di quanto il server conservi (installa la mappa, poi guarda di nuovo).

La partita di uno spettatore viene confrontata di continuo con quella dell'ospitante. Se a un certo punto è diversa («sincronia con l'ospitante persa»), fai clic su **Unisciti di nuovo**.

Se cade la connessione dell'ospitante al server di ritrasmissione, il server conserva la partita per un minuto e il gioco dell'ospitante ve la rimette da solo. Agli spettatori viene allora detto di unirsi di nuovo («il server di ritrasmissione ha perso per un momento l'ospitante»): guardala di nuovo nello stesso modo.

Uno spettatore con una connessione troppo lenta per stare al passo con la partita viene scollegato, e gli viene detto («la tua connessione al server di ritrasmissione era troppo lenta per questa partita»).

Ciò che un server di ritrasmissione invia ha dei limiti, così un server guasto o ostile non può sommergere un ospitante o uno spettatore: il suo messaggio di benvenuto, il nome della partita, l'ospitante, la mappa e i nomi dei giocatori vengono tagliati a 100 caratteri (il nome di una mod a 200), non si accettano più di 1000 mod, e delle sue righe se ne mostrano 300 in una volta, poi al massimo 100 al secondo. Una mappa offerta con un percorso assurdamente lungo viene tralasciata.

## La chiave dell'ospitante <!-- #the-hosts-key -->

Il computer dell'ospitante crea una chiave propria per ogni partita e con quella firma le sue verifiche della partita. Solo l'ospitante ha quella chiave, quindi un server di ritrasmissione non può mostrare ai suoi spettatori un'altra partita, o modificare questa, senza che i loro computer se ne accorgano. Non è mai il server a decidere quale sia la chiave dell'ospitante: il computer di uno spettatore la riceve per altre vie, da Cerca partite, dalla schermata dei posti dell'ospitante o dall'ultima parte dell'indirizzo scritto (`/host key`).

Se il computer di uno spettatore scopre che la partita non è quella dell'ospitante, smette di guardare e lo dice («non è la partita dell'ospitante»). Se il server non trasmette più le verifiche firmate dell'ospitante, si ferma lo stesso, dopo circa 20 secondi. L'indirizzo funziona anche scritto senza la parte `/host key`, ma allora la partita è affidabile solo quanto il server: la chat lo segnala.

## Password <!-- #passwords -->

L'ospitante ha due password nella schermata Multigiocatore:

- **Password**: quella che devono dare i giocatori. Vuota: può giocare chiunque.
- **Spettatori**: quella che devono dare gli spettatori (vuota: la stessa di Password). Un invitato che dà questa, e non quella dei giocatori, può solo guardare: non riceve né una posizione nella sala né un posto in una partita in corso. Vale in entrambe le modalità.

Il server di ritrasmissione non riceve mai la password, ma solo un valore di controllo ricavato da essa, e il computer di uno spettatore dimostra di conoscerla senza inviarla.

## Le impostazioni dell'ospitante <!-- #the-hosts-settings -->

In [Opzioni > Online](../options/online.md#spectator-relay):

- **Server di ritrasmissione per spettatori**: l'indirizzo del server, con `:port` (la porta) se non è 1235. Gli spettatori lo ricevono così come lo scrivi: con `localhost` o un indirizzo della tua rete (come `192.168.1.5`) possono guardare solo i computer che si trovano lì, e la tua chat lo segnala.
- **Chiave del server di ritrasmissione**: la chiave che ti dà il suo gestore. Un server senza chiave accetta qualsiasi ospitante.

## Ospitare un server di ritrasmissione <!-- #running-a-relay -->

`wkbai-relay` funziona su Windows, Linux e macOS e non ha bisogno di nessun file del gioco. Su Windows è fornito con wkbai; per Windows (x64, ARM), Linux (x86_64, arm64; Ubuntu 22.04, Debian 12 o più recenti) e macOS (un solo programma per Apple silicon e Intel, macOS 11 o successivi) il GitHub di wkbai lo compila anche a parte, come download che non richiede altre installazioni (un file .zip per Windows, un .tar.gz per Linux e macOS, ognuno con il server e le sue licenze). Avvialo con:

```
wkbai-relay --port 1235 --key <a long random text>
```

oppure metti le impostazioni in `relay.json`, nella cartella da cui lo avvii o accanto al programma stesso (così le trova anche quando funziona come servizio):

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB`: la più grande mappa propria dell'ospitante che il server conserva per gli spettatori che non l'hanno; a chi manca una mappa più grande viene detto di installarla. `maxModMB`: lo stesso per le mod dell'ospitante. `maxGameMB`: quanto il server conserva al massimo dello svolgimento di una partita (una vera partita richiede pochi MB all'ora); una partita che invia di più finisce sul server, e ai suoi spettatori viene detto perché. `maxTotalMB`: quanto il server conserva al massimo di tutte le sue partite insieme, in modo da stare nella memoria del computer: quando ne sono occupati i 7/8, le nuove partite vengono respinte («Server di ritrasmissione pieno») finché alcune non finiscono; oltre il limite non si conservano né una nuova mappa né nuove mod (ai loro spettatori viene detto di installarle), e finisce la partita di cui è conservato lo svolgimento più grande.

`snapshotAgeSeconds` (`--snapshot-age`): se uno spettatore arriva quando la copia della partita conservata dal server è più vecchia di così, viene chiesta all'ospitante una copia fresca, perché lo spettatore recuperi prima il distacco. `hostReturnSeconds` (`--host-return`): per quanto tempo il server conserva una partita il cui ospitante ha perso la connessione, in attesa del suo ritorno; poi la partita finisce.

`wkbai-relay --help` elenca le sue opzioni e ogni impostazione di `relay.json` con i valori ammessi e quello predefinito; il programma rifiuta un'opzione che non conosce, un'impostazione del tipo sbagliato o fuori dai valori ammessi (i limiti al massimo 4095, i secondi al massimo 86400), e un file `--config`, o un `relay.json` accanto a sé, che non riesce a leggere, e dice perché. Le sue prime righe mostrano di quale versione si tratta (il commit da cui è stata compilata) e tutte le impostazioni in uso, così puoi vedere che `relay.json` è stato letto; `wkbai-relay --version` mostra solo la prima riga. Un nome in `relay.json` che non conosce viene segnalato e tralasciato. Su macOS un server scaricato con un browser può essere bloccato perché proviene da uno sviluppatore non identificato: `xattr -d com.apple.quarantine wkbai-relay` ne permette l'esecuzione.

Ha bisogno della porta UDP 1235 (o della tua) aperta. Dai la chiave solo agli ospitanti che possono usare il tuo server; senza chiave chiunque può metterci delle partite. Il programma scrive nella sua console ciò che succede: partite registrate e finite, spettatori che arrivano e se ne vanno, rifiuti, spettatori con una connessione troppo lenta per la partita (a loro viene detto), e una volta al minuto ogni partita con la memoria del server che occupa (accanto a `maxGameMB`). Ciò che fanno le connessioni di un singolo indirizzo IP (rifiutate, in visione, in uscita) viene scritto in al massimo `logLinesPerMinute` righe al minuto, e altrettante sono riservate a ciò che fanno le partite che ospita per quell'indirizzo, così nessuno può riempirti il disco collegandosi di continuo; il resto è riassunto in una riga al minuto. Ctrl+C o Ctrl+Interr lo ferma, e su Windows anche la chiusura della sua finestra: prima avverte gli spettatori che il server si sta spegnendo.

`wkbai-relay --new-key` stampa una buona chiave (32 lettere e cifre casuali) da copiare in `relay.json`; una chiave più corta di 16 caratteri funziona, ma il server avverte che si può indovinare. Metti la chiave in `relay.json` e non nella riga di comando: gli altri utenti del computer possono vedere la riga di comando di un programma, ma non un file che puoi leggere solo tu.

### Come servizio su Linux <!-- #as-a-service-on-linux -->

Perché si avvii insieme al computer e riparta se si ferma, dagli un utente proprio e un'unità systemd, `/etc/systemd/system/wkbai-relay.service` (qui il programma e il suo `relay.json` sono in `/opt/wkbai-relay`):

```
[Unit]
Description=wkbai spectator relay
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/opt/wkbai-relay/wkbai-relay
User=wkbai-relay
Restart=on-failure

[Install]
WantedBy=multi-user.target
```

```
sudo useradd --system --no-create-home wkbai-relay
sudo chown wkbai-relay /opt/wkbai-relay/relay.json
sudo chmod 600 /opt/wkbai-relay/relay.json
sudo systemctl enable --now wkbai-relay
journalctl -u wkbai-relay -f
```

Trova `relay.json` accanto a sé. `systemctl stop` avverte gli spettatori che il server si sta spegnendo e lo ferma entro pochi secondi; `journalctl -u wkbai-relay -f` segue ciò che scrive. Con un utente proprio non può aprire una porta sotto la 1024; se te ne serve una, aggiungi `AmbientCapabilities=CAP_NET_BIND_SERVICE` sotto `[Service]`.

Il server chiede buffer di 4 MB per i socket, perché i picchi di dati verso molti spettatori non vadano persi; Linux concede al massimo `net.core.rmem_max` e `net.core.wmem_max` (spesso 208 kB), e il server lo segnala all'avvio. Per consentirlo, metti `net.core.rmem_max = 4194304` e `net.core.wmem_max = 4194304` in `/etc/sysctl.d/90-wkbai-relay.conf` ed esegui `sudo sysctl --system`.

> wkbai: il server di ritrasmissione per spettatori è un'aggiunta di wkbai.
