---
title: Wasser
order: 30
translation-of: dc06514a59af
---

# Wasser <!-- #water -->

Der Modus **Wasser** bringt Wasser auf die Karte und legt fest, welche Art von Wasser es ist. Seine ersten beiden Werkzeuge machen das Wasser selbst: Seen und Meere. Die anderen drei ändern nur, wie das Wasser aussieht und sich bewegt: fließende Flüsse, die Wellen der Meere und Wasserfälle.

![Der Modus „Wasser“ mit einem Wasserlauf und zwei Meeresregionen, über die Karte gezeichnet](shot:editor-water)

## Wie Wasser funktioniert <!-- #how-water-works -->

Das Wasser einer Karte kommt aus **Seepunkten**. Von jedem Punkt breitet sich das Wasser über alle Felder ringsum aus, die tiefer liegen als sein Wasserspiegel, so weit der Boden tiefer bleibt. Also:

- **Mach zuerst die Mulde.** Senke den Boden im Modus [Gelände](terrain.md) ab, dann füge in der Mulde einen See hinzu. Auf flachem Boden überflutet schon 1 m Wasser ein großes Gebiet.
- **Ein Meer** ist ein Seepunkt auf Meereshöhe in tiefem Land, das zum Kartenrand hin offen ist.
- **Das Wasser folgt dem Boden.** Nach jedem Höhenstrich füllen sich die Seen neu. Grabe von einem See aus einen Kanal, und das Wasser läuft hinein, solange der Kanal tiefer liegt als das Wasser.
- **Wasser versperrt Landeinheiten den Weg.** Sie gehen darum herum; nur Schiffe fahren darauf ([Schiffe](../../mechanics/naval.md)).

## See hinzufügen <!-- #add-a-lake -->

Klicke auf den Boden: Dort entsteht ein Seepunkt, dessen Wasserspiegel die Bodenhöhe an der Klickstelle plus die **Tiefe** ist. Das Wasser füllt ringsum alles, was tiefer liegt.

## Tiefe (m) <!-- #depth-m -->

Wie hoch das Wasser über dem angeklickten Boden steht: 0,5 bis 30 Meter (am Anfang 3). Unter dem Werkzeug zählt der Editor die Seen der Karte.

## See entfernen <!-- #remove-a-lake -->

Klicke auf Wasser: Der See, aus dem es stammt, verschwindet, und sein Wasser läuft ab. Wo zwei Seen mit gleichem Wasserspiegel zusammentreffen, entfernt ein zweiter Klick den anderen. Ein Klick auf trockenen Boden meldet „Hier ist kein Wasser“.

## Oberfläche <!-- #surface -->

Ein Pinsel, der festlegt, was das Wasser darunter ist. Halte die linke Maustaste und male; er ändert nur Wasserfelder, nie Land.

