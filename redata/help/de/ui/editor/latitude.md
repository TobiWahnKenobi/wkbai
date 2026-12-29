---
title: Sonne und Breitengrad
order: 85
translation-of: a8c1599f2a59
---

# Sonne und Breitengrad <!-- #sun-and-latitude -->

Der Abschnitt **Sonne und Breitengrad** legt fest, wie weit nördlich oder südlich des Äquators deine Karte liegt. Er erscheint in jedem Modus des [Karteneditors](index.md), über dem Namen der Karte.

Der Breitengrad bestimmt die Bahn der Sonne und die Länge des Tages je nach Jahreszeit, in Spielen mit [Tag und Nacht](../../mechanics/day-night.md) oder den [Jahreszeiten](../../mechanics/seasons-weather.md). Je weiter vom Äquator, desto tiefer steht die Sonne und desto länger sind die Sommertage und Winternächte. Er bestimmt auch, wie hoch der Himmelspol am Nachthimmel steht, und das [Klima](climate.md), das für die Karte berechnet wird.

## Der Breitengrad <!-- #the-latitude -->

- **Breitengrad:** der Regler, von 75° S bis 75° N.
- **Britannien:** stellt 53° N ein. Eine Karte ohne eigenen Breitengrad öffnet sich mit dem Britanniens, eine Originalkarte mit ihrem Breitengrad aus wkbais Tabelle ([die Originalkarten](../../mechanics/climate.md#the-original-maps)).
- **Wie ...:** eine Liste von Orten als Ausgangspunkt: der Äquator, die Sahara, Rom, Mitteleuropa, London, Edinburgh, Oslo und der Polarkreis.

Südlich des Äquators ist der Sommer des Spiels weiterhin die Jahreszeit der langen Tage; die Mittagssonne steht dann im Norden.

## Die drei Tage <!-- #the-three-days -->

Ein Bild zeigt die Höhe der Sonne über dem Horizont im Lauf von 24 Stunden, zu Mittsommer, zur Tagundnachtgleiche und zu Mittwinter. Darunter stehen für jeden dieser Tage:

- **die Länge des Tages** oder **Mitternachtssonne**, wenn die Sonne nicht untergeht, oder **Polarnacht**, wenn sie nicht aufgeht;
- **die Höhe der Mittagssonne.**

Die letzte Zeile rechnet die Stunden in die Uhr des Spiels um: wie viele Minuten Tageslicht ein Spieltag zu Mittsommer und zu Mittwinter hat.

| Breitengrad | Tag zu Mittsommer | Tag zu Mittwinter | Mittagssonne zu Mittsommer |
|---|---|---|---|
| 0° (der Äquator) | 12 h | 12 h | 67° |
| 47° N (Mitteleuropa) | 15,7 h | 8,3 h | 66° |
| 53° N (Britannien) | 16,7 h | 7,3 h | 60° |
| 70° N | Mitternachtssonne | Polarnacht | 43° |

Bei einem Spieltag von 20 Minuten auf 53° N sind das etwa 14 Minuten Tageslicht zu Mittsommer und 6 zu Mittwinter.

## Den Tag hier zeigen <!-- #preview-the-day-here -->

**Den Tag hier zeigen** schaltet Tag und Nacht und die Jahreszeiten ein, mit klarem Wetter, damit du die Sonne auf deiner Karte sehen kannst. Dazu kommen zwei Regler:

- **Jahreszeit:** Frühling, Sommer (Mittsommer), Herbst oder Winter (Mittwinter).
- **Stunde:** die Tageszeit, 0 bis 24 h.

Die Uhr läuft von der eingestellten Stunde weiter. Nimmst du das Häkchen weg, kommen die vorherigen Einstellungen zurück; die Karte wird ohne die Vorschau gespeichert.

## Speichern <!-- #saving -->

[Speichern](saving.md#save-map) schreibt den Breitengrad in die Datei `map.json` der Karte, als `environment.latitude` ([wkbais Kartenformat](map-format.md)). Er gilt in jedem Spiel, das auf der Karte beginnt.

> wkbai: Im Originalspiel läuft die Sonne immer wie auf 47° N. wkbai gibt den Originalkarten eigene Breitengrade (35° bis 62° N); eigene Karten ohne Breitengrad behalten 47° N. Der [Breitengrad](../frontend/skirmish/weather.md#latitude) in der Lobby kann für ein Spiel einen anderen festlegen.
