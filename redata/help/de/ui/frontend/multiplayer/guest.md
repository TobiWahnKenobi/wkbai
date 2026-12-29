---
title: Einem Spiel beitreten
order: 20
translation-of: ef531a1ae859
---

# Einem Spiel beitreten <!-- #joining-a-game -->

Die Lobby des Gastes: was der Host eingestellt hat, der Chat und dein Platz im Spiel. Karte und Regeln legt der Host fest; du wählst eine Position, deine Farbe und dein Team und sagst, wann du bereit bist.

![Die Lobby des Gastes](shot:frontend-mpguest)

## Verbindung <!-- #connection -->

Die Zeile ganz oben: „Verbinde mit ...“, solange die Verbindung aufgebaut wird, „Verbunden als“ und dein Name, sobald du drin bist, oder in Rot, dass es keine Verbindung gibt oder dass der Host dich abgewiesen hat und warum (falsches Passwort, kein freier Platz, unpassende Mods oder Version, gesperrtes Spiel).

## Die Lobby des Hosts <!-- #the-hosts-lobby -->

Der Name der Karte, darunter eine Zeile je Startposition: Nummer, Spieler, Farbe, Team und „bereit“ bei jedem Gast, der es ist. Deine eigene Zeile ist orange, der Host und die anderen Gäste sind grün, KI-Generäle gelb, leere Positionen grau.

Ein Klick auf eine freie Position (die eines KI-Generals oder eine leere) bittet den Host darum. Wechselst du die Position, bist du nicht mehr bereit.

Unter der Liste steht, wie lange jeder Spieler im Spiel des Hosts pausieren darf („Jeder Spieler darf 5 Min. je 30 Min. Spielzeit pausieren“ oder „Pausieren ist in diesem Spiel aus“). Das Tempo eines Mehrspielerspiels ist fest. Siehe [Pausenzeit](host.md#pause-time).

## Die Karte des Hosts <!-- #the-hosts-map -->

Spielt der Host eine Karte, die du nicht hast, oder eine gleichnamige, die sich von seiner unterscheidet, erscheint eine Frage: „Für ein Spiel bei diesem Host muss die Karte ... heruntergeladen werden“, mit der Größe der Karte. **Herunterladen** holt die Fassung des Hosts; die Zeile oben rechts zeigt, wie weit sie ist. **Abbrechen** verlässt die Lobby.

Die heruntergeladene Karte liegt getrennt von deinen eigenen (im Ordner `netmaps` deines Benutzerordners) und wird nur für Spiele auf der Karte dieses Hosts verwendet: Deine eigene Karte mit demselben Namen bleibt, wie sie ist. Sie wird für spätere Spiele und für deren Aufzeichnungen aufgehoben (die letzten 16 Karten). Das Verzeichnis dieser Karten wird immer als Ganzes geschrieben; stürzt dabei etwas ab oder fällt der Strom aus, bleibt es, wie es war. Solange du die Karte des Hosts nicht hast, kannst du dich nicht bereit melden und in einem laufenden Spiel keinen Platz nehmen, und der Host kann nicht starten. Trittst du einem laufenden Spiel bei, wird zuerst die Karte heruntergeladen und erst danach der Stand des Spiels.

Stellt sich beim Laden des Spiels heraus, dass die Karte des Hosts beschädigt ist, lehnt dein Computer sie mit einer Fehlermeldung („Fehler: …“) ab, und wkbai schließt sich; eine kaputte Karte spielt es nie.

## Deine Farbe und dein Team <!-- #your-colour-and-team -->

In deiner eigenen Zeile nimmt ein Klick auf die Farbe die nächste Farbe und ein Klick auf das Team das nächste Team (1 bis 4 oder keines). Das sind Anfragen: Die Lobby des Hosts setzt sie um, und du siehst sie einen Moment später.

## Einem laufenden Spiel beitreten <!-- #joining-a-running-game -->

Hat das Spiel schon begonnen, zeigt die Liste stattdessen die Plätze, die du übernehmen kannst: Seiten, die ein KI-General spielt, und Seiten, deren Spieler gegangen ist. Klicke auf eine, um sie zu spielen. **Beim Spiel zuschauen** (wenn der Host Zuschauer erlaubt) lässt dich als Zuschauer dazu; wie viele Zuschauerplätze frei sind, steht daneben. Sehen die Zuschauer des Hosts über ein [Zuschauer-Relay](../../../multiplayer/spectator-relay.md) zu, führt dich **Über das Relay zuschauen** dorthin: Das Spiel wird dann einige Minuten verzögert gezeigt. Hast du das Passwort für Zuschauer eingegeben und nicht das für Spieler, kannst du nur zuschauen. „Kein Platz ist frei.“ heißt, dass du nur zuschauen oder gar nicht beitreten kannst. Dein Computer bekommt den Stand des Spiels geschickt und holt den Rückstand in ein paar Sekunden auf.

## Chat <!-- #chat -->

Die rechte Hälfte des Bildschirms: die Nachrichten der Lobby. Schreib in die Zeile ganz unten und drücke die Eingabetaste, um sie zu senden.

## Armee ausheben <!-- #army-enlistment -->

In einem Walhalla-Spiel öffnet das statt des Chats dein Feld [Armee ausheben](../skirmish/army.md); ein zweiter Klick bringt den Chat zurück. Deine Armee wird bei jeder Änderung an den Host geschickt.

## Bereit <!-- #ready -->

Sagt dem Host, dass du bereit bist; danach steht dort **Nicht bereit**, damit du es zurücknehmen kannst. Der Host kann erst starten, wenn alle Gäste bereit sind.

## Zurück <!-- #back -->

Verlässt die Lobby des Spiels. Esc tut dasselbe.

> wkbai: Die Lobby des Gastes ist wkbais eigene; die des Originals lief über GameSpy.
