---
title: Reiter „Einstellungen“
order: 20
translation-of: a504bd2dd240
---

# Reiter „Einstellungen“ <!-- #settings-tab -->

Die Karte und die Regeln des Spiels. Am Anfang stehen hier die Standardwerte des Originalspiels, nur „Ohne Kriegsnebel“ ist aus.

![Der Reiter „Einstellungen“ im Standardmodus](shot:frontend-skirmish-settings)

## Kartenvorschau <!-- #map-preview -->

Oben links: das Bild der gewählten Karte. Hat eine Karte kein Bild, steht dort ihr Name.

## Filter nach Spielerzahl <!-- #players-filter -->

**Alle** zeigt jede Karte; die runden Schaltflächen **2** bis **8** zeigen nur die Karten für so viele Spieler. Die gewählte Karte bleibt gewählt, wenn sie noch in der gefilterten Liste steht.

## Die Kartenliste <!-- #the-map-list -->

Die Karten zum Spielen, in der Form „Vier Gipfel (2)“: erst der Name, dann die Zahl der Startpositionen. Zuerst kommen die Gefechtskarten, dann die Provinzen der Kingmaker-Kampagne als Gefechtskarten, dann Karten aus dem [Karteneditor](../map-editor.md) und andere [Kartenordner](../../editor/map-format.md) unter ihren eigenen Namen (nur bei „Alle“). Eine Karte, die „N Player ...“ heißt, steht dagegen bei den Gefechtskarten ([Der Name für das Gefecht](../../editor/saving.md#name-it-for-skirmish)). Ein Kartenordner kann eigene Tageszeit, Jahreszeiten und eigenes Wetter mitbringen; das Spiel beginnt dann damit statt mit den Einstellungen aus [Jahreszeiten & Wetter](weather.md), die du auf dem Standard gelassen hast ([Tag und Wetter der Karte](../../editor/map-format.md#the-maps-own-day-and-weather)). Ein Klick wählt eine Karte; der [Reiter „Spieler“](players.md) besetzt ihre Positionen neu. Eine Karte, deren Name nicht mit „N Player“ beginnt, bekommt für jeden ihrer Startplätze eine Position.

**Karte wird vorbereitet:** Ein Kartenordner, der neu ist oder sich geändert hat, wird zuerst aufgebaut ([der build-Ordner](../../editor/map-format.md#the-build-folder)). Bis das fertig ist, verdeckt ein Fenster „Karte wird vorbereitet“ mit Fortschrittsbalken und aktuellem Schritt die Lobby; bei einer großen Karte dauert das etwa 40 Sekunden, einmal nach jeder Änderung. Das Spiel friert dabei nicht ein.

## Nahrung, Holz und Gold <!-- #start-food-wood-and-gold -->

Wie viel jeder Spieler am Anfang von jedem Rohstoff hat (nur im Standardmodus). 0 bis 100.000; am Anfang 500 Nahrung, 500 Holz und 200 Gold. **-** und **+** ändern den Wert um 100 (Gold um 50); halte eine Schaltfläche gedrückt, damit es schneller geht, und die Umschalttaste für zehnmal so große Schritte.

## Bevölkerungsgrenze <!-- #population-limit -->

Wie viele Leute (Bauern und Soldaten) jeder Spieler höchstens haben darf: 10 bis 10.000, am Anfang 200, in Schritten von 10 (100 mit der Umschalttaste). Nur im Standardmodus.

## Zufällige Rohstoffe <!-- #randomise-resource -->

Ob Stein und Gold der Karte dort bleiben, wo der Kartenbauer sie hingesetzt hat. **Aus:** Sie bleiben. **Niedrig**, **Mittel** (am Anfang) oder **Hoch:** Sie werden entfernt und in dieser Menge zufällig neu verteilt, in der Nähe jedes Gutshofs und über die Karte. Ein Klick nimmt die nächste Möglichkeit.

## Standardmodus und Walhalla-Modus <!-- #standard-mode-and-valhalla-mode -->

Die beiden Spielarten:

- **STANDARDMODUS:** Jeder Spieler beginnt mit einer Stadt und baut eine Wirtschaft und eine Armee auf.
- **WALHALLA-MODUS:** Jeder Spieler beginnt mit einem Gutshof und einer Armee, die er im [Reiter „Armee ausheben“](army.md) mit Rohstoffpunkten gekauft hat. Flaggen zu erobern und zu halten bringt Siegpunkte; wer zuerst die Grenze erreicht, gewinnt, und wer keine Einheiten mehr hat, verliert. An die Stelle der Rohstoffe treten die fünf eigenen Werte von Walhalla.

## Rohstoffpunkte <!-- #resource-points -->

Nur Walhalla: die Punkte, mit denen jeder Spieler eine Armee ausheben kann. 0 bis 100.000, am Anfang 2.500, in Schritten von 250.

## Siegpunkte <!-- #victory-point-limit -->

Nur Walhalla: wie viele Siegpunkte das Spiel gewinnen. Jede gehaltene Flagge bringt ihrem Besitzer jede Sekunde Punkte. 1.000 bis 1.000.000, am Anfang 10.000, in Schritten von 1.000.

## Nahrung in Walhalla <!-- #valhalla-mode-food -->

Nur Walhalla: die Nahrung, mit der jeder Spieler seine Armee ernährt. 0 bis 1.000.000, am Anfang 20.000, in Schritten von 1.000.

## Leben je Einheit <!-- #unit-lives -->

Nur Walhalla: wie oft eine gefallene Einheit zurückkommt. 0 bedeutet **Unendlich**, das ist der Standard; sonst 1 bis 100.

## Eroberbare Flaggen <!-- #capturable-flags -->

Nur Walhalla: wie viele Flaggen auf der Karte stehen, um die gekämpft wird. 0 bis 20, am Anfang 4.

## Teams beisammen <!-- #team-placement -->

Sind im Reiter „Spieler“ Teams gewählt, beginnen Mitspieler eines Teams an benachbarten Positionen rund um die Karte statt dort, wo die Liste sie hinsetzt. Jeder Spieler behält seine Farbe. Am Anfang aus.

## Pausiert starten <!-- #start-paused -->

Eine Einstellung von wkbai, am Anfang aus, nur im Einzelspielermodus. Ein: Ein Spiel wartet, sobald es geladen ist, und auf dem Bildschirm steht „Das Spiel ist pausiert. Zum Starten P drücken.“ (mit deiner eigenen [Pausetaste](../../../controls/keys.md#game), wenn du sie geändert hast). Bis du die Taste drückst, stehen KI, Einheiten, Wetter und Uhr still. Du kannst dich inzwischen umsehen und Befehle geben; deine Einheiten ziehen los, sobald das Spiel beginnt, der Preis einer Einheit, die du ausbildest, wird aber sofort abgezogen.

Es ist ein gemeinsamer Schalter für alle Einzelspielerspiele: Gefechte, die [Kampagne](../campaign-map.md#start-paused), die [Tutorials](../tutorial.md#start-paused), [Spielstände und Aufzeichnungen](../load.md#start-paused) und ein neu gestartetes Level. Er steht auf jeder dieser Seiten und bleibt sofort für alle weiteren Spiele gespeichert. Mehrspielerspiele, die kurzen Filmlevel einer Kampagne und der Karteneditor warten nie.

## Königsfigur <!-- #king-piece -->

Nur im Standardmodus. Jeder Spieler bekommt einen König mit Banner vor seinen Gutshof; stirbt dein König, verlierst du. Am Anfang aus.

## Ohne Kriegsnebel <!-- #clear-fog-of-war -->

An: Die ganze Karte ist das ganze Spiel über für alle sichtbar. Aus (der Standard von wkbai): Du siehst nur, was deine Einheiten und Gebäude sehen, und was du erkundet hast, bleibt abgedunkelt. Siehe [Kriegsnebel](help:mechanic/fog-of-war).

## Diplomatie erlauben <!-- #allow-diplomacy -->

An und ohne Teams: Spieler können ihre Beziehungen im Spiel ändern (Bündnisse anbieten, Frieden schließen, Krieg erklären). Mit Teams bleiben die Teams in jedem Fall das ganze Spiel über gleich, und Mitspieler eines Teams können einander Tribut schicken. Siehe [Diplomatie](help:mechanic/diplomacy).

## Teamaufklärung <!-- #team-reconnaissance -->

An: Jeder Spieler beginnt mit der Forschung, durch die Verbündete sehen, was die Einheiten des anderen sehen.

## Barbarenstämme <!-- #barbarian-tribes -->

An: Ein oder zwei Barbarenhütten erscheinen an zufälligen Stellen, die von einem Gutshof aus erreichbar sind. Die Barbaren sind ein eigener Spieler und allen feindlich gesinnt. Die Wache eines Dorfes kommt aus ihrem Hüttenring heraus, um Feinde in der Nähe zu bekämpfen, und die Plünderer brechen vom Rand des Dorfes auf.

## Aggressive KI <!-- #aggressive-ai -->

Nur in wkbai, am Anfang an: Die KI-Generäle halten weniger Bauern und greifen an, wann immer sie sich eine Armee leisten können. Aus: Sie spielen so, wie es allein die Skripte des Originals vorgeben. Eine [Lua-KI](players.md#ai) braucht diesen Schalter.

## Gratis-Bauern für die KI <!-- #free-peasants-for-the-ai -->

Nur in wkbai, am Anfang an (Standardmodus, mit „Aggressive KI“): Jeder KI-General bekommt in den ersten 20 Minuten alle 30 Sekunden 50 Nahrung, den Preis eines Bauern. Alle bekommen gleich viel, zusammen 2.000 Nahrung; menschliche Spieler bekommen nichts. Aus: Die KI-Generäle beginnen unter denselben Bedingungen wie du. In beiden Fällen bekommt eine KI, die weniger als 4 Bauern und zu wenig Nahrung für einen neuen hat, die Nahrung für den nächsten. Ein Spielstand aus der Zeit, bevor wkbai diese Einstellung hatte, läuft ohne Gratis-Bauern weiter.

## Spiel aufzeichnen <!-- #record-game -->

Nur in wkbai, am Anfang aus: Das Spiel wird aufgezeichnet, damit du es unter [Spiel laden > Aufzeichnungen](../load.md#replays) noch einmal ansehen kannst. Eine Aufzeichnung enthält nur die Einstellungen und die gegebenen Befehle und bleibt deshalb klein.

## Im Mehrspielermodus <!-- #in-multiplayer -->

Die Lobby des Hosts hat in diesem Reiter weitere Einstellungen, siehe [die Lobby des Hosts](../multiplayer/host.md#the-hosts-settings): „Server sperren“, „KI übernimmt Spieler, die gehen“, „Zuschauer erlauben“ und die Regeln für Mods, Versionen und Agenten der Gäste.

> wkbai: Alle Schalter und Werte des Originals sind da, mit denselben Standardwerten; nur „Ohne Kriegsnebel“ lässt wkbai aus.
