---
title: Texturen
order: 20
translation-of: 432ee4d9daa5
---

# Texturen <!-- #textures -->

Der Modus **Texturen** malt die Bilder des Bodens. Die Karte ist ein Raster aus quadratischen Feldern mit 5 m Seitenlänge, und jedes Feld zeigt eine Textur: Gras, Erde, Fels, Sand, Schnee, ein Flussbett oder einen Übergang zwischen zweien davon.

Wähle eine Gruppe und eine Textur, dann halte die linke Maustaste auf dem Boden und bewege die Maus. Jedes Feld, dessen Mitte im Pinsel liegt, bekommt die Textur.

## Gruppe <!-- #group -->

Die Texturen der Karte sind in Gruppen geordnet, nach Namen aufgeführt.

- **Materialien:** eine einzige Bodenart, etwa `GRASS1`, `SAND1`, `SNOW3` oder `MOUNTAIN1`.
- **Übergänge:** zwei Materialien, die aneinandergrenzen, etwa `CLIFF1-SAND1` oder `GRASS1-SNOW4`. Male sie entlang der Grenze zwischen zwei Materialien, damit eines ins andere übergeht, statt an einer harten, eckigen Kante zu enden.

Die Gruppen gehören zu den Texturen, die die Karte verwendet, und können daher von Karte zu Karte anders sein.

## Die Texturliste <!-- #the-texture-list -->

Die Texturen der gewählten Gruppe, jede mit ihrer Nummer, dann ihrer Bilddatei und in Klammern ihrem Platz in diesem Bild. Klicke eine an, um mit ihr zu malen. Die Texturen eines Materials sind Varianten desselben Bodens; gemischt verbergen sie die Aufzeichnungen.

## Radius (m) <!-- #radius-m -->

Die Größe des Pinsels: 2,5 bis 60 Meter. Bei 2,5 m malt er ein einzelnes Feld.

## Zufällig drehen <!-- #random-turn -->

Dreht jedes Feld einzeln um zufällig viele Vierteldrehungen. Eine Fläche aus einer einzigen Textur sieht dann weniger nach einem Muster aus. Malst du noch einmal über dieselben Felder, behalten sie ihre Drehung.

## Drehung <!-- #turn -->

Wenn **Zufällig drehen** aus ist: die Vierteldrehungen, die jedes gemalte Feld bekommt, 0 bis 3 („1 x 90“ ist eine Vierteldrehung). Drehe Übergangsfelder, bis ihre Kanten zu den Nachbarn passen.

## x spiegeln und z spiegeln <!-- #flip-x-and-flip-z -->

Spiegeln die gemalten Felder von links nach rechts (**x spiegeln**) oder von oben nach unten (**z spiegeln**). Zusammen mit den Drehungen ergibt das jede Lage, die ein Übergangsfeld haben kann.

## Der Boden bestimmt, wer dort gehen kann <!-- #the-ground-decides-who-can-walk-there -->

Jede Texturgruppe gehört zu einer Geländeart, und die Geländeart bestimmt, wer darauf stehen darf. Landeinheiten können nicht auf Boden der Arten **Coastline** (Küstenlinie), **Desert Mountain** (Wüstenberg), **Desert Rock** (Wüstenfels), **Grass 'n' Water** (Gras und Wasser), **Mountains** (Berge), **River Bed** (Flussbett) oder **Water** (Wasser) stehen. Mit dem Malen gestaltest du also auch das Level:

- Ein Streifen aus Bergboden ist eine Mauer, die keine Armee überqueren kann;
- eine Lücke darin ist ein Pass, durch den eine Armee hindurchmuss.

Starte nach dem Malen [Prüfen](saving.md#check): Es sagt dir, wenn ein Spieler auf dem Landweg nicht erreichbar ist.

Auch für Bauernhöfe zählt der Boden: Ein Bauernhof ist fruchtbar, normal oder karg, je nachdem, auf welchem Boden er steht ([Rohstoffe](../../mechanics/resources.md#farms-and-the-ground)).

> wkbai: Der Editor malt, was du wählst. Er prüft nicht, ob benachbarte Felder zusammenpassen, also sieh dir die Grenzen aus der Nähe an.
