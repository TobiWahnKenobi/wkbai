---
title: Kamera
order: 20
translation-of: 4ba5dce521a4
---

# Kamera <!-- #camera -->

## Scrollen <!-- #scrolling -->

- **Pfeiltasten** oder **W A S D:** bewegen die Kamera in Blickrichtung über den Boden, vor, zurück, nach links und nach rechts.
- **Umschalt** gehalten: dreimal so schnell (Option [Schneller mit Umschalttaste](help:option/shiftScrollFactor)).
- **Der Fensterrand:** Ist [Scrollen am Fensterrand](help:option/edgeScroll) an, scrollt auch die Maus am Rand.
- **Bewegungstempo** ([Option](help:option/scrollSpeed)) legt für beides fest, wie schnell es geht.

## Drehen <!-- #turning -->

Halte die **mittlere Maustaste** (oder **0 auf dem Ziffernblock**) gedrückt und bewege die Maus:

- links und rechts dreht die Kamera im Kreis;
- hoch und runter neigt sie, von senkrecht nach unten bis senkrecht nach oben (nicht mit der festen Kamera).

Wie schnell, bestimmt **Drehtempo der Kamera** ([Option](help:option/cameraRotationSpeed)).

## Höhe und Zoom <!-- #height-and-zoom -->

- **Mausrad:** hoch und runter, 2 Meter je Raste.
- **Umschalt** gehalten, während du am Rad drehst: dreimal so weit je Raste (dieselbe Option [Schneller mit Umschalttaste](help:option/shiftScrollFactor) wie beim Scrollen).
- **Zoomtempo (Mausrad)** ([Option](help:option/wheelSpeed)) legt fest, wie weit eine Raste reicht, mit und ohne Umschalt.
- **Seitentaste gehalten** und die Maus hoch oder runter bewegt: stufenlos hoch und runter.

## Die feste Kamera <!-- #the-fixed-camera -->

Ist **Feste Kamera** an ([Option](help:option/fixedCamera), zu Beginn aus), verhält sich die Kamera wie die Standardansicht des Originals:

- das Mausrad **zoomt** (mit Umschalt in größeren Schritten und mit eigener Tempo-Option) zwischen nah (12 m über dem Boden, Blick 35° nach unten) und fern (110 m, 62° nach unten);
- beim Scrollen hält sie ihre Höhe über Hügeln und Tälern und gleicht sich dabei weich an;
- die mittlere Maustaste dreht sie nur im Kreis und neigt sie nie.

Ohne diese Option ist die Kamera frei: jede Höhe, jeder Winkel.

## Springen <!-- #jumping -->

| Taste oder Klick | Die Kamera springt zu |
|---|---|
| **Leertaste** | deiner Auswahl. Noch ein Druck: zur nächsten ausgewählten Einheit (eine Formation zählt als ein Ziel, in ihrer Mitte). |
| **Klick auf die Minikarte** | diesem Punkt (gleitend, oder sofort mit [Kamera rastet ein](help:option/cameraSnapping)) |
| Eine **Gruppentaste zweimal** (1 ... 0 innerhalb von 0,4 s) | der Mitte dieser Gruppe |
| Eine [Auswahltaste](selection.md#selection-keys) (V, I, B, ...) | der Einheit oder dem Gebäude, das sie ausgewählt hat |
| **Pos1** | dem Ort der letzten Warnung; noch einmal: zur vorigen (bis zu vier) |
| Ein Eintrag der **Zeitleiste** (F7), des **Protokolls der Aufzeichnung** oder der Aufzeichnungsleiste | dem Ort dieses Ereignisses |

Bei jedem Sprung behält die Kamera Höhe und Winkel und rückt so, dass der Ort in der Bildmitte liegt.

## Grenzen <!-- #limits -->

- Die Kamera bleibt über der spielbaren Karte.
- Sie sinkt nie tiefer als **3 m** über den Boden unter ihr ([Niedrigste Höhe über dem Boden](help:option/minHeight)) und steigt nie höher als **1000 m** ([Größte Kamerahöhe](help:option/maxHeight)).
- Wie weit du siehst, stellst du in den Grafikoptionen ein (Sichtweite).
