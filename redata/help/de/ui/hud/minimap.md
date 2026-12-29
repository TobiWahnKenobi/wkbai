---
title: Minikarte
order: 50
translation-of: a2500c757276
---

# Minikarte <!-- #minimap -->

![Die Minikarte mit ihren vier Bogenschaltflächen und einem roten Warnpunkt](shot:hud-minimap)

Die runde Anzeige in der rechten unteren Ecke enthält eine Karte des ganzen bespielbaren Gebiets, Norden ist oben.

## Was sie zeigt <!-- #what-it-shows -->

- **Das Land:** das eigene Bild der Karte. Mit Wetter sind auch Schnee und Eis darauf zu sehen.
- **Kriegsnebel:** Wo keine deiner Einheiten hinsieht, ist die Karte dunkler (bei eingeschaltetem Kriegsnebel; siehe [Kriegsnebel](help:mechanic/fog-of-war)).
- **Einheiten und Gebäude** als kleine Quadrate in der Farbe ihres Spielers; Gebäude sind größer. Bäume und andere neutrale Rohstoffe sind dunkelgrün; ein Wald erscheint als dunkelgrüner Fleck, ein Punkt je Bildpunkt der Minikarte, weiß, wenn die Bäume verschneit sind.
- **Feinde im Nebel:** Feindliche Einheiten, die du nicht sehen kannst, fehlen; feindliche Gebäude stehen dort, wo du sie zuletzt gesehen hast.
- **Ein verkleideter Feind** erscheint in deiner eigenen Farbe, so wie er für dich aussieht.

Eine Karte, die nicht quadratisch ist, sitzt wie im Original in der Mitte des Quadrats, mit dunklen Balken an den Seiten.

## Die Kameramarkierung <!-- #the-camera-marker -->

Ein weißer Pfeil steht dort, wo die Kamera ist, und zeigt in ihre Blickrichtung.

## Die Kamera bewegen <!-- #moving-the-camera -->

- **Klicke** auf die Minikarte: Die Kamera blickt auf diesen Punkt. Sie gleitet in etwa einer Drittelsekunde dorthin; ist **Kamera rastet ein** an ([Option](help:option/cameraSnapping)), springt sie sofort.
- **Halte und ziehe** auf der Minikarte: Die Kamera folgt der Maus.
- Ein Klick auf die dunklen Balken einer nicht quadratischen Karte führt zum nächstgelegenen Rand.

Ein Klick auf die Minikarte wählt nie etwas aus und gibt nie einen Befehl.

## Die vier Schaltflächen <!-- #the-four-buttons -->

Vier Bögen rund um die Karte sind Schaltflächen. Ein Bogen mit **grünem Rand** ist eingeschaltet.

| Bogen | Schaltfläche | Was sie bewirkt |
|---|---|---|
| Links | **Militäreinheiten** | Zeigt oder verbirgt Soldaten auf der Karte. |
| Unten | **Zivile Einheiten** | Zeigt oder verbirgt Bauern und andere Zivilisten. |
| Rechts | **Rohstoffe** | Zeigt oder verbirgt Bäume, Vorkommen und andere Rohstoffe. |
| Oben | **Bauernübersicht** | Öffnet die Röhren der [Bauernübersicht](peasant-activity.md) über der Minikarte. Jeder Klick schaltet weiter: geschlossen, die Röhre der untätigen Bauern, alle fünf Röhren, geschlossen. |

Zu welcher Gruppe etwas gehört, legen die Spieldaten fest. Eine Gruppe auszublenden macht nur die Karte übersichtlicher; im Spiel ändert sich nichts.

## Ortssignale <!-- #pings -->

Ein **weißer Ring**, der sich anderthalb Sekunden lang um einen Ort zusammenzieht, zeigt, wohin dich eine Taste gerade gebracht hat: eine [Auswahltaste](../../controls/selection.md#selection-keys) (V, I, B ...) oder **Pos1** (die letzte Warnung).

## Warnungen <!-- #alerts -->

Die Spieldaten warnen dich auf der Minikarte:

- **ein blinkendes Quadrat:** An diesem Ort geht einige Sekunden lang etwas vor, zum Beispiel wird eine deiner Einheiten angegriffen (rot);
- **sich schließende Kreise:** Ringe, die sich nacheinander um einen Ort zusammenziehen, zum Beispiel ein brennendes Gebäude (orange) oder eine Sichtung durch einen Späher oder Turm (grün).

Die Farbe bestimmt das Skript: Rot, Orange, Grün, Gelb, Weiß, Blau oder die Farbe eines Spielers. **Pos1** führt die Kamera nacheinander zu den letzten vier Warnorten, zum neuesten zuerst.

> wkbai: Die beiden Skriptwarnungen des Originals sind erhalten; ihre genaue Größe und Geschwindigkeit auf der Minikarte des Originals wurden nicht gemessen.

## Zielmarkierungen <!-- #objective-markers -->

In den Tutorials und einigen Kampagnenleveln markiert ein **goldener Ring**, der wie atmend größer und kleiner wird, den Ort, um den es bei einem Ziel geht, oder er folgt der betreffenden Einheit.

## In einer Wiederholung <!-- #in-a-replay -->

Eine Wiederholung markiert ihre Ereignisse eine Zeit lang auf der Minikarte, mit den Symbolen des Spiels: gekreuzte Schwerter für eine Schlacht, ein Belagerungsgerät, ein Schwert für einen Überfall, ein Gebäude für eine neue Siedlung, ein flackerndes Feuer für ein zerstörtes Gebäude, ein blinkendes rotes Kreuz für einen besiegten Spieler. Das Symbol eines Kampfes pulsiert, solange er dauert. Siehe [Steuerung der Wiederholung](replay-controls.md).