- **Automatisch:** wkbai entscheidet nach der Form des Wassers, wie auf Karten ohne Entwurf.
- **Fluss:** fließendes Wasser, das wie ein Fluss aussieht.
- **See:** ruhiges Wasser mit kleinen Wellen.
- **Meer:** die Wellen einer Meeresregion. Wähle die Region unter **Meeresregion** (siehe [Meeresregionen](#sea-regions-wind)).
- **Radius (m):** die Größe des Pinsels, 2,5 bis 100 Meter.

Gemalte Felder erscheinen farbig über der Karte: Flüsse hellblau, Seen grün, Meere in der Farbe ihrer Region.

## Wasserläufe <!-- #waterways -->

Ein Wasserlauf ist der Verlauf eines Flusses von der Quelle bis zur Mündung. Das Wasser innerhalb seiner Breite strömt an ihm entlang.

1. Klicke auf **Neuer Wasserlauf**.
2. Klicke auf den Boden an der Quelle des Flusses, dann auf Punkte entlang seines Verlaufs, zuletzt auf seine Mündung. Jeder Klick fügt einen Punkt hinzu.
3. Ein Rechtsklick entfernt den letzten Punkt.
4. Stelle seine **Breite (m)** ein (2,5 bis 100).

Die Liste zeigt die Wasserläufe der Karte und ihre Punkte. Klicke einen an, um ihm Punkte hinzuzufügen, seine Breite zu ändern oder ihn mit **Wasserlauf löschen** zu entfernen. Über der Karte sind Wasserläufe als Linien mit Pfeilen in Fließrichtung gezeichnet; der gewählte ist weiß.

Ein Wasserlauf lenkt nur Wasser, das schon da ist. Um den Fluss selbst zu machen, grabe sein Bett tiefer als den Wasserspiegel eines Sees oder male Flusstexturen.

## Geschwindigkeit der Wasserläufe <!-- #waterway-speeds -->

Ist die [Flussströmung](../../mechanics/water-and-currents.md) an, schiebt und verletzt ein Fluss die Einheiten darin. Ohne eigene Geschwindigkeit fließt das Wasser eines Wasserlaufs so schnell, wie wkbai es aus dem Land ermittelt. Ein Kartenbauer kann einem Wasserlauf eine Geschwindigkeit in Metern pro Sekunde geben: Unter 0,5 m/s gilt er als langsam, unter 1,2 m/s als normal, darüber als schnell. Ein Wasserlauf kann auch für jeden seiner Punkte eine Geschwindigkeit haben (`speeds`), etwa für einen trägen Fluss in der Ebene, der durch eine Schlucht schießt; eine 0 darin übernimmt die Geschwindigkeit des Wasserlaufs selbst. Regen und Hochwasser machen ihn schneller, wie jeden Fluss.

Die Geschwindigkeit ist auch zu sehen: Die Wellen und der Schaum des Wassers bewegen sich so schnell, wie der Fluss fließt, und ab 2 m/s erscheint er eng und zerrissen, als Stromschnellen. Ein Wasserlauf ohne Geschwindigkeit sieht aus wie bisher.

Der Editor hat dafür noch kein Feld. Trage sie in die Datei `water.json` des Kartenordners ein ([wkbais Kartenformat](map-format.md#whats-in-a-map-folder)): `"speed": 1.5` neben `"points"` und `"width"` des Wasserlaufs, oder `"speeds": [0.5, 0.5, 3.5, 1.8]`, eine für jeden Punkt. **Karte speichern** im Editor behält sie bei.

## Wasserfälle <!-- #waterfalls -->

1. Klicke auf ein Ende der Kante, über die das Wasser stürzt, dann auf das andere. Die Kante folgt den Feldrändern entlang dieser Linie.
2. Das Wasser fällt zur tieferen Seite: aus dem Wasser darüber oder, wenn dort keines ist, aus einer Quelle, in das Wasser darunter oder auf den Boden am Fuß des Hangs.
3. Ein Rechtsklick nahe einem Wasserfall entfernt ihn.

Platzierte Wasserfälle sind als orange Linien über die Karte gezeichnet.

**Auch die Wasserfälle der Karte:** am Anfang an. wkbai findet Wasserfälle selbst, wo ein Teich hinter einem niedrigen Grat am Rand einer Klippe liegt und der Boden steil zu tieferem Wasser abfällt. Schalte es aus, um nur die zu behalten, die du platziert hast.

Wasserfälle siehst du nur, wenn die Grafikeinstellung [Wasserfälle](help:option/waterfalls) höher als „Aus“ steht.

## Meeresregionen (Wind) <!-- #sea-regions-wind -->

Jede Meeresregion hat ihren eigenen Wind und damit ihre eigenen Wellen. Eine Karte kann bis zu 8 haben. Jede Zeile zeigt:

- **ihre Farbe,** in der ihr gemaltes Meer über der Karte erscheint;
- **ihren Namen;**
- **ihren Wind:** die Richtung, in die ihre Wellen laufen, in Grad (0 läuft nach Osten, 90 nach Süden). Ein Pfeil über ihrem Meer zeigt sie an;
- **ihre Wellen:** deren Höhe, von x0 (ruhig) bis x3;
- **x:** entfernt die Region. Ihr Meer geht an die erste Region zurück. Die erste Region lässt sich nicht entfernen.

**Region hinzufügen** fügt eine hinzu und wählt sie für den Pinsel **Oberfläche** aus. Male das Meer einer Region mit **Oberfläche** und **Meer**. Wo zwei Regionen aneinandergrenzen, gehen ihre Wellen ineinander über. Die erste Region gibt auch den Wind der Meere vor, die auf „Automatisch“ stehen, und den der Seen.

In einem Spiel mit dem [Wind](../frontend/skirmish/wind.md) aus der Lobby laufen die Wellen stattdessen mit dem Wind des Spiels, und seine Stärke und das offene Wasser auf der Windseite bestimmen ihre Höhe und Länge; die Regionen halten weiterhin auseinander, wie weit der Wind über offenes Wasser weht, und jede hat ihre eigenen [Gezeiten](tides.md).

## Wasserentwurf speichern <!-- #save-water-design -->

Schreibt den Entwurf (Oberfläche, Wasserläufe, Wasserfälle und Meeresregionen) für die gerade offene Karte als `Maps\<map>\<map>.water` in deinen Benutzerordner (er steht unter der Schaltfläche). Das geht auch für die Karten des Spiels, ohne sie zu ändern. **Karte speichern** schreibt den Entwurf ebenfalls, unter dem neuen Namen deiner Karte ([Speichern](saving.md#save-map)).

## Entwurf verwerfen <!-- #clear-design -->

Entfernt den ganzen Entwurf: Oberfläche, Wasserläufe, Wasserfälle und Regionen. Seen bleiben. Speichere danach, um auch die Datei zu entfernen. „Rückgängig“ holt den Entwurf zurück.

## Jahreszeiten verändern das Wasser <!-- #seasons-change-the-water -->

Mit Jahreszeiten lebt das Wasser, das du entwirfst, mit dem Jahr: Hochwasser lässt Flüsse und Wasserfälle anschwellen, Dürren trocknen sie aus, und im Winter gefrieren sie, sodass Einheiten auf dem Eis gehen können. In einer Dürre schrumpft ein Fluss zu einem ein oder zwei Meter breiten Rinnsal in der Mitte seines Betts, ein breiter Fluss auf etwa ein Drittel seiner Breite; das Rinnsal eines Bachs mit Gefälle läuft ohne Lücke weiter bis zur Kante seines Wasserfalls oder zu dem See, in den er mündet. Sein Wasserfall wird in einer Trockenphase zu ein paar schwachen Fäden; in einer schweren Dürre läuft nur noch das Rinnsal den Fels hinab. Flussmündungen nahe dem Meer bleiben voll. Siehe [Jahreszeiten und Wetter](../../mechanics/seasons-weather.md).

> wkbai: Das Originalspiel kennt keine Wasserentwürfe, Wasserfälle oder Meeresregionen. Es liest die Seen einer Karte, aber nur die ersten 63.
