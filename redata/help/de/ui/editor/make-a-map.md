---
title: Eine Gefechtskarte bauen
order: 5
translation-of: 90d8be1924fd
---

# Eine Gefechtskarte bauen <!-- #make-a-skirmish-map -->

Diese Anleitung führt dich von einer leeren Karte zu einer, die du im Gefecht gegen KI-Generäle spielen kannst. Speichere oft: **Karte speichern** ändert nie die Karte, mit der du begonnen hast.

## 1. Eine Ausgangskarte wählen <!-- #1-choose-a-map-to-start-from -->

Der Editor kann keine Spieler hinzufügen oder entfernen, deine Karte hat also die Spieler der Karte, mit der du beginnst. Wähle eine mit der gewünschten Spielerzahl.

1. Klicke im Hauptmenü auf **Editoren**, dann auf **Karteneditor**.
2. Wähle eine Karte. Die Zahl in Klammern ist ihre Spielerzahl: „Vier Gipfel (2)“ hat zwei.
3. Klicke auf **Bearbeiten**. Die Karte öffnet sich pausiert, mit dem Fenster **Karteneditor (F8)** links.

## 2. Der Karte einen Namen geben <!-- #2-name-your-map -->

Gib unten im Fenster bei **Name der Karte** einen Namen ein. Beginne ihn mit der Spielerzahl und dem Wort „Player“, zum Beispiel **2 Player Green Vale**. Im Gefecht hat sie dann zwei Startpositionen ([warum](saving.md#name-it-for-skirmish)).

## 3. Das Land leeren <!-- #3-clear-the-land -->

Du kannst auf der Karte weiterbauen, wie sie ist, oder mit leerem Boden beginnen:

- **Gleiche Größe:** Klicke auf **Neue leere Karte ...**, dann auf **Karte leeren**. Der Boden wird flach und kahl, und alle Objekte außer den Spielern verschwinden.
- **Andere Größe:** Klicke auf **Neue Karte anderer Größe ...**, stelle **Breite** und **Höhe** in Feldern ein (128 Felder sind 640 m), dann auf **Erstellen**. Die neue Karte öffnet sich im Editor.

Die Startkameras der Spieler, wo ihre Sicht beginnt, bleiben, wo sie sind. Merke dir vor dem Leeren, wo die Stadt jedes Spielers steht, damit du die neuen Städte an denselben Stellen bauen kannst (siehe [Schritt 7](#7-set-up-the-start-positions)).

## 4. Das Land formen <!-- #4-shape-the-land -->

Klicke auf **Gelände**.

1. Wähle **Anheben**, stelle **Radius (m)** auf etwa 40 und **Stärke** auf etwa 20.
2. Halte die linke Maustaste und bewege die Maus über den Boden, um Hügel zu formen. Lass los und setze neu an: Jeder Strich ist ein Schritt beim Rückgängigmachen (**Strg+Z**).
3. Nimm **Absenken** für Täler und für die Mulden, die sich mit Seen füllen sollen.
4. Nimm **Glätten**, um die Hügel abzurunden, und **Einebnen** für ebenen Boden, wo Städte stehen sollen. „Einebnen“ behält die Höhe bei, bei der dein Strich begann.

Lass jedes Startgebiet weit und eben: Eine Stadt braucht Platz. Halte Hänge sanft, wo Armeen durchziehen sollen. Siehe [Gelände](terrain.md).

## 5. Wasser hinzufügen <!-- #5-add-water -->

Klicke auf **Wasser**, dann auf **See hinzufügen**.

1. Stelle **Tiefe (m)** ein: 2 oder 3 m ergeben einen Teich, mehr einen tiefen See.
2. Klicke auf den Grund einer Mulde. Das Wasser füllt sie bis zu dieser Höhe über dem Boden dort.
3. Zu viel Wasser? **Strg+Z**, dann klicke weiter oben oder mit weniger Tiefe. Auf flachem Boden breitet sich schon 1 m Wasser weit aus.
4. **See entfernen** und ein Klick auf Wasser nimmt einen See weg.

Fließende Flüsse, Meereswellen und Wasserfälle findest du unter [Wasser](water.md).

## 6. Den Boden bemalen <!-- #6-paint-the-ground -->

Klicke auf **Texturen**.

1. Wähle eine **Gruppe** (zum Beispiel eine Grasgruppe) und eine Textur in der Liste.
2. Setze ein Häkchen bei **Zufällig drehen**, damit sich die Felder nicht zu einem Muster wiederholen.
3. Halte die linke Maustaste und male. **Radius (m)** bestimmt die Größe des Pinsels.
4. Male Fels oder Berg auf steile Hänge, Sand an Ufer und entlang jeder Grenze eine Übergangsgruppe (zwei Namen, verbunden mit „-“).

Berg- und Wasserboden versperrt Landeinheiten den Weg: Nutze ihn für Barrieren und Pässe. Siehe [Texturen](textures.md).

## 7. Die Startpositionen einrichten <!-- #7-set-up-the-start-positions -->

Eine Startposition ist ein Spieler der Art **Human Player** (menschlicher Spieler) mit einer Stadt für den Anfang. Jeder braucht mindestens einen Gutshof und ein paar Bauern.

1. Klicke auf **Objekte**, dann auf **Platzieren**.
2. **Klasse:** Gebäude. **Spieler:** der erste Spieler („1027 Human Player“, die Nummern können abweichen). **Filter:** Tippe „manor“. Klicke in der Liste auf **Manor** (Gutshof).
3. Klicke auf den Boden, wo die Stadt dieses Spielers stehen soll.
4. **Klasse:** Figuren, **Filter:** „peasant“, klicke auf **Peasant** (Bauer), dann ein paarmal neben den Gutshof: jeder Klick ein Bauer.
5. Wiederhole das für jeden „Human Player“ mit denselben Gebäuden und Einheiten, damit der Start gerecht ist.

**Die Startkameras:** Der Editor kann die Startkamera eines Spielers, also den Ort, an dem seine Sicht beginnt, nicht verschieben. Sie bleibt, wo sie auf der Ausgangskarte war (auf einer neuen Karte anderer Größe rückt sie ins Innere, wenn sie außerhalb lag). Baue die Stadt jedes Spielers deshalb dort, wo seine Stadt auf der Ausgangskarte stand. Zum Prüfen nimm **Speichern und spielen**: Deine Sicht beginnt an der Kamera des ersten Spielers.

Um ein platziertes Gebäude oder eine Einheit zu bewegen, wähle **Auswählen, bewegen, drehen**, klicke das Objekt an, drücke **G**, bewege die Maus und klicke. Auswählen kannst du nur, was deinem eigenen Spieler gehört, außer du schaltest den **Entwicklermodus** ein ([Objekte](objects.md#select-move-turn)).

## 8. Bäume, Stein und Gold hinzufügen <!-- #8-add-trees-stone-and-gold -->

Weiter unter **Objekte** und **Platzieren**:

1. **Klasse:** Vorkommen (Bäume ...).
2. **Filter:** „tree“ für Bäume, „stone“ für Steinvorkommen, „gold“ für Gold.
3. Klicke für jedes einzelne auf den Boden. Ein Wald besteht aus vielen Bäumen dicht beieinander.
4. Gib jedem Start dasselbe: einen Wald in der Nähe und Stein und Gold wenige Schritte entfernt.

Als Besitzer (**Spieler**) nimm denselben, den die Ausgangskarte für ihre Bäume hatte ([Objekte](objects.md#player)).

Beachte: Im Gefecht ersetzt die Einstellung **Zufällige Rohstoffe** („Mittel“, wenn du sie nicht änderst) die Stein- und Goldvorkommen der Karte durch neue. Stelle sie auf „Aus“, um mit deinen zu spielen ([Reiter „Einstellungen“](../frontend/skirmish/settings.md#randomise-resource)).

## 9. Die Spieler einstellen <!-- #9-set-the-players -->

Klicke auf **Spieler**. Stelle für jeden Spieler ein, mit wie viel **Nahrung**, **Material**, **Gold** und **Stein** er beginnt und ob er zu jedem anderen Spieler **Verbündet**, **Neutral** oder **Feind** ist. In einem Gefecht gelten stattdessen die Einstellungen und Teams der Lobby, deshalb reichen die Voreinstellungen für die meisten Karten. Siehe [Spieler](players.md).

## 10. Prüfen und speichern <!-- #10-check-and-save -->

1. Klicke auf **Prüfen**. Behebe, was in Orange aufgeführt wird: einen Spieler ohne Einheiten oder Gebäude oder einen Start, der auf dem Landweg nicht erreichbar ist. „Keine Probleme gefunden“ heißt, dass alles in Ordnung ist.
2. Klicke auf **Karte speichern**. Die Meldung lautet „Gespeichert: Maps\2 Player Green Vale.wkbai (unter Gefecht)“.
3. Klicke auf **Speichern und spielen**, um sie gleich auszuprobieren.

## 11. Im Gefecht spielen <!-- #11-play-it-in-skirmish -->

1. Verlasse das Spiel und kehre ins Hauptmenü zurück.
2. Klicke auf **Gefecht**. Steht der Spielerfilter auf **Alle**, findest du deine Karte am Ende der Kartenliste als „2 Player Green Vale“.
3. Wähle sie, stelle Spieler und Einstellungen ein und klicke auf **Starten**.

Um sie wieder zu ändern: Hauptmenü, **Editoren**, **Karteneditor**, deine Karte, **Bearbeiten**. Speichere unter demselben Namen, um sie zu aktualisieren.

## 12. Teilen <!-- #12-share-it -->

- **Mit wkbai-Spielern:** Schicke ihnen den Ordner deiner Karte, `2 Player Green Vale.wkbai` ([eine Karte teilen](saving.md#sharing-a-map)).
- **Mit Spielern des Originalspiels:** Nimm [Für das Original exportieren](saving.md#export-for-the-original).
