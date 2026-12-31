---
title: Spiel laden
order: 30
translation-of: ba703abaa134
---

# Spiel laden <!-- #load-game -->

Öffnet einen Spielstand oder spielt ein aufgezeichnetes Spiel ab. Du kommst aus dem [Hauptmenü](main.md) und aus dem [Spielmenü](ingame-menu.md) hierher.

![„Spiel laden“ mit der Liste der Spielstände](shot:frontend-load)

## Die Reiter <!-- #the-tabs -->

- **Gefecht:** alle Spielstände: deine eigenen und die Szenarien, die dem Spiel als Spielstand beiliegen (zum Beispiel „Marjoria's Keep“).
- **Kampagne** und **Mehrspieler:** vorerst grau. Spielstände sind noch nicht nach Spielart sortiert, deshalb stehen alle unter „Gefecht“.
- **Aufzeichnungen:** die aufgezeichneten Spiele, siehe unten.

## Die Liste <!-- #the-list -->

Eine Zeile je Spielstand, mit seinem Namen. Ein Klick wählt ihn aus, ein Doppelklick lädt ihn sofort. Das Mausrad scrollt; passen nicht alle Spielstände hinein, geht es auch mit der Bildlaufleiste rechts.

## Aufzeichnungen <!-- #replays -->

Die Spiele, die mit **Spiel aufzeichnen** im [Reiter „Einstellungen“](skirmish/settings.md#record-game) der Gefechtslobby aufgenommen wurden, die neuesten zuerst, in vier Spalten:

- **Name:** der Name der Aufzeichnung (am Anfang Karte, Datum und Uhrzeit).
- **Karte:** die Karte, auf der gespielt wurde.
- **Aufgezeichnet:** wann.
- **Länge:** wie lange das Spiel dauerte.

Eine Aufzeichnung spielt das ganze Spiel im Spiel selbst noch einmal ab, genau wie es war, und ohne Kriegsnebel. Dabei kannst du anhalten, das Tempo ändern und vorspringen; siehe [Eine Aufzeichnung ansehen](help:ui/hud/replay).

![Der Reiter „Aufzeichnungen“](shot:frontend-load-replays)

## Laden <!-- #load -->

Lädt den gewählten Spielstand oder startet die gewählte Aufzeichnung. Ein Doppelklick auf eine Zeile tut dasselbe.

## Umbenennen <!-- #rename -->

Nur im Reiter „Aufzeichnungen“: gibt der gewählten Aufzeichnung einen neuen Namen. Ein Fenster mit dem Namen öffnet sich; **OK** (oder die Eingabetaste) übernimmt den neuen, **Abbrechen** (oder Esc) lässt den alten. Nur der angezeigte Name ändert sich, nicht der Ordner der Aufzeichnung.

## Löschen <!-- #delete -->

Löscht nach einer Rückfrage den gewählten Spielstand. Löschen kannst du nur Spielstände, die du selbst angelegt hast; bei denen des Spiels und bei Levels bleibt die Schaltfläche grau. Die Begleitdateien des Spielstands werden mit gelöscht.

## Pausiert starten <!-- #start-paused -->

Der Schalter rechts neben „Zurück“, am Anfang aus. Ein: Ein Spielstand oder eine Aufzeichnung wartet nach dem Laden. Ein Spielstand zeigt das Wetter, den Wind und die Gezeiten, mit denen er gespeichert wurde, und geht weiter, wenn du die Pausetaste (P) drückst. Eine Aufzeichnung startet mit ihrer eigenen [Pausetaste](../../controls/keys.md#replays) (am Anfang ebenfalls P) oder der Wiedergabe-Schaltfläche; ein Sprung nach vorn bringt sie weiter und lässt sie pausiert. Es ist derselbe Schalter wie in der Gefechtslobby, siehe [Pausiert starten](skirmish/settings.md#start-paused).

## Zurück <!-- #back -->

Führt auf die Seite zurück, von der du gekommen bist. Esc tut dasselbe.

## Tipps <!-- #tips -->

- Deine Spielstände liegen in deinem Benutzerordner, `%APPDATA%\wkbai\saved\Save_Games`, nie im Spielordner.
- Ein gespeichertes Mehrspielerspiel setzt du nicht hier fort, sondern unter [Mehrspieler > Spiel laden](multiplayer/index.md#load-game), damit die anderen Spieler ihre Plätze wieder einnehmen können.

> wkbai: Aufzeichnungen gibt es nur in wkbai. Spielstände werden im eigenen Textformat des Originalspiels geschrieben.
