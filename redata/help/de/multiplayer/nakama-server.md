---
title: Einen Nakama-Server betreiben
order: 61
parent: options
translation-of: f07ced25494c
---

# Einen Nakama-Server betreiben <!-- #hosting-a-nakama-server -->

Diese Anleitung zeigt dir Schritt für Schritt, wie du einen eigenen Server mit einer Spieleliste für wkbais Onlinespiel betreibst. Du brauchst ihn nur, wenn Spieler außerhalb deines lokalen Netzwerks ihre Spiele unter [Spiele suchen](../ui/frontend/multiplayer/index.md#find-games) finden sollen. Spiele in deinem lokalen Netzwerk werden ganz ohne Server gefunden.

In wkbai ist kein offizieller Server eingebaut. Jeder kann einen betreiben, für sich, seine Freunde oder eine ganze Gemeinschaft. Jeder Spieler trägt dann dessen Adresse auf der Seite [Online](../options/online.md) in den Optionen ein.

## Was der Server tut <!-- #what-the-server-does -->

wkbai benutzt Nakama, einen Spieleserver von Heroic Labs. Nakama ist freie Software unter der Apache-2.0-Lizenz. wkbai liefert ihn nicht mit: Du lädst ihn von Heroic Labs herunter, wenn du dieser Anleitung folgst.

Der Server hat drei Aufgaben:

- **Anmeldung:** Jedes wkbai meldet sich mit einer zufälligen Kennung an, die es beim ersten Mal erzeugt (sie liegt in `matchmaking.json` in deinem Benutzerordner, `%APPDATA%\wkbai`). Nakama legt dafür ein Konto an. Es gibt keine Registrierung und kein Passwort.
- **Die Spieleliste:** Wer ein Spiel eröffnet, schreibt dessen Eintrag auf den Server (Name, Karte, Spieler, Schloss, Mods, Version und Netzwerkadressen) und erneuert ihn alle 20 Sekunden. „Spiele suchen“ lässt einen Eintrag weg, der seit 60 Sekunden nicht erneuert wurde, denn dann ist sein Host nicht mehr da.
- **Zusammenführen und Weiterleiten:** Wenn du beitrittst, tauschen die beiden Computer zuerst über den Server ihre Adressen aus und versuchen, sich direkt zu verbinden. Klappt das nicht innerhalb von etwa 9 Sekunden, laufen die Daten des Spiels stattdessen über den Server (das Relay).

Besonderes braucht wkbai auf dem Server nicht: kein Servermodul, keine Skripte, keine Ranglisten, nur Nakama selbst mit ein paar Einstellungen. In wkbais Quellcode liegt dafür eine fertige Einrichtung, der Ordner `server`. Diese Anleitung benutzt ihn. Die Datei `SOURCE.txt` neben `wkbai.exe` sagt, wo du wkbais Quellcode bekommst.

## Wähle, wo er läuft <!-- #choose-where-it-runs -->

| | Ein gemieteter Server (VPS) | Dein eigener PC |
|---|---|---|
| Gut für | einen Server, den viele benutzen und der immer an ist | zum Ausprobieren, ein paar Freunde, eine LAN-Party über das Internet |
| Kosten | eine kleine monatliche Gebühr (1 CPU und 1 bis 2 GB Arbeitsspeicher reichen völlig) | keine, aber dein PC muss an sein |
| Adresse | ein Domainname, mit HTTPS | deine Internetadresse und ein Port, ohne HTTPS |
| Braucht | einen Linux-Server und einen Domainnamen | Docker Desktop und einen offenen Port in deinem Router |

Willst du nur sehen, wie es funktioniert, fang mit [deinem eigenen PC](#way-b-on-your-own-windows-pc) an. Für einen Server, auf den sich andere verlassen, nimm [einen gemieteten Server](#way-a-on-a-rented-server).

## Weg A: auf einem gemieteten Server <!-- #way-a-on-a-rented-server -->

Damit richtest du Nakama ein, seine Datenbank (PostgreSQL), Caddy (einen Webserver, der ein kostenloses HTTPS-Zertifikat von Let's Encrypt holt) und, wenn du willst, einen STUN-Server. Alle laufen in Docker.

### 1. Server und Namen mieten <!-- #1-rent-a-server-and-a-name -->

1. Miete einen kleinen Linux-Server bei einem beliebigen Anbieter. Diese Schritte gehen von Ubuntu 24.04 LTS (64-Bit) aus. Notiere dir seine öffentliche IP-Adresse.
2. Besorge dir einen Domainnamen oder eine Subdomain einer vorhandenen Domain, zum Beispiel `games.example.org`.
3. Füge in den DNS-Einstellungen deiner Domain für diesen Namen einen **A-Eintrag** hinzu, der auf die IP-Adresse des Servers zeigt (und einen AAAA-Eintrag, wenn der Server eine IPv6-Adresse hat). Es kann eine Weile dauern, bis der Name überall funktioniert.

### 2. Docker installieren <!-- #2-install-docker -->

Melde dich per SSH auf dem Server an und führe Dockers Installationsskript aus, wie es die Docker-Dokumentation zeigt:

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

Prüfe, ob es funktioniert:

```sh
sudo docker run hello-world
```

Docker gibt einen kurzen Gruß aus. Das Skript installiert auch Docker Compose (`docker compose`). Setze in den folgenden Schritten `sudo` vor `docker`, falls du deinen Benutzer nicht in die Gruppe `docker` aufgenommen hast.

### 3. Die Firewall öffnen <!-- #3-open-the-firewall -->

Diese Ports des Servers müssen zum Internet hin offen sein:

| Port | Wofür |
|---|---|
| TCP 22 | SSH, damit du dich weiterhin anmelden kannst |
| TCP 80 | Caddy, um das Zertifikat zu holen und zu erneuern |
| TCP 443 | HTTPS: wkbais Anmeldung, die Spieleliste und die Echtzeitverbindung |
| UDP 3478 | der STUN-Server, wenn du ihn betreibst (Schritt 6) |

Mit Ubuntus eigener Firewall:

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

Viele Anbieter haben außerdem eine Firewall in ihrer Verwaltungsoberfläche im Web. Öffne dort dieselben Ports.

Öffne auf diesem Server nie 7350, 7351 oder 5432: Nakamas eigene Ports und die Datenbank bleiben innen, und nur Caddy spricht mit dem Internet. Siehe [Die Ports](#the-ports).

### 4. Den Ordner „server“ holen <!-- #4-get-the-server-folder -->

Kopiere den Ordner `server` aus wkbais Quellcode auf den Server, zum Beispiel mit `git`:

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

Oder kopiere den Ordner mit einem beliebigen Übertragungsprogramm (SFTP, `scp`) und wechsle mit `cd` hinein. Er enthält:

- `docker-compose.yml`: die vier Programme und wie sie starten;
- `nakama.yml`: Nakamas Einstellungen für wkbai;
- `Caddyfile`: HTTPS für deine Domain;
- `make_env.py`: schreibt deine Schlüssel;
- `README.md`: dieselbe Einrichtung in Kurzform.

### 5. Deine Schlüssel erzeugen <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

Nimm deinen eigenen Domainnamen. Der Befehl schreibt daneben eine Datei `.env` mit deiner Domain und neuen zufälligen Schlüsseln für alles, was in Nakama einen Standardwert hat (siehe [Die Schlüssel](#the-keys)). Er gibt aus, was die Spieler eintragen:

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

Bewahre `.env` sicher auf und lege anderswo eine Kopie davon ab. Verlierst du sie und erzeugst neue Schlüssel, muss jeder Spieler den neuen Serverschlüssel eintragen. Eine vorhandene `.env` überschreibt `make_env.py` nie.

### 6. Starten <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

Die erste Zeile startet Nakama, PostgreSQL und Caddy. Die zweite startet zusätzlich den STUN-Server (coturn, nur STUN). Er ist nicht nötig, aber empfohlen: Er sagt den Spielern ihre öffentliche Adresse, die die meisten direkten Verbindungen zwischen Heimnetzen brauchen. Ohne eigenen Server benutzen die Spieler einen öffentlichen.

Sieh Nakama beim Starten zu:

```sh
docker compose logs -f nakama
```

Es ist bereit, wenn im Protokoll `Startup done` steht. Mit Strg+C hörst du auf zuzusehen; der Server läuft weiter. Nach einem Neustart des Servers starten die Container von selbst wieder.

### 7. Von außen prüfen <!-- #7-check-it-from-outside -->

Von einem beliebigen Computer aus:

```sh
curl https://games.example.org/healthcheck
```

Die Antwort ist `{}`. Du kannst diese Adresse auch in einem Browser öffnen. Klappt es nicht, siehe [Probleme](#problems).

### 8. Den Spielern Bescheid geben <!-- #8-tell-the-players -->

Gib deinen Spielern die beiden Zeilen, die `make_env.py` ausgegeben hat, und die STUN-Adresse, wenn du den STUN-Server gestartet hast (`games.example.org:3478`). Der Serverschlüssel steht in den Einstellungen jedes Spielers und ist deshalb kein Geheimnis: Du kannst ihn zusammen mit der Adresse veröffentlichen. Danach [richtest du wkbai ein](#set-up-wkbai).

## Weg B: auf deinem eigenen Windows-PC <!-- #way-b-on-your-own-windows-pc -->

Damit laufen Nakama und seine Datenbank in Docker Desktop auf deinem PC. Du spielst wie gewohnt auf demselben PC.

### 1. Docker Desktop installieren <!-- #1-install-docker-desktop -->

1. Lade Docker Desktop für Windows von docker.com herunter und installiere es. Es benutzt WSL 2; lass das Installationsprogramm es einschalten, falls es danach fragt, und starte neu, wenn es dich darum bittet.
2. Starte Docker Desktop und warte, bis es meldet, dass die Engine läuft.
3. Öffne PowerShell und prüfe:

   ```
   docker run hello-world
   ```

### 2. Einen Ordner mit den Dateien anlegen <!-- #2-make-a-folder-with-the-files -->

1. Kopiere den Ordner `server` aus wkbais Quellcode in einen eigenen Ordner, zum Beispiel `C:\nakama`. Du brauchst daraus `nakama.yml` und `make_env.py`.
2. Erzeuge die Schlüssel. Hier genügt irgendein Name mit einem Punkt; die Einrichtung für zu Hause benutzt ihn nicht, und die Zeile mit `https://`, die ausgegeben wird, kannst du ignorieren:

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   Dafür brauchst du Python (von python.org oder aus dem Microsoft Store). Ohne Python schreibst du die Datei `.env` selbst im Windows-Editor, mit denselben Namen wie unter [Die Schlüssel](#the-keys) und jeweils einem langen zufälligen Wert, der nur aus Buchstaben, Ziffern, `-` und `_` besteht:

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

3. Lege im selben Ordner eine Datei `docker-compose.home.yml` mit diesem Text an. Es ist die Einrichtung aus dem Ordner `server` ohne Caddy und STUN, dafür mit Nakamas Port offen auf deinem PC:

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

   Die Beispieldatei von Heroic Labs öffnet den Port der Datenbank und die Konsole für dein ganzes Netzwerk; diese hier nicht.

### 3. Starten <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

Warte auf `Startup done` und drücke dann Strg+C. Öffne `http://127.0.0.1:7350/healthcheck` in deinem Browser: Dort steht `{}`.

Meldet das Protokoll, dass Nakama seine Konfigurationsdatei nicht lesen kann, schreibe in der Zeile unter `volumes` den vollständigen Pfad der Datei so, wie es die Docker-Anleitung von Heroic Labs für Windows zeigt, zum Beispiel `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`.

### 4. Deine Freunde hereinlassen <!-- #4-let-your-friends-in -->

Auf deinem eigenen PC erreicht wkbai den Server unter `http://127.0.0.1:7350`. Spieler anderswo brauchen einen Weg durch deinen Router:

1. Leite in den Einstellungen deines Routers den **TCP-Port 7350** an die lokale Adresse deines PCs weiter (zum Beispiel `192.168.1.20`). Schlage im Handbuch deines Routers unter „Portweiterleitung“ nach.
2. Erlaube eingehendes TCP 7350 in der Windows Defender Firewall, falls sie fragt, oder füge dafür eine eingehende Regel hinzu.
3. Finde deine öffentliche Internetadresse heraus (jede Webseite zu „Wie ist meine IP“ zeigt sie). Deine Freunde tragen `http://<that address>:7350` als **Nakama-Server** ein, mit deiner Adresse an der Stelle in spitzen Klammern.
4. Die meisten Heimanschlüsse bekommen hin und wieder eine neue öffentliche Adresse. Mit einem kostenlosen dynamischen DNS-Namen zeigt immer derselbe Name darauf.

Leite nur 7350 weiter. Leite nie 7351 (die Konsole) weiter.

Dieser Weg hat kein HTTPS: Das Anmeldetoken geht unverschlüsselt über das Internet. Unter Freunden ist das in Ordnung; für einen öffentlichen Server nimm [einen gemieteten Server](#way-a-on-a-rented-server).

Manche Internetanbieter teilen eine öffentliche Adresse unter vielen Kunden auf (Carrier-Grade NAT). Dann kann die Portweiterleitung nicht funktionieren. Du erkennst es daran, dass dein Router eine andere eigene Adresse anzeigt als die Webseiten. Nimm in diesem Fall einen gemieteten Server.

## wkbai einrichten <!-- #set-up-wkbai -->

Das macht jeder Spieler einmal, auch der Besitzer des Servers:

1. Öffne **Optionen** und gehe zur Seite **Online**.
2. **Nakama-Server:** die Adresse, zum Beispiel `https://games.example.org` (gemieteter Server), `http://203.0.113.5:7350` (der PC von jemandem zu Hause) oder `http://127.0.0.1:7350` (der Server läuft auf diesem PC). Immer mit `https://` oder `http://`; mit dem Port, wenn es nicht der übliche ist.
3. **Schlüssel des Nakama-Servers:** der `SERVER_KEY` aus der `.env` des Servers.
4. **Sein Name in der Spieleliste:** ein beliebiger Name mit bis zu 40 Zeichen als Überschrift für die Spiele dieses Servers unter „Spiele suchen“, zum Beispiel der Name deiner Gemeinschaft. Leer: „Nakama“.
5. **Spiele über den Nakama-Server:** Lass es bei **Wenn direkt nicht geht**.
6. **STUN-Server (öffentliche Adresse):** `games.example.org:3478`, wenn auf dem Server der STUN-Server läuft; sonst lass es leer.
7. Drücke **OK**. wkbai meldet sich sofort an.

[Online](../options/online.md) erklärt jede dieser Einstellungen. Sie stehen in `wkconfig.json` und sehen dort so aus:

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## Prüfen, ob es funktioniert <!-- #check-that-it-works -->

1. Öffne **Mehrspieler** und den Reiter **Spiele suchen**. Unter den Spielen des lokalen Netzwerks steht eine Überschrift mit dem Namen deines Servers. Während wkbai sich anmeldet, steht dort „(signing in)“, also „Anmeldung läuft“. Ist es bereit und niemand bietet ein Spiel an, steht dort „(keine Spiele gefunden)“. Steht dort „(failed: ...)“, also „fehlgeschlagen“, siehe [Probleme](#problems).
2. Eröffne ein Spiel: Wähle im Reiter **Neues Spiel** eine Karte und drücke **Erstellen**. Setze in der Lobby des Hosts in der Zeile [Anbieten über](../ui/frontend/multiplayer/host.md#offer-on) das Häkchen bei deinem Server. Ein Server, der nicht bereit ist, ist dort grau und zeigt seinen Zustand; halte die Maus darüber, um den Grund zu lesen.
3. Auf einem anderen Computer (mit denselben Einstellungen) erscheint das Spiel innerhalb weniger Sekunden unter der Überschrift deines Servers. Dein eigenes Spiel siehst du in deiner eigenen Liste nie.
4. Tritt ihm bei. Zuerst versucht wkbai eine direkte Verbindung; kommt sie nicht innerhalb von etwa 9 Sekunden zustande, wechselt es von selbst zum Relay.

wkbai meldet sich beim Start an und jedes Mal, wenn du auf der Seite „Online“ eine Einstellung änderst und OK drückst. Schlägt die Anmeldung fehl, etwa weil der Server noch nicht lief, versucht es wkbai etwa alle 15 Sekunden erneut, solange „Spiele suchen“ offen ist oder du auf diesem Server ein Spiel anbietest. Bricht die Verbindung ab, versucht es wkbai von selbst wieder, egal wo du in wkbai gerade bist, bis der Server antwortet.

wkbai schreibt auch in seine Konsolenausgabe, was passiert, in Zeilen, die mit `Matchmaking: Nakama` beginnen (zum Beispiel `signed in at ...` oder `sign-in failed: ...`).

## Probleme <!-- #problems -->

| Was „Spiele suchen“ zeigt | Was es bedeutet | Was du tun kannst |
|---|---|---|
| (aus: kein Server eingestellt ...) | Das Feld **Nakama-Server** ist leer. | Trage die Adresse ein und drücke OK. |
| (fehlgeschlagen: keine Antwort von ...) | wkbai erreicht die Adresse überhaupt nicht. | Prüfe die Adresse, `http` oder `https` und den Port. Läuft der Server (`docker compose ps`)? Ist der Port in der Firewall, beim Anbieter oder im Router offen? Antwortet `/healthcheck` in einem Browser? |
| (fehlgeschlagen: der Server hat die Anmeldung abgelehnt (...)) | Der Server hat geantwortet, aber den Schlüssel nicht angenommen. | Trage den `SERVER_KEY` des Servers genau ein, ohne Leerzeichen. Ein leeres Feld bedeutet `defaultkey`, und den nimmt ein so eingerichteter Server nicht an. |
| (fehlgeschlagen: die Antwort des Servers auf die Anmeldung war nicht verständlich) | Unter dieser Adresse hat etwas anderes als Nakama geantwortet, etwa eine Webseite. | Prüfe die Adresse; bei einem eigenen Reverse-Proxy prüfe, ob er alles an Nakamas Port 7350 weitergibt. |
| (fehlgeschlagen: die Echtzeitverbindung: ...) | Die Anmeldung hat geklappt, die Echtzeitverbindung (ein WebSocket unter `/ws`) aber nicht. | Ein Reverse-Proxy oder eine Firewall blockiert WebSockets. Der Caddy aus dem Ordner `server` lässt sie durch. |
| (fehlgeschlagen: die Verbindung zum Server ist abgebrochen) | Der Server wurde beendet, oder das Netzwerk ist ausgefallen. | Warte: wkbai meldet sich von selbst wieder an, versucht es alle 15 Sekunden und trägt ein Spiel, das du anbietest, dort wieder ein. Hält es an, sieh nach dem Server. |
| Spiele tauchen auf und verschwinden wieder | Der Host hat aufgehört oder die Verbindung zum Server verloren: Einträge, die 60 Sekunden lang nicht erneuert wurden, fallen weg. Dafür zählt die Uhr des Servers; eine falsch gehende Uhr auf dem PC eines Spielers macht also nichts. | Frag den Host. Bietet er das Spiel noch an, kommt es zurück, sobald sich sein wkbai wieder angemeldet hat. |
| Der Beitritt bricht nach einer Weile immer ab | Es gibt keine direkte Verbindung, und das Relay ist aus oder antwortet nicht. | Stelle auf dem beitretenden PC **Spiele über den Nakama-Server** auf **Wenn direkt nicht geht** oder **Immer**. |
| Ein Spiel ist grau, „andere Version“ | Der Host benutzt eine andere Version von wkbai. | Beide Spieler brauchen dieselbe Version. |

Klappt die direkte Verbindung, geht der Beitritt schneller, und der Server hat weniger zu tragen. Dabei hilft:

- ein STUN-Server (deiner oder der voreingestellte öffentliche), damit beide Seiten ihre öffentliche Adresse erfahren;
- im Router des Hosts den UDP-Port 1234, den Port des Spiels ([hostPort](../options/config-file.md#hostport)), an den PC des Hosts weiterzuleiten. Nötig ist es nicht: In den meisten Routern öffnet wkbai den Weg selbst.

## Die Ports <!-- #the-ports -->

| Port | Programm | Zum Internet hin offen? |
|---|---|---|
| TCP 7350 | Nakama: Anmeldung, Spieleliste und Echtzeitverbindung (HTTP und WebSocket). Der einzige Nakama-Port, den wkbai benutzt. | PC zu Hause: ja, leite ihn weiter. Gemieteter Server: nein, Caddy leitet dorthin weiter. |
| TCP 443, TCP 80 | Caddy: HTTPS vor 7350 und das Zertifikat | Gemieteter Server: ja |
| UDP 3478 | der STUN-Server (coturn) | ja, wenn du ihn betreibst |
| TCP 7351 | Nakamas Konsole | nie |
| TCP 7349 | Nakamas gRPC-API (wkbai benutzt sie nicht) | nein; der Ordner `server` gibt sie nicht frei |
| TCP 5432 | die Datenbank | nie |

## Die Schlüssel <!-- #the-keys -->

Ein neuer Nakama-Server startet mit allgemein bekannten Standardschlüsseln. Die Konfigurationsanleitung von Heroic Labs sagt, dass man sie ändern soll, bevor der Server in Betrieb geht. `make_env.py` schreibt für jeden einen neuen zufälligen Wert in `.env`, und `docker-compose.yml` gibt sie an Nakama weiter:

| In `.env` | Nakamas Einstellung | Standard | Was es ist |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | Der Schlüssel, den jeder Client zur Anmeldung schickt. Spieler tragen ihn unter **Schlüssel des Nakama-Servers** ein. Nicht geheim. |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | Signiert die Sitzungstoken der Spieler. Geheim. |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | Signiert die Token zum Erneuern der Sitzung. Geheim. |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | Deine Anmeldung an der Konsole. Geheim. |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | Signiert Anmeldungen an der Konsole. Geheim. |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | Für Aufrufe von Server zu Server; wkbai benutzt ihn nicht, aber er darf nicht auf dem Standardwert bleiben. Geheim. |
| `POSTGRES_PASSWORD` | das Passwort der Datenbank | | Nur Nakama benutzt es. Geheim. |

Einen geheimen Schlüssel später zu ändern ist harmlos: Die Spieler melden sich einfach neu an. Änderst du `SERVER_KEY`, muss jeder Spieler den neuen eintragen.

## Die Einstellungen in nakama.yml <!-- #the-settings-in-nakamayml -->

Die `nakama.yml` im Ordner `server` ändert für wkbai einige von Nakamas Standardwerten. Behalte sie bei:

- **`session.token_expiry_sec: 3600`:** Eine Sitzung dauert eine Stunde; wkbai meldet sich neu an, bevor sie endet.
- **`socket.max_message_size_bytes: 8192`:** Ein Spiel über das Relay schickt Nachrichten von etwa 3,3 KB. Nakamas Standardgrenze liegt bei 4096 Byte.
- **`socket.outgoing_queue_size: 256`:** wie viele Nachrichten auf einen langsamen Spieler warten dürfen, bevor Nakama ihn trennt. Beim Start schickt ein Spiel über das Relay sehr viel. wkbai selbst hat höchstens 32 seiner Spielnachrichten gleichzeitig zu einem Spieler unterwegs und wartet, bis sie angekommen sind. Ein Gast mit langsamer Leitung wird deshalb nicht getrennt; sein Beitritt dauert nur länger.

## HTTPS <!-- #https -->

wkbai unterstützt Adressen mit `https://`. Dann benutzt es von selbst auch für die Echtzeitverbindung einen verschlüsselten WebSocket (`wss://`); mehr musst du nicht einstellen. Es benutzt das HTTPS von Windows, das Zertifikat muss also eines sein, dem Windows vertraut, etwa das von Let's Encrypt. Ein selbst signiertes Zertifikat lehnt es ab.

- Der Caddy aus dem Ordner `server` erledigt das alles.
- Mit einem eigenen Reverse-Proxy (nginx, Apache, Traefik) leitest du alles an Nakamas Port 7350 weiter, auch die WebSocket-Upgrades unter `/ws`.
- Nakama kann HTTPS auch selbst anbieten (`socket.ssl_certificate` und `socket.ssl_private_key`), aber die Konfigurationsanleitung von Heroic Labs rät für den echten Betrieb davon ab.

## Die Konsole <!-- #the-console -->

Nakama hat eine Webkonsole, in der du die Konten und die gespeicherten Einträge siehst und ein Konto sperren kannst. Sie ist nur auf dem Server selbst erreichbar (Port 7351).

- **Auf deinem eigenen PC:** Öffne `http://127.0.0.1:7351`.
- **Auf einem gemieteten Server:** Öffne von deinem PC aus einen SSH-Tunnel und dann auf deinem PC `http://127.0.0.1:7351`:

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

Melde dich mit `CONSOLE_USER` und `CONSOLE_PASSWORD` aus `.env` an. Solange jemand ein Spiel anbietet, liegt dessen Eintrag als Speicherobjekt in der Sammlung `wkbai_games`.

## Aktualisieren <!-- #updating -->

1. Lies die Versionshinweise der neuen Version auf Nakamas GitHub-Seite (github.com/heroiclabs/nakama/releases).
2. Mach eine [Sicherung](#backups).
3. Ändere in `docker-compose.yml` (oder `docker-compose.home.yml`) die Version in `image: heroiclabs/nakama:3.41.0` auf die neue.
4. Starte mit der neuen Version neu:

   ```sh
   docker compose pull
   docker compose up -d
   ```

   (auf einem PC zu Hause mit `-f docker-compose.home.yml`.) Die Datenbank wird bei jedem Start auf den neuen Stand gebracht (`nakama migrate up`), bevor Nakama startet.

wkbai wurde mit Nakama 3.41.0 getestet, der Version im Ordner `server`. Die Docker-Anleitung von Heroic Labs zeigt 3.37.0, und es gibt neuere Versionen (3.42.0, als dies geschrieben wurde). wkbai benutzt nur Nakamas Grundfunktionen (Anmeldung per Gerätekennung, Speicher, Spiele über das Relay). Eine neuere Version 3.x sollte sie behalten, aber probiere sie aus, bevor du einen Server umstellst, den andere benutzen.

Die anderen Programme aktualisierst du genauso: `postgres:16-alpine` und `caddy:2` bekommen Korrekturen mit `docker compose pull`. Ändere bei einer gefüllten Datenbank nicht die Hauptversion von PostgreSQL (16), ohne die Daten selbst umzuziehen.

## Sicherungen <!-- #backups -->

Alles liegt in der Datenbank: die Konten und die aktuellen Einträge. Nichts davon ist kostbar, denn die Spieler bekommen einfach ein neues Konto, wenn sie sich wieder anmelden. Wichtig ist `.env`, also bewahre eine Kopie davon auf.

Wenn du die Datenbank trotzdem sichern willst:

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` beendet alles und behält die Daten.
- `docker compose down -v` löscht auch die Datenbank. Benutze es nur, um ganz von vorn anzufangen.

## Zur Datenbank <!-- #about-the-database -->

Offiziell unterstützt Heroic Labs CockroachDB, und Nakama funktioniert mit jeder Datenbank, die mit PostgreSQL kompatibel ist. Die Docker-Anleitung von Heroic Labs benutzt PostgreSQL, ebenso wkbais Ordner `server` (PostgreSQL 16). Für einen Server mit einer Spieleliste reicht PostgreSQL völlig aus.

## Gut zu wissen <!-- #things-to-know -->

- **Kosten:** Die Spieleliste selbst ist winzig: ein kleiner Schreibvorgang je angebotenem Spiel alle 20 Sekunden und alle paar Sekunden eine Abfrage der Liste je Spieler, der „Spiele suchen“ offen hat. Ein Spiel über das Relay schickt dagegen seinen ganzen Datenverkehr darüber, etwa 120 KB beim Start und danach einen stetigen Strom. Am meisten spart deshalb ein STUN-Server, mit dem sich die meisten Spiele direkt verbinden.
- **Adressen sind sichtbar:** Ein Eintrag enthält die öffentliche Adresse des Hosts und seine Adressen im lokalen Netzwerk, wie bei Spielelisten üblich. Jeder, der den Server benutzt, sieht sie.
- **Keine Moderation:** Jeder mit dem Serverschlüssel kann sich anmelden und Spiele eintragen. Jedes Konto kann nur seinen eigenen Eintrag schreiben, aber Spam-Einträge sind möglich. In der Konsole kannst du ein Konto sperren.
- **Immer nur ein Server:** wkbai zeigt die Spiele eines einzigen Nakama-Servers. Spieler, die sich treffen wollen, müssen denselben Server benutzen.

> wkbai: Das Onlinespiel des Originals lief über GameSpy, das es nicht mehr gibt. Dieser Server ist wkbais eigener Ersatz dafür. wkbai steht in keiner Verbindung zu Heroic Labs.
