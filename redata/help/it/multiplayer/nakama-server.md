---
title: Ospitare un server Nakama
order: 61
parent: options
translation-of: f07ced25494c
---

# Ospitare un server Nakama <!-- #hosting-a-nakama-server -->

Questa guida ti mostra passo per passo come far funzionare un tuo server con l'elenco delle partite per il gioco online di wkbai. Ti serve solo se vuoi che i giocatori fuori dalla tua rete locale trovino le partite gli uni degli altri in [Cerca partite](../ui/frontend/multiplayer/index.md#find-games). Le partite nella tua rete locale si trovano senza alcun server.

wkbai non ha un server ufficiale incorporato. Chiunque può gestirne uno, per sé, per i suoi amici o per un'intera comunità. Ogni giocatore ne inserisce poi l'indirizzo nella pagina [Online](../options/online.md) delle opzioni.

## Che cosa fa il server <!-- #what-the-server-does -->

wkbai usa Nakama, un server di gioco di Heroic Labs. Nakama è software libero con licenza Apache-2.0. Non è fornito con wkbai: lo scarichi da Heroic Labs seguendo questa guida.

Il server svolge tre compiti:

- **Accesso:** ogni wkbai accede con un ID casuale che crea la prima volta (conservato in `matchmaking.json` nella tua cartella utente, `%APPDATA%\wkbai`). Nakama gli crea un account. Non ci sono né registrazione né password.
- **L'elenco delle partite:** chi ospita una partita ne scrive l'annuncio sul server (nome, mappa, giocatori, lucchetto, mod, versione e indirizzi di rete) e lo riscrive ogni 20 secondi. Cerca partite tralascia un annuncio che non viene riscritto da 60 secondi, perché il suo ospitante non c'è più.
- **Incontro e ritrasmissione:** quando ti unisci, i due computer si scambiano prima gli indirizzi attraverso il server e provano a collegarsi direttamente. Se non ci riescono entro circa 9 secondi, i dati della partita passano invece dal server (la ritrasmissione).

wkbai non richiede niente di speciale sul server: nessun modulo, nessuno script, nessuna classifica, solo Nakama con qualche impostazione. Il codice sorgente di wkbai contiene una configurazione già pronta, la cartella `server`. Questa guida usa quella cartella. Il file `SOURCE.txt` accanto a `wkbai.exe` dice dove trovare il codice sorgente di wkbai.

## Scegli dove farlo funzionare <!-- #choose-where-it-runs -->

| | Un server a noleggio (VPS) | Il tuo PC |
|---|---|---|
| Adatto a | un server usato da molte persone, sempre acceso | fare una prova, qualche amico, un LAN party via internet |
| Costo | un piccolo canone mensile (bastano e avanzano 1 CPU e da 1 a 2 GB di memoria) | niente, ma il tuo PC deve essere acceso |
| Indirizzo | un nome di dominio, con HTTPS | il tuo indirizzo internet e una porta, senza HTTPS |
| Serve | un server Linux e un nome di dominio | Docker Desktop e una porta aperta nel tuo router |

