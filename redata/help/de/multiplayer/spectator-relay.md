---
title: Das Zuschauer-Relay
order: 62
parent: options
translation-of: 19e05ce0d9c1
---

# Das Zuschauer-Relay <!-- #the-spectator-relay -->

Ein Zuschauer-Relay ist ein kleines Programm, `wkbai-relay`, das ein Spiel an seine Zuschauer weitergibt. Der Host schickt das Spiel einmal an das Relay; das Relay schickt es an jeden Zuschauer, bis zu 200. Verbindung und Computer des Hosts haben mit 200 Zuschauern nicht mehr zu tun als mit einem.

Das Relay zeigt das Spiel **verzögert**: zu Beginn um zwei Minuten. So kann kein Spieler ein zweites wkbai als Zuschauer öffnen oder einen zuschauenden Freund fragen, um zu sehen, wo der Feind gerade ist.

## Über ein Relay zuschauen <!-- #watching-through-a-relay -->

Ist in der Lobby des Hosts **Zuschauer erlauben** an, legt die Schaltfläche neben **höchstens** fest, wo die Zuschauer zusehen:

- **Zuschauer: als Gäste** (zu Beginn): Sie treten dem Host bei wie Gäste, bis zu 12. Sie sehen das Spiel live.
- **Zuschauer: über das Relay**: Sie sehen auf dem Relay zu, das beim Host unter [Optionen > Online](../options/online.md#spectator-relay) eingestellt ist, bis zu 200 und um **die Verzögerung** später. Gäste des Hosts können dann nicht zuschauen; der Bildschirm mit den Plätzen des Hosts schickt sie stattdessen zum Relay.

Beginnt das Spiel, verbindet sich der Computer des Hosts mit dem Relay und stellt das Spiel dort ein. Ist das Relay nicht erreichbar, geht das Spiel ohne es weiter, und der Host versucht es alle 10 Sekunden erneut. Ist das Relay voll, versucht es der Host eine Minute später wieder. Wird die gewünschte Spielkennung dort noch benutzt (bei einer Revanche unter derselben Kennung, während das letzte Spiel noch seine Verzögerung abspielt), versucht es der Host wieder, sobald jenes Spiel vorbei ist. Lehnt das Relay das Spiel endgültig ab (falscher Relay-Schlüssel), sagt der Chat des Hosts, warum, und das Spiel geht ohne Zuschauer weiter. Bleibt ein Relay weg oder lehnt es ab, steht das einmal im Chat des Hosts und nicht bei jedem Versuch (im Protokoll steht jeder). Das Spiel der Spieler wartet nie auf das Relay, weder beim Suchen noch beim Verabschieden; am Ende des Spiels wartet der Host höchstens 4 Sekunden auf ein Relay, das nicht antwortet.

## Die Verzögerung <!-- #the-delay -->

**Verzögerung: 120 s** (zu Beginn): wie weit die Zuschauer hinter den Spielern zurückliegen. Mit jedem Klick geht es durch 0, 30, 60, 120, 180, 300 und 600 Sekunden. Bei 0 sieht ein Zuschauer das Spiel live; davor warnt die Lobby.

Der Computer des Hosts hält das Spiel so lange zurück, bevor er irgendetwas an das Relay schickt. Darum sieht selbst der Betreiber des Relays das Spiel nie live. Endet das Spiel oder verlässt es der Host ins Menü, schickt der Host die letzten Minuten sofort, und das Relay hält sie für den Rest der Verzögerung zurück: Die Zuschauer sehen auch das Ende.

## Zuschauen <!-- #watching -->

Ein Zuschauer kann ein Spiel auf einem Relay auf drei Arten ansehen:

- Wähle unter **Mehrspieler > Spiele suchen** ein laufendes Spiel, in dessen Spalte für die Spieler „(Relay)“ steht, und klicke auf **Zuschauen**.
- Tritt dem Host bei: Der Bildschirm mit den Plätzen zeigt **Über das Relay zuschauen** statt **Beim Spiel zuschauen**.
- Gib `relay address/game id/host key` (Relay-Adresse, Spielkennung, Schlüssel des Hosts) bei **Host-Adresse** ein (zum Beispiel `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) und klicke auf **Zuschauen (Relay)** oder drücke die Eingabetaste. Der Chat des Hosts zeigt die ganze Zeile, sobald das Spiel auf dem Relay ist („Zum Zuschauen ... eingeben“): Gib sie so weiter, wie sie dasteht.

Hat das Spiel ein Passwort für Zuschauer, gib es zuerst bei **Passwort** ein. Schickt der Host seine Mods an seine Gäste (**Mods: Der Host schickt seine**), schickt sie das Relay auch an die Zuschauer, nur für dieses Spiel, so wie der Host an einen Gast. Weggelassen werden dabei Dateien, die so heißen wie ein Gerät unter Windows (`CON`, `NUL`, `COM1.lua` und Ähnliches) oder deren Namen Windows nicht anlegen kann, und aus einem Spiel werden höchstens 100000 Dateien übernommen. Dein Computer lädt das Spiel, wie es vor einigen Minuten war, und holt auf. Danach läuft es im Tempo des Spiels weiter, immer um die Verzögerung zurück. Zuschauer sehen die ganze Karte und die Statistik jedes Spielers, wie andere Zuschauer auch. Sie schreiben nur den anderen Zuschauern des Relays. Befehle geben können sie nicht: Das Relay leitet nichts von einem Zuschauer an den Host weiter.

Weist das Relay einen Zuschauer ab, sagt dessen Computer immer, warum, bevor er aufhört: falsches Passwort, kein solches Spiel auf dem Relay (vielleicht hat es noch nicht begonnen), der Host ist kurz weg, eine andere Spielversion, kein Zuschauerplatz mehr frei, zu viele Versuche oder Verbindungen von einer Adresse, oder die eigene Karte des Hosts ist größer, als das Relay annimmt (installiere die Karte und schau dann wieder zu).

Das Spiel eines Zuschauers wird laufend mit dem des Hosts verglichen. Weicht es je ab („nicht mehr synchron mit dem Host“), klicke auf **Wieder beitreten**.

Bricht die Verbindung des Hosts zum Relay ab, behält das Relay das Spiel noch eine Minute, und das Spiel des Hosts stellt es von selbst wieder ein. Die Zuschauer werden dann gebeten, wieder beizutreten („the spectator relay lost the host for a moment“, das Relay hatte den Host kurz verloren): Sieh auf demselben Weg wieder zu.

Ein Zuschauer, dessen Verbindung für das Spiel zu langsam ist, wird getrennt und erfährt den Grund („your connection to the spectator relay was too slow for this game“, deine Verbindung zum Zuschauer-Relay war zu langsam für dieses Spiel).

Was ein Relay schickt, hat Grenzen, damit ein defektes oder böswilliges Relay weder Host noch Zuschauer überfluten kann: Seine Begrüßung, Name, Host und Karte des Spiels und die Namen der Spieler werden auf 100 Zeichen gekürzt (der Name eines Mods auf 200), mehr als 1000 Mods werden nicht angenommen, und von seinen Zeilen erscheinen 300 auf einmal, danach höchstens 100 pro Sekunde. Eine Karte mit einem absurd langen Pfad wird weggelassen.

## Der Schlüssel des Hosts <!-- #the-hosts-key -->

Der Computer des Hosts erzeugt für jedes Spiel einen eigenen Schlüssel und signiert damit seine Prüfsummen des Spiels. Nur der Host hat diesen Schlüssel. Ein Relay kann seinen Zuschauern also kein anderes Spiel zeigen und dieses nicht verändern, ohne dass ihre Computer es merken. Das Relay entscheidet nie, welcher Schlüssel der des Hosts ist: Der Computer eines Zuschauers erfährt ihn außerhalb des Relays, durch „Spiele suchen“, durch den Bildschirm mit den Plätzen des Hosts oder durch den letzten Teil der eingetippten Adresse (`/host key`).

Stellt der Computer eines Zuschauers fest, dass es nicht das Spiel des Hosts ist, hört er auf zuzuschauen und sagt es („nicht das Spiel des Hosts“). Gibt das Relay die signierten Prüfsummen des Hosts nicht mehr weiter, hört er ebenfalls auf, nach etwa 20 Sekunden. Ohne den Teil `/host key` funktioniert die eingetippte Adresse auch, aber dann ist das Spiel nur so vertrauenswürdig wie das Relay: Der Chat weist darauf hin.

## Passwörter <!-- #passwords -->

Der Host hat auf dem Mehrspieler-Bildschirm zwei Passwörter:

- **Passwort**: was Spieler eingeben müssen. Leer: Jeder darf mitspielen.
- **Zuschauer**: was Zuschauer eingeben müssen (leer: dasselbe wie „Passwort“). Ein Gast, der dieses und nicht das Passwort der Spieler eingibt, darf nur zuschauen: Er bekommt keinen Platz in der Lobby und keinen in einem laufenden Spiel. Das gilt auf beiden Wegen.

Das Relay bekommt das Passwort nie, nur einen daraus gebildeten Prüfwert, und der Computer eines Zuschauers beweist, dass er das Passwort kennt, ohne es zu schicken.

## Die Einstellungen des Hosts <!-- #the-hosts-settings -->

Unter [Optionen > Online](../options/online.md#spectator-relay):

- **Zuschauer-Relay**: die Adresse des Relays, mit `:port`, wenn es nicht 1235 ist. Zuschauer bekommen sie so, wie du sie schreibst: Mit `localhost` oder einer Adresse in deinem eigenen Netzwerk (wie `192.168.1.5`) können nur Computer dort zuschauen, und dein Chat sagt es dir.
- **Schlüssel des Zuschauer-Relays**: der Schlüssel, den dir sein Betreiber gibt. Ein Relay ohne Schlüssel nimmt jeden Host an.

## Ein Relay betreiben <!-- #running-a-relay -->

`wkbai-relay` läuft unter Windows, Linux und macOS und braucht keine Dateien des Spiels. Unter Windows liegt es wkbai bei; für Windows (x64, ARM), Linux (x86_64, arm64; Ubuntu 22.04, Debian 12 oder neuer) und macOS (ein Programm für Apple-Chips und Intel, macOS 11 oder neuer) baut wkbais GitHub es auch einzeln als Download, für den sonst nichts installiert sein muss (eine .zip für Windows, eine .tar.gz für Linux und macOS, jeweils mit dem Relay und seinen Lizenzen). Starte es so:

```
wkbai-relay --port 1235 --key <a long random text>
```

Oder schreibe die Einstellungen in `relay.json`, in den Ordner, aus dem du es startest, oder neben das Relay selbst (so findet es sie auch als Dienst):

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB`: die größte eigene Karte des Hosts, die das Relay für Zuschauer aufhebt, die sie nicht haben; wem eine größere fehlt, der wird gebeten, sie zu installieren. `maxModMB`: dasselbe für die Mods des Hosts. `maxGameMB`: wie viel das Relay vom Verlauf eines Spiels höchstens aufhebt (ein echtes Spiel braucht einige MB pro Stunde); schickt ein Spiel mehr, endet es auf dem Relay, und seine Zuschauer erfahren den Grund. `maxTotalMB`: wie viel das Relay von allen Spielen zusammen höchstens aufhebt, damit es in den Arbeitsspeicher des Computers passt: Sind 7/8 davon belegt, werden neue Spiele abgewiesen („Das Relay ist voll“), bis andere enden; ist die Grenze überschritten, hebt es keine neue Karte und keine neuen Mods mehr auf (die Zuschauer werden gebeten, sie zu installieren), und das Spiel mit dem größten aufgehobenen Verlauf endet.

`snapshotAgeSeconds` (`--snapshot-age`): Kommt ein Zuschauer, wenn der aufgehobene Stand des Spiels älter ist als dieser Wert, bittet das Relay den Host um einen frischen, damit der Zuschauer schneller aufholt. `hostReturnSeconds` (`--host-return`): wie lange das Relay ein Spiel behält, dessen Host die Verbindung verloren hat, und auf dessen Rückkehr wartet; danach endet das Spiel.

`wkbai-relay --help` nennt seine Optionen und jede Einstellung der `relay.json` mit Bereich und Standardwert. Es verweigert eine unbekannte Option, eine Einstellung der falschen Art oder außerhalb ihres Bereichs (die Grenzen höchstens 4095, die Sekunden höchstens 86400) und eine `--config`-Datei oder eine `relay.json` daneben, die es nicht lesen kann, und sagt, warum. Seine ersten Zeilen zeigen, welches Relay es ist (den Commit, aus dem es gebaut wurde), und jede Einstellung, mit der es läuft; so siehst du, dass `relay.json` gelesen wurde. `wkbai-relay --version` zeigt nur die erste. Ein unbekannter Name in `relay.json` wird gemeldet und übergangen. Unter macOS wird ein mit dem Browser heruntergeladenes Relay womöglich blockiert, weil es von einem nicht verifizierten Entwickler stammt: `xattr -d com.apple.quarantine wkbai-relay` lässt es laufen.

Es braucht einen offenen UDP-Port 1235 (oder deinen eigenen). Gib den Schlüssel nur den Hosts, die dein Relay benutzen dürfen; ohne Schlüssel kann jeder Spiele darauf stellen. Was passiert, schreibt es in seine Konsole: angemeldete und beendete Spiele, Zuschauer, die kommen und gehen, Ablehnungen, Zuschauer, deren Verbindung für das Spiel zu langsam ist (sie erfahren es), und einmal pro Minute jedes Spiel mit dem Speicher, den es auf dem Relay belegt (neben `maxGameMB`). Was die Verbindungen einer IP-Adresse tun (abgelehnt, schaut zu, geht), schreibt es mit höchstens `logLinesPerMinute` Zeilen pro Minute, und für die Spiele, die es für diese Adresse bereithält, noch einmal so viele. So kann niemand deine Festplatte füllen, indem er sich immer wieder verbindet; der Rest wird in einer Zeile pro Minute zusammengezählt. Strg+C oder Strg+Untbr beendet es, unter Windows auch das Schließen seines Fensters: Vorher sagt es den Zuschauern, dass das Relay herunterfährt.

`wkbai-relay --new-key` gibt einen guten Schlüssel aus (32 zufällige Buchstaben und Ziffern), den du in `relay.json` kopierst; ein Schlüssel mit weniger als 16 Zeichen funktioniert, aber das Relay warnt, dass man ihn erraten kann. Schreibe den Schlüssel lieber in `relay.json` als in die Befehlszeile: Andere Benutzer des Rechners können die Befehlszeile eines Programms sehen, aber keine Datei, die nur du lesen darfst.

### Als Dienst unter Linux <!-- #as-a-service-on-linux -->

Soll es mit dem Server starten und wiederkommen, wenn es anhält, gib ihm einen eigenen Benutzer und eine systemd-Unit, `/etc/systemd/system/wkbai-relay.service` (hier liegen das Relay und seine `relay.json` in `/opt/wkbai-relay`):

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

Es findet `relay.json` neben sich selbst. `systemctl stop` sagt den Zuschauern, dass das Relay herunterfährt, und beendet es innerhalb weniger Sekunden; `journalctl -u wkbai-relay -f` zeigt laufend, was es schreibt. Unter seinem eigenen Benutzer kann es keinen Port unter 1024 öffnen; brauchst du einen, füge unter `[Service]` `AmbientCapabilities=CAP_NET_BIND_SERVICE` hinzu.

Das Relay verlangt 4 MB große Socket-Puffer, damit Datenschübe an viele Zuschauer nicht verloren gehen. Linux gewährt höchstens `net.core.rmem_max` und `net.core.wmem_max` (oft 208 kB); reicht das nicht, sagt es das Relay beim Start. Um mehr zu erlauben, schreibe `net.core.rmem_max = 4194304` und `net.core.wmem_max = 4194304` in `/etc/sysctl.d/90-wkbai-relay.conf` und führe `sudo sysctl --system` aus.

> wkbai: Das Zuschauer-Relay stammt von wkbai selbst.
