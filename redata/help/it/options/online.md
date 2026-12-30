---
title: Online
order: 60
translation-of: f817e56c6665
---

# Online <!-- #online -->

La ricerca di partite online: un server in cui le partite ospitate sono elencate per tutti, così i giocatori fuori dalla tua rete locale possono trovarle e unirsi in [Multigiocatore > Cerca partite](../ui/frontend/multiplayer/index.md#find-games). wkbai usa un server Nakama (software libero di Heroic Labs), che chiunque può gestire; non ce n'è uno ufficiale già incluso. Le partite nella tua rete locale si trovano anche senza tutto questo.

Per gestire un server tuo, segui [Ospitare un server Nakama](../multiplayer/nakama-server.md). Per usare quello di qualcun altro, chiedi al proprietario l'indirizzo e la chiave e inseriscili qui.

Le modifiche hanno effetto quando premi OK: wkbai accede di nuovo con le nuove impostazioni. Mentre ospiti una partita o vi partecipi tramite il server, hanno effetto quando quella partita è finita.

![La pagina Online](shot:options-online)

## Server Nakama <!-- #nakama-server -->

L'indirizzo del server, con `https://` o `http://` e con la porta, se non è quella consueta. Per esempio:

- `https://games.example.org`: un server con HTTPS sulla porta consueta;
- `http://203.0.113.5:7350`: un server sul PC di casa di qualcuno (7350 è la porta propria di Nakama);
- `http://127.0.0.1:7350`: un server su questo PC.

Vuoto (predefinito): la ricerca di partite online è disattivata, e Cerca partite lo segnala. **Chiave del server Nakama**, **Il suo nome nell'elenco delle partite** e **Partite attraverso il server Nakama** restano in grigio finché non c'è un server.

wkbai accede all'avvio e quando cambi queste impostazioni. Se la connessione al server cade, accede di nuovo da solo (riprova ogni 15 secondi) e rimette nell'elenco la partita che ospiti. I giocatori collegati tramite il server devono unirsi di nuovo; quelli collegati direttamente continuano a giocare. Se l'accesso non riesce, Cerca partite ne mostra il motivo sotto il titolo del server; [Problemi](../multiplayer/nakama-server.md#problems) spiega i messaggi.

## Chiave del server Nakama <!-- #nakama-server-key -->

La chiave del server (`socket.server_key` di Nakama), che ti dà il suo proprietario. Scrivila esattamente. Vuoto: `defaultkey`, la chiave iniziale di ogni nuovo server Nakama; un server configurato come mostra la [guida](../multiplayer/nakama-server.md#the-keys) ne ha una propria. La chiave dice solo di quale server si tratta; non è una password, e tutti i giocatori di quel server hanno la stessa.

## Il suo nome nell'elenco delle partite <!-- #its-name-in-the-game-list -->

Il titolo sotto cui compaiono le partite del server in Cerca partite, e il nome del server nella riga [Offri su](../ui/frontend/multiplayer/host.md#offer-on) di chi ospita, fino a 40 caratteri. Lo vedi solo tu, quindi scegli il nome che vuoi, per esempio quello della tua comunità. Vuoto: «Nakama».

## Partite attraverso il server Nakama <!-- #games-through-the-nakama-server -->

Come viaggia il traffico di rete di una partita dopo che l'hai trovata:

- **Se quella diretta fallisce** (predefinito): i computer si collegano direttamente; se non ci riescono entro circa nove secondi (alcuni router lo impediscono), il traffico della partita passa invece dal server Nakama.
- **Sempre:** sempre attraverso il server. È più lento, ma funziona dietro qualsiasi router.
- **Mai:** solo direttamente. Se non si stabilisce una connessione diretta, non puoi unirti.

Qui l'impostazione dell'ospitante non conta: decide quella di chi si unisce. Le partite che passano dal server vi scaricano tutto il loro traffico, quindi il proprietario potrebbe chiederti di lasciare **Se quella diretta fallisce**.

## Server STUN (indirizzo pubblico) <!-- #stun-server-public-address -->

Un server che dice al tuo computer qual è il suo indirizzo pubblico su Internet, così l'altro giocatore può raggiungerlo direttamente: `host:port`. Vuoto: `stun.l.google.com:19302`. Scrivi `none` per non usarne nessuno. Viene interrogato solo quando ospiti una partita o ti unisci a una partita tramite il server Nakama.

Un server configurato con la [guida](../multiplayer/nakama-server.md#6-start-it) può avere un proprio server STUN: in tal caso inserisci il suo nome con la porta 3478, per esempio `games.example.org:3478`. Senza un indirizzo pubblico le connessioni dirette tra due reti domestiche funzionano di rado, e la partita passa dal server Nakama.

## Ospita le partite in lockstep <!-- #host-games-in-lockstep -->

L'etichetta è «Ospita le partite in lockstep (ogni computer calcola la partita)». Attivato (predefinito): nelle partite che ospiti ogni computer calcola la partita in base agli ordini che tu trasmetti, e tu confronti via via le partite ([l'ospitante](../mechanics/multiplayer.md#the-host)). Richiede circa un settimo del traffico. Disattivato: la partita viene calcolata solo sul tuo computer e inviata agli invitati, come facevano le versioni precedenti di wkbai. Vale per le partite che ospiti; quando ti unisci a una partita decide l'impostazione dell'ospitante.

## Registra le partite multigiocatore a cui mi unisco (lockstep) <!-- #record-the-multiplayer-games-i-join-lockstep -->

Attivato: ogni partita in lockstep a cui ti unisci viene registrata sul tuo computer, in `saved\Recordings`, anche se l'ospitante non registra. Disattivato (predefinito): registri solo quando lo fa l'ospitante ([registrazioni](../mechanics/saves-and-replays.md#recordings)). Una partita a cui ti unisci in ritardo è registrata dal momento in cui sei entrato.

## Server di ritrasmissione per spettatori <!-- #spectator-relay -->

L'indirizzo del [server di ritrasmissione](../multiplayer/spectator-relay.md) a cui le partite che ospiti mandano i loro spettatori, quando nella sala è impostato **Spettatori: tramite il server di ritrasmissione**: `host` o `host:port` (la porta propria del server di ritrasmissione è 1235). Vuoto (predefinito): nessuno, e gli spettatori possono guardare solo come tuoi invitati.

## Chiave del server di ritrasmissione <!-- #spectator-relay-key -->

La chiave che ti dà il gestore del server di ritrasmissione, mostrata come asterischi. Vuoto: nessuna, per un server che accetta qualsiasi ospitante. Un server che ha una chiave rifiuta gli ospitanti con una chiave errata; in tal caso la sala lo segnala.

## Consigli <!-- #tips -->

- Le impostazioni sono salvate nel file delle impostazioni sotto `matchmaking` (quelle del server di ritrasmissione sotto `spectatorRelay` e `spectatorRelayKey`).
- Per gestire un server Nakama tuo: [Ospitare un server Nakama](../multiplayer/nakama-server.md), passo per passo.

> wkbai: il gioco online dell'originale passava da GameSpy, che non esiste più. Questo è proprio di wkbai.
