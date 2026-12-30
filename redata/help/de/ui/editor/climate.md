---
title: Klima
order: 86
translation-of: 1c3dbbbc16d1
---

# Klima <!-- #climate -->

Der Abschnitt **Klima** legt das [Klima](../../mechanics/climate.md) der Karte fest: Länge, Temperatur und Wetter der Jahreszeiten und wie die Flüsse steigen, in Spielen mit Jahreszeiten. Er erscheint in jedem Modus des [Karteneditors](index.md) unter [Sonne und Breitengrad](latitude.md); klicke auf seinen Titel, um ihn zu öffnen. In der Lobby lässt sich für ein Spiel ein anderes Klima wählen ([Klima](../frontend/skirmish/weather.md#climate)).

## Klasse <!-- #class -->

- **Nach Breitengrad und Karte:** Das Spiel berechnet das Klima bei jedem Start der Karte aus dem Breitengrad und den Feldern der Karte, es folgt also deinen Änderungen.
- **Klassisch (die Jahreszeiten des Spiels):** vier gleich lange Jahreszeiten mit etwa 12, 24, 11 und −3 °C und das Wetter des Spiels, wie im Originalspiel. In der gespeicherten Karte bleibt es klassisch.
- **Eines der zehn Klimas** (von „Gemäßigt ozeanisch“ bis „Subarktisch“, dazu „Maritim subarktisch“): dieses Klima, egal was die Karte ergibt.

**Die Karte ergibt** nennt das Klima, das aus dem Breitengrad und den Feldern folgt, und den Grund: zum Beispiel „Die Karte ergibt: Mediterran (38,0° N: 31 % Meer, 4 % Wald, 6 % Wüste, 0 % Schnee, Höhenunterschied 45 m)“, mit „, Gebirge“ hinter dem Klima auf einer Karte mit großen Höhenunterschieden und „ein Fluss von außerhalb“, wenn einer vom Rand hereinfließt.

## Neu messen <!-- #measure-again -->

Misst die Felder der Karte neu (Meer, Gewässer, Wald, Sand und Schnee, Höhe und Hänge, einen Fluss vom Rand her), nachdem du sie geändert hast, und aktualisiert, was die Karte ergibt.

## Das Jahr <!-- #the-year -->

Ein Balken für das Jahr: der Anteil jeder Jahreszeit und ihre mittlere Temperatur. Monsun und Regenwald zeigen eine Trocken- und eine Regenzeit.

## Das Diagramm <!-- #the-chart -->

Das Jahr als Diagramm: **orange** die mittlere Temperatur, **blau**, wie nass jede Jahreszeit ist, und **türkis** die [jährliche Flut](../../mechanics/climate.md#the-annual-flood), wo das Klima eine hat. Die Linien markieren Mittsommer und Mittwinter.

## Überschwemmungen, Schneeschmelze und Wald <!-- #floods-snowmelt-and-forest -->

Unter dem Diagramm steht, was das Klima mit dem Wasser macht:

- **Die jährliche Flut** (einer Flussoase): wie weit der Fluss jedes Jahr vom Oberlauf her steigt und dass das überschwemmte Ackerland ein Jahr lang 25 % mehr Ertrag bringt.
- **Schneeschmelze:** wie viel Hochwasser ein schneereicher Winter im Frühling bringt.
- **Der Wald** hält den Regen zurück: um wie viel niedriger und langsamer die Überschwemmungen sind.

## Speichern <!-- #saving -->

[Speichern](saving.md#save-map) schreibt das Klima in die Datei `map.json` der Karte, als `environment.climate` ([wkbais Kartenformat](map-format.md)): „Klassisch“ als `classic`, **Nach Breitengrad und Karte** als `auto`. Auch ein Kartenordner ohne diesen Schlüssel spielt sich wie `auto`.

Bei einer Originalkarte nimmt der Editor den Breitengrad aus wkbais Tabelle der Originale ([die Originalkarten](../../mechanics/climate.md#the-original-maps)).

> wkbai: Das Originalspiel kennt kein Klima.