Se vuoi solo vedere come funziona, comincia con [il tuo PC](#way-b-on-your-own-windows-pc). Per un server su cui contano altre persone, usa [un server a noleggio](#way-a-on-a-rented-server).

## Metodo A: su un server a noleggio <!-- #way-a-on-a-rented-server -->

In questo modo installi Nakama, il suo database (PostgreSQL), Caddy (un server web che ottiene da Let's Encrypt un certificato HTTPS gratuito) e, se vuoi, un server STUN. Tutti funzionano in Docker.

### 1. Noleggia un server e un nome <!-- #1-rent-a-server-and-a-name -->

1. Noleggia un piccolo server Linux da una qualsiasi società di hosting. Questi passi presuppongono Ubuntu 24.04 LTS (64 bit). Annota il suo indirizzo IP pubblico.
2. Procurati un nome di dominio, o un sottodominio di uno che hai già, per esempio `games.example.org`.
3. Nelle impostazioni DNS del tuo dominio aggiungi per quel nome un **record A** che punta all'indirizzo IP del server (e un record AAAA se il server ha un indirizzo IPv6). Può volerci un po' prima che il nome funzioni ovunque.

### 2. Installa Docker <!-- #2-install-docker -->

Accedi al server con SSH ed esegui lo script d'installazione di Docker, come mostra la documentazione di Docker:

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

Controlla che funzioni:

```sh
sudo docker run hello-world
```

Stampa un breve saluto di Docker. Lo script installa anche Docker Compose (`docker compose`). Nei passi che seguono metti `sudo` davanti a `docker`, a meno che tu non abbia aggiunto il tuo utente al gruppo `docker`.

### 3. Apri il firewall <!-- #3-open-the-firewall -->

Il server ha bisogno di queste porte aperte verso internet:

| Porta | A che cosa serve |
|---|---|
| TCP 22 | SSH, perché tu possa ancora accedere |
| TCP 80 | Caddy, per ottenere e rinnovare il certificato |
| TCP 443 | HTTPS: l'accesso di wkbai, l'elenco delle partite e la connessione in tempo reale |
| UDP 3478 | il server STUN, se lo usi (passo 6) |

Con il firewall di Ubuntu:

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

Molte società di hosting hanno anche un firewall nel loro pannello di controllo web. Apri lì le stesse porte.

Su questo server non aprire mai 7350, 7351 o 5432: le porte di Nakama e il database restano interni, e solo Caddy comunica con internet. Vedi [Le porte](#the-ports).

### 4. Procurati la cartella server <!-- #4-get-the-server-folder -->

Copia sul server la cartella `server` del codice sorgente di wkbai, per esempio con `git`:

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

Oppure copia la cartella con un qualsiasi programma per trasferire file (SFTP, `scp`) ed entraci con `cd`. Contiene:

- `docker-compose.yml`: i quattro programmi e come si avviano;
- `nakama.yml`: le impostazioni di Nakama per wkbai;
- `Caddyfile`: l'HTTPS per il tuo dominio;
- `make_env.py`: scrive le tue chiavi;
- `README.md`: la stessa configurazione, in breve.

### 5. Crea le tue chiavi <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

Usa il tuo nome di dominio. Il comando scrive lì accanto un file `.env` con il tuo dominio e nuove chiavi casuali per tutto ciò che in Nakama ha un valore predefinito (vedi [Le chiavi](#the-keys)). Stampa ciò che i giocatori devono inserire:

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

Custodisci bene `.env` e fanne una copia altrove. Se lo perdi e crei chiavi nuove, ogni giocatore deve inserire la nuova chiave del server. `make_env.py` non sovrascrive mai un file `.env` già esistente.

### 6. Avvialo <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

La prima riga avvia Nakama, PostgreSQL e Caddy. La seconda avvia anche il server STUN (coturn, solo STUN). È facoltativo ma consigliato: dice ai giocatori qual è il loro indirizzo pubblico, che serve alla maggior parte delle connessioni dirette tra reti domestiche. Se non ne hai uno tuo, i giocatori ne usano uno pubblico.

Segui l'avvio di Nakama:

```sh
docker compose logs -f nakama
```

È pronto quando il log dice `Startup done`. Premi Ctrl+C per smettere di seguirlo; il server continua a funzionare. I container ripartono da soli dopo un riavvio del server.

### 7. Controllalo dall'esterno <!-- #7-check-it-from-outside -->

Da un computer qualsiasi:

```sh
curl https://games.example.org/healthcheck
```

La risposta è `{}`. Puoi anche aprire quell'indirizzo in un browser. Se non funziona, vedi [Problemi](#problems).

### 8. Informa i giocatori <!-- #8-tell-the-players -->

Dai ai tuoi giocatori le due righe stampate da `make_env.py` e l'indirizzo STUN, se lo hai avviato (`games.example.org:3478`). La chiave del server è nelle impostazioni di ogni giocatore, quindi non è un segreto: puoi pubblicarla insieme all'indirizzo. Poi [configura wkbai](#set-up-wkbai).

## Metodo B: sul tuo PC Windows <!-- #way-b-on-your-own-windows-pc -->

In questo modo Nakama e il suo database funzionano in Docker Desktop sul tuo PC. Giochi come al solito sullo stesso PC.

### 1. Installa Docker Desktop <!-- #1-install-docker-desktop -->

1. Scarica Docker Desktop per Windows da docker.com e installalo. Usa WSL 2; se il programma d'installazione chiede di attivarlo, acconsenti, e riavvia quando te lo chiede.
2. Avvia Docker Desktop e aspetta che dica che il motore è in funzione.
3. Apri PowerShell e controlla:

   ```
   docker run hello-world
   ```

### 2. Crea una cartella con i file <!-- #2-make-a-folder-with-the-files -->

1. Copia la cartella `server` del codice sorgente di wkbai in una cartella tua, per esempio `C:\nakama`. Ti servono `nakama.yml` e `make_env.py`.
2. Crea le chiavi. Qui va bene un nome qualsiasi con un punto; la configurazione domestica non lo usa, e puoi ignorare la riga `https://` che viene stampata:

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   Serve Python (da python.org o dal Microsoft Store). Senza Python, scrivi tu il file `.env` nel Blocco note, con gli stessi nomi elencati in [Le chiavi](#the-keys) e per ognuno un valore casuale lungo, fatto solo di lettere, cifre, `-` e `_`:

   ```
   POSTGRES_PASSWORD=...
   SERVER_KEY=...
   SESSION_KEY=...
   REFRESH_KEY=...
   CONSOLE_USER=admin
   CONSOLE_PASSWORD=...
   CONSOLE_SIGNING_KEY=...
   HTTP_KEY=...
   ```

3. Nella stessa cartella crea un file `docker-compose.home.yml` con questo testo. È la configurazione della cartella `server` senza Caddy e STUN, con la porta di Nakama aperta sul tuo PC:

   ```yaml
   # Nakama for wkbai on a home PC (no HTTPS): docker compose -f docker-compose.home.yml up -d
   services:
     postgres:
       image: postgres:16-alpine
       restart: unless-stopped
       environment:
         POSTGRES_DB: nakama
         POSTGRES_PASSWORD: ${POSTGRES_PASSWORD:?run make_env.py first}
       volumes:
         - postgres:/var/lib/postgresql/data
       healthcheck:
         test: ["CMD", "pg_isready", "-U", "postgres", "-d", "nakama"]
         interval: 5s
         timeout: 5s
         retries: 10

     nakama:
       image: heroiclabs/nakama:3.41.0
       restart: unless-stopped
       depends_on:
         postgres:
           condition: service_healthy
       entrypoint:
         - /bin/sh
         - -ec
         - >
           /nakama/nakama migrate up --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama" &&
           exec /nakama/nakama --config /nakama/data/wkbai.yml
           --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama"
           --socket.server_key "${SERVER_KEY:?}"
           --session.encryption_key "${SESSION_KEY:?}"
           --session.refresh_encryption_key "${REFRESH_KEY:?}"
           --console.username "${CONSOLE_USER:?}"
           --console.password "${CONSOLE_PASSWORD:?}"
           --console.signing_key "${CONSOLE_SIGNING_KEY:?}"
           --runtime.http_key "${HTTP_KEY:?}"
       volumes:
         - ./nakama.yml:/nakama/data/wkbai.yml:ro
       ports:
         - "7350:7350"            # wkbai's port
         - "127.0.0.1:7351:7351"  # the console, this PC only
       healthcheck:
         test: ["CMD", "/nakama/nakama", "healthcheck"]
         interval: 10s
         timeout: 5s
         retries: 5

   volumes:
     postgres:
   ```

   Il file d'esempio di Heroic Labs apre la porta del database e la console a tutta la tua rete; questo no.

### 3. Avvialo <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

Aspetta `Startup done`, poi premi Ctrl+C. Apri `http://127.0.0.1:7350/healthcheck` nel browser: mostra `{}`.

Se il log dice che Nakama non riesce a leggere il suo file di configurazione, scrivi nella riga `volumes` il percorso completo del file come mostra per Windows la guida Docker di Heroic Labs, per esempio `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`.

### 4. Fai entrare i tuoi amici <!-- #4-let-your-friends-in -->

Sul tuo PC wkbai raggiunge il server all'indirizzo `http://127.0.0.1:7350`. I giocatori che si trovano altrove hanno bisogno di un passaggio attraverso il tuo router:

1. Nelle impostazioni del router inoltra la **porta TCP 7350** all'indirizzo locale del tuo PC (per esempio `192.168.1.20`). Cerca «port forwarding» o «inoltro delle porte» nel manuale del router.
2. Se Windows Defender Firewall lo chiede, consenti le connessioni TCP in entrata sulla porta 7350, oppure aggiungi una regola in entrata.
3. Trova il tuo indirizzo internet pubblico (lo mostra qualsiasi sito del tipo «qual è il mio IP»). I tuoi amici inseriscono `http://<that address>:7350`, con quell'indirizzo, come **Server Nakama**.
4. La maggior parte delle connessioni domestiche riceve ogni tanto un nuovo indirizzo pubblico. Con un nome DNS dinamico gratuito, lo stesso nome continua a puntare a quello giusto.

Inoltra solo la 7350. Non inoltrare mai la 7351 (la console).

Questo metodo non ha HTTPS: il token d'accesso viaggia su internet senza cifratura. Tra amici va bene; per un server pubblico usa [un server a noleggio](#way-a-on-a-rented-server).

Alcuni provider internet fanno condividere un solo indirizzo pubblico a molti clienti (carrier-grade NAT). In quel caso l'inoltro delle porte non può funzionare: se l'indirizzo che il router indica come proprio è diverso da quello mostrato dai siti web, sei in questa situazione. Usa allora un server a noleggio.

## Configura wkbai <!-- #set-up-wkbai -->

Ogni giocatore, compreso il proprietario del server, lo fa una volta sola:

1. Apri **Opzioni** e vai alla pagina **Online**.
2. **Server Nakama:** l'indirizzo, per esempio `https://games.example.org` (server a noleggio), `http://203.0.113.5:7350` (il PC di casa di qualcuno) o `http://127.0.0.1:7350` (il server è su questo PC). Sempre con `https://` o `http://`; con la porta, quando non è quella solita.
3. **Chiave del server Nakama:** la `SERVER_KEY` del file `.env` del server.
4. **Il suo nome nell'elenco delle partite:** un nome qualsiasi, fino a 40 caratteri, che fa da intestazione alle partite di questo server in Cerca partite, per esempio il nome della tua comunità. Vuoto: «Nakama».
5. **Partite attraverso il server Nakama:** lascia **Se quella diretta fallisce**.
6. **Server STUN (indirizzo pubblico):** `games.example.org:3478` se sul server funziona il server STUN; altrimenti lascialo vuoto.
7. Premi **OK**. wkbai accede subito.

La pagina [Online](../options/online.md) spiega ognuna di queste impostazioni. Sono conservate in `wkconfig.json`, dove hanno questo aspetto:

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## Controlla che funzioni <!-- #check-that-it-works -->

1. Apri **Multigiocatore** e la scheda **Cerca partite**. Sotto le partite della rete locale c'è un'intestazione con il nome del tuo server. Mentre wkbai accede, dice «(accesso in corso)». Quando è pronto e nessuno ospita, dice «(nessuna partita trovata)». Se dice «(fallito: ...)», vedi [Problemi](#problems).
2. Ospita una partita: scegli una mappa nella scheda **Nuova partita** e premi **Crea**. Nella sala dell'ospitante spunta il tuo server nella riga [Offri su](../ui/frontend/multiplayer/host.md#offer-on). Un server che non è pronto lì è grigio e mostra il suo stato; tienici sopra il mouse per leggerne il motivo.
3. Su un altro computer (con le stesse impostazioni) la partita compare entro pochi secondi sotto l'intestazione del tuo server. La tua partita non compare mai nel tuo elenco.
4. Unisciti. Il primo tentativo è una connessione diretta; se non riesce entro circa 9 secondi, wkbai passa da solo alla ritrasmissione.

wkbai accede all'avvio e ogni volta che cambi un'impostazione nella pagina Online e premi OK. Dopo un accesso fallito, per esempio perché il server non era ancora in funzione, riprova circa ogni 15 secondi finché Cerca partite è aperta o finché offri una partita su quel server. Se la connessione cade riprova da solo, dovunque ti trovi in wkbai, finché il server non risponde.

wkbai scrive ciò che succede anche nella console, in righe che cominciano con `Matchmaking: Nakama` (per esempio `signed in at ...` o `sign-in failed: ...`).

## Problemi <!-- #problems -->

| Che cosa mostra Cerca partite | Che cosa significa | Che cosa fare |
|---|---|---|
| (disattivato: nessun server impostato ...) | Il campo **Server Nakama** è vuoto. | Inserisci l'indirizzo e premi OK. |
| (fallito: nessuna risposta da ...) | wkbai non riesce affatto a raggiungere l'indirizzo. | Controlla l'indirizzo, `http` o `https`, e la porta. Il server è in funzione (`docker compose ps`)? La porta è aperta nel firewall, nel pannello dell'hosting o nel router? `/healthcheck` risponde in un browser? |
| (fallito: il server ha rifiutato l'accesso (...)) | Il server ha risposto, ma non ha accettato la chiave. | Inserisci esattamente la `SERVER_KEY` del server, senza spazi. Un campo vuoto significa `defaultkey`, che un server configurato in questo modo non accetta. |
| (fallito: la risposta del server all'accesso non è comprensibile) | A quell'indirizzo ha risposto qualcosa di diverso da Nakama, per esempio una pagina web. | Controlla l'indirizzo; se usi un tuo reverse proxy, controlla che passi tutto alla porta 7350 di Nakama. |
| (fallito: la connessione in tempo reale: ...) | L'accesso è riuscito, ma la connessione in tempo reale (un WebSocket su `/ws`) no. | Un reverse proxy o un firewall blocca i WebSocket. Il Caddy della cartella `server` li lascia passare. |
| (fallito: la connessione al server si è interrotta) | Il server si è fermato o la rete è caduta. | Aspetta: wkbai accede di nuovo da solo, riprovando ogni 15 secondi, e rimette nell'elenco una partita che ospiti lì. Se continua, controlla il server. |
| Le partite compaiono e poi spariscono | L'ospitante ha smesso, o ha perso la connessione al server: gli annunci non riscritti da 60 secondi vengono tralasciati. Conta l'orologio del server, quindi un orologio sbagliato sul PC di un giocatore non ha importanza. | Chiedi all'ospitante. Se offre ancora la partita, questa ricompare appena il suo wkbai ha effettuato di nuovo l'accesso. |
| Il tentativo di unirsi finisce sempre dopo un po' | Non c'è una connessione diretta, e la ritrasmissione è disattivata o non risponde. | Sul PC di chi si unisce, imposta **Partite attraverso il server Nakama** su **Se quella diretta fallisce** o **Sempre**. |
| Una partita è grigia, «altra versione» | L'ospitante usa un'altra versione di wkbai. | Entrambi i giocatori devono avere la stessa versione. |

Quando la connessione diretta funziona, unirsi è più rapido e il server ha meno lavoro. Aiutano:

- un server STUN (il tuo o quello pubblico predefinito), perché ciascuna parte conosca il proprio indirizzo pubblico;
- nel router dell'ospitante, l'inoltro della porta UDP 1234, quella del gioco ([hostPort](../options/config-file.md#hostport)), al PC dell'ospitante. Non è obbligatorio: nella maggior parte dei router wkbai apre il passaggio da solo.

## Le porte <!-- #the-ports -->

| Porta | Programma | Aperta verso internet? |
|---|---|---|
| TCP 7350 | Nakama: accesso, elenco delle partite e connessione in tempo reale (HTTP e WebSocket). L'unica porta di Nakama che wkbai usa. | PC di casa: sì, inoltrala. Server a noleggio: no, le passa tutto Caddy. |
| TCP 443, TCP 80 | Caddy: l'HTTPS davanti alla 7350 e il certificato | Server a noleggio: sì |
| UDP 3478 | il server STUN (coturn) | sì, se lo usi |
| TCP 7351 | la console di Nakama | mai |
| TCP 7349 | l'API gRPC di Nakama (wkbai non la usa) | no; la cartella `server` non la pubblica |
| TCP 5432 | il database | mai |

## Le chiavi <!-- #the-keys -->

Un nuovo server Nakama parte con chiavi predefinite che tutti conoscono. La guida alla configurazione di Heroic Labs dice di cambiarle prima di andare online. `make_env.py` scrive in `.env` un nuovo valore casuale per ognuna, e `docker-compose.yml` le passa a Nakama:

| In `.env` | Impostazione di Nakama | Predefinito | Che cos'è |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | La chiave che ogni client invia per accedere. I giocatori la inseriscono come **Chiave del server Nakama**. Non è segreta. |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | Firma i token di sessione dei giocatori. Segreta. |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | Firma i token di rinnovo. Segreta. |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | Le tue credenziali per la console. Segrete. |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | Firma gli accessi alla console. Segreta. |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | Per le chiamate da server a server; wkbai non la usa, ma non deve restare al valore predefinito. Segreta. |
| `POSTGRES_PASSWORD` | la password del database | | La usa solo Nakama. Segreta. |

Cambiare più tardi una chiave segreta non fa danni: i giocatori accedono semplicemente di nuovo. Se cambi `SERVER_KEY`, invece, ogni giocatore deve inserire quella nuova.

## Le impostazioni in nakama.yml <!-- #the-settings-in-nakamayml -->

Il file `nakama.yml` della cartella `server` cambia per wkbai alcuni valori predefiniti di Nakama. Lasciali così:

- **`session.token_expiry_sec: 3600`:** una sessione dura un'ora; wkbai accede di nuovo prima che scada.
- **`socket.max_message_size_bytes: 8192`:** una partita ritrasmessa invia messaggi di circa 3,3 KB. Il limite predefinito di Nakama è di 4096 byte.
- **`socket.outgoing_queue_size: 256`:** quanti messaggi possono restare in attesa di un giocatore lento prima che Nakama lo scolleghi. All'inizio una partita ritrasmessa invia molti dati. wkbai stesso tiene in viaggio verso un giocatore al massimo 32 dei suoi messaggi di gioco alla volta e aspetta che siano arrivati, quindi un invitato con una linea lenta non viene scollegato: ci mette solo di più a unirsi.

## HTTPS <!-- #https -->

wkbai supporta gli indirizzi `https://`. In quel caso usa da solo un WebSocket cifrato (`wss://`) anche per la connessione in tempo reale; non c'è altro da impostare. Usa l'HTTPS di Windows, quindi il certificato deve essere uno di cui Windows si fida, come quelli di Let's Encrypt. Un certificato autofirmato viene rifiutato.

- Il Caddy della cartella `server` fa tutto questo.
- Con un tuo reverse proxy (nginx, Apache, Traefik), inoltra tutto alla porta 7350 di Nakama, compresi i passaggi a WebSocket su `/ws`.
- Nakama può anche servire HTTPS da sé (`socket.ssl_certificate` e `socket.ssl_private_key`), ma la guida alla configurazione di Heroic Labs lo sconsiglia per un server in produzione.

## La console <!-- #the-console -->

Nakama ha una console web, in cui vedi gli account e gli annunci memorizzati e puoi bloccare un account. È raggiungibile solo dal server stesso (porta 7351).

- **Sul tuo PC:** apri `http://127.0.0.1:7351`.
- **Su un server a noleggio:** apri un tunnel SSH dal tuo PC, poi apri `http://127.0.0.1:7351` sul tuo PC:

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

Accedi con `CONSOLE_USER` e `CONSOLE_PASSWORD` del file `.env`. Mentre qualcuno ospita una partita, il suo annuncio è un oggetto memorizzato nella raccolta `wkbai_games`.

## Aggiornare <!-- #updating -->

1. Leggi le note di rilascio della nuova versione nella pagina GitHub di Nakama (github.com/heroiclabs/nakama/releases).
2. Fai un [backup](#backups).
3. In `docker-compose.yml` (o `docker-compose.home.yml`) cambia la versione in `image: heroiclabs/nakama:3.41.0` con quella nuova.
4. Riavvia con la nuova versione:

   ```sh
   docker compose pull
   docker compose up -d
   ```

   (con `-f docker-compose.home.yml` su un PC di casa.) Il database viene aggiornato a ogni avvio (`nakama migrate up`), prima che parta Nakama.

wkbai è stato provato con Nakama 3.41.0, la versione della cartella `server`. La guida Docker di Heroic Labs mostra la 3.37.0, e sono uscite versioni più recenti (la 3.42.0 al momento in cui scriviamo). wkbai usa solo le funzioni di base di Nakama (accesso del dispositivo, memorizzazione, partite ritrasmesse), che una versione 3.x più recente dovrebbe conservare, ma fai una prova prima di aggiornare un server usato da altri.

Gli altri programmi si aggiornano allo stesso modo: `postgres:16-alpine` e `caddy:2` ricevono le correzioni con `docker compose pull`. Non cambiare la versione principale di PostgreSQL (16) con un database già pieno, se non trasferisci tu i dati.

## Backup <!-- #backups -->

Tutto è nel database: gli account e gli annunci attuali. Niente di tutto ciò è prezioso, perché i giocatori ottengono un nuovo account semplicemente accedendo di nuovo. Quello che conta è `.env`, quindi tienine una copia.

Per salvare comunque il database:

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` ferma tutto e conserva i dati.
- `docker compose down -v` elimina anche il database. Usalo solo per ricominciare da zero.

## A proposito del database <!-- #about-the-database -->

Heroic Labs supporta ufficialmente CockroachDB, e Nakama funziona con qualsiasi database compatibile con PostgreSQL. La loro guida Docker usa PostgreSQL, e così fa la cartella `server` di wkbai (PostgreSQL 16). Per un server con l'elenco delle partite, PostgreSQL è tutto ciò che serve.

## Cose da sapere <!-- #things-to-know -->

- **Costi:** l'elenco delle partite in sé è minuscolo: una piccola scrittura ogni 20 secondi per ogni partita ospitata, e una richiesta dell'elenco ogni pochi secondi per ogni giocatore che guarda Cerca partite. Una partita ritrasmessa fa passare dal server tutti i suoi dati, circa 120 KB all'inizio e poi un flusso costante; il risparmio maggiore viene quindi da un server STUN, che permette alla maggior parte delle partite di collegarsi direttamente.
- **Gli indirizzi sono visibili:** un annuncio contiene l'indirizzo pubblico e gli indirizzi di rete locale dell'ospitante, come in ogni elenco di partite. Li vedono tutti quelli che usano il server.
- **Nessuna moderazione:** chiunque abbia la chiave del server può accedere e annunciare partite. Ogni account può scrivere solo il proprio annuncio, ma gli annunci spazzatura sono possibili. Puoi bloccare un account nella console.
- **Un server alla volta:** wkbai mostra le partite di un solo server Nakama. I giocatori che vogliono incontrarsi devono usare lo stesso server.

> wkbai: il gioco online dell'originale passava da GameSpy, che non esiste più. Questo server è il sostituto proprio di wkbai. wkbai non è affiliato a Heroic Labs.
