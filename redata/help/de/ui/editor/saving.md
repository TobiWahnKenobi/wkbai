---
title: Speichern, Testen und Teilen
order: 90
translation-of: 04e6e4562abe
---

# Speichern, Testen und Teilen <!-- #saving-testing-and-sharing -->

Mit den Schaltflächen unten im [Fenster des Karteneditors](index.md#the-map-editor-window) sicherst du deine Arbeit, testest sie und beginnst neue Karten. Sie sind in jedem Modus gleich.

## Karte speichern <!-- #save-map -->

Speichert die Karte unter dem **Namen der Karte** als eigene Karte, in wkbais eigenem [Kartenformat](map-format.md): ein Ordner, `My map.wkbai`, der die Karte und ihr Level enthält. „Gespeichert: Maps\My map.wkbai (unter Gefecht)“ bestätigt es.

- Die Karte, die du geöffnet hast, bleibt, wie sie war. Speicherst du noch einmal unter demselben Namen, wird dein früherer Stand aktualisiert.
- Der Ordner hält getrennt, was du von Hand geändert hast und womit die Karte begann: deine Höhenstriche, die gemalten Felder, die platzierten, bewegten oder entfernten Objekte und das Wasser. Werkzeuge für Kartenbauer, die die Karte aus ihren Regeln neu aufbauen, behalten deine Änderungen von Hand.
- Ein Name darf `\ / : * ? " < > |` nicht enthalten; sonst meldet der Editor „Kein gültiger Name“.
- Lässt sich die Karte nicht schreiben (die Festplatte ist voll, eine Datei lässt sich nicht ersetzen), meldet der Editor „Speichern fehlgeschlagen“ und den Grund, und die zuvor gespeicherte Karte bleibt, wie sie war. Teile, die sich nicht dazuschreiben ließen (die von Hand bearbeiteten Regionen, der Breitengrad, das Klima, die Gezeiten), stehen in Orange unter den Schaltflächen.
- Von da an steht die gespeicherte Karte in der Liste des [Karteneditors](../frontend/map-editor.md) und unter „Gefecht“.
- Um später weiter daran zu arbeiten: Hauptmenü, **Editoren**, **Karteneditor**, deine Karte, **Bearbeiten**.
- Das Originalspiel kann dieses Format nicht lesen. Wie du stattdessen die Dateien des Originals speicherst, steht unter [Im Originalformat speichern](#saving-in-the-original-format); wie du deine Karte im Original spielst, unter [Für das Original exportieren](#export-for-the-original).

## Speichern und spielen <!-- #save-and-play -->

Speichert und startet deine Karte dann als Einzelspielerspiel, damit du sie gleich ausprobieren kannst. In diesem Spiel ist der Editor aus. Um weiterzuarbeiten, geh zurück ins Hauptmenü und öffne deine Karte über die Liste des Karteneditors.

Willst du sie mit eigenen Einstellungen gegen KI-Generäle spielen, starte sie stattdessen über [Gefecht](../frontend/skirmish/index.md).

## Prüfen <!-- #check -->

Sucht nach Fehlern, die ein Spiel verderben, und führt sie in Orange unter den Schaltflächen auf:

- **„keine Startkamera“:** ein Spieler, dessen Sicht in der Ecke der Karte beginnen würde;
- **„keine Einheiten oder Gebäude“:** ein Spieler, der mit nichts beginnt;
- **„auf dem Landweg nicht erreichbar“:** ein Spieler, zu dessen Start ein Bauer vom Start des ersten Spielers aus nicht laufen kann. Wasser, Berge oder anderer Boden, den Landeinheiten nicht überqueren können, sind im Weg. Auf einer Inselkarte ist das so gewollt; sonst schaffe einen Weg.

Der neutrale Spieler und der Spieler der Barbaren sind ausgenommen. „Keine Probleme gefunden“ heißt, dass alles in Ordnung ist.

## Neue leere Karte <!-- #new-blank-map -->

Fragt zuerst nach und macht dann aus der offenen Karte eine leere derselben Größe:

- flacher Boden mit einer einzigen Textur: der im Modus [Texturen](textures.md) gewählten oder einfachem Gras, wenn keine gewählt ist;
- keine Seen;
- keine Objekte außer den Spielern. Ihre Startkameras und Rohstoffe bleiben.

Die Karte behält ihre Größe, ihren Himmel und ihre Texturen. **Karte leeren** führt es aus, **Abbrechen** nicht. „Rückgängig“ holt die alte Karte nicht zurück, aber die Datei, die du geöffnet hast, ist unverändert: Speichere die leere Karte unter einem neuen Namen.

## Neue Karte anderer Größe <!-- #new-map-of-another-size -->

Erstellt eine neue, leere Karte beliebiger Größe und öffnet sie im Editor.

1. Gib zuerst bei **Name der Karte** den Namen ein: Darunter wird die neue Karte gespeichert.
2. Klicke auf **Neue Karte anderer Größe ...**
3. Stelle **Breite (Felder zu 5 m)** und **Höhe (Felder zu 5 m)** ein: je 16 bis 1024 Felder (am Anfang die Größe der offenen Karte). 128 Felder sind 640 m.
4. Klicke auf **Erstellen**.

Die neue Karte ist wie eine [leere Karte](#new-blank-map): flach, eine Textur, keine Seen, nur die Spieler. Ihre Startkameras rücken in die neue Fläche, wenn sie außerhalb lagen. Das Spiel kehrt kurz ins Menü zurück und öffnet die neue Karte mit dem Editor. Die vorher offene Karte bleibt so, wie sie gespeichert wurde.

Die neue Karte wird zuerst im Format des Originals geschrieben (`<name>.lvl`). **Karte speichern** speichert sie dann als Kartenordner desselben Namens, und von da an zeigen die Listen nur noch den Ordner.

## Der richtige Name fürs Gefecht <!-- #name-it-for-skirmish -->

Die Gefechtslobby erkennt am Namen, wie viele Startpositionen eine Karte hat. Ein Name, der mit der Spielerzahl und dem Wort „Player“ beginnt, etwa **„2 Player Green Vale“**, bekommt so viele; jeder andere, etwa „Green Vale“, bekommt zwei.

Wo die Karte aufgeführt ist, hängt vom Namen ab, unter dem sie gespeichert wurde:

- **Mit dem Namen „2 Player Green Vale“** (als Kartenordner oder im [Originalformat](#saving-in-the-original-format)): Sie steht bei den Gefechtskarten als „Green Vale (2)“, und der [Spielerfilter](../frontend/skirmish/settings.md#players-filter) findet sie.
- **Unter jedem anderen Namen:** am Ende der Liste, unter ihrem eigenen Namen, nur mit dem Filter auf „Alle“.

Nimm die Spielerzahl, die deine Karte wirklich hat: die Spieler, die im Modus [Spieler](players.md) als **Human Player** aufgeführt sind. Es ist die Zahl, die deine Ausgangskarte hatte.

## Wohin die Dateien kommen <!-- #where-the-files-go -->

Alles kommt in deinen Benutzerordner, `%APPDATA%\wkbai\saved`, nie in den Ordner des Spiels:

| Datei | Was |
|---|---|
| `Maps\<name>.wkbai\` | Der Kartenordner: die Karte, ihr Level und ihr Wasser ([Kartenformat](map-format.md#whats-in-a-map-folder)) |
| `Regions\<name>.json` | Die Regionen der Zeitleiste (nur, wenn du sie bearbeitet hast) |

## Eine Karte teilen <!-- #sharing-a-map -->

Um deine Karte jemandem zu geben, der wkbai spielt, schicke den ganzen Ordner `<name>.wkbai` (und die Regionendatei, wenn es eine gibt). Er kommt nach `saved\Maps` in dessen Benutzerordner oder in den Ordner `Maps` einer Mod. Den Ordner `build` darin kannst du weglassen: wkbai erstellt ihn neu, wenn die Karte zum ersten Mal geladen wird.

Im Mehrspieler zählt ein Kartenordner wie ein Level zur Spiellogik: Jeder Spieler braucht dieselbe Kopie ([Mods im Mehrspieler](../../mechanics/mods.md#mods-in-multiplayer)).

## Im Originalformat speichern <!-- #saving-in-the-original-format -->

Mit `"editorSaveFormat": "original"` in `wkconfig.json` ([Einstellungen ohne Menü](../../options/config-file.md#editorsaveformat)) speichern **Karte speichern** und **Speichern und spielen** statt eines Kartenordners die Dateien des Originalspiels, wie es frühere Versionen von wkbai taten:

| Datei | Was |
|---|---|
| `Save_Games\<name>.lvl` | Das Level: Spieler, Objekte, Zonen, Aliase |
| `Maps\<name>\<name>.bcm` | Die Karte: Höhen, Felder, Seen, Himmel und die Minikarte |
| `Maps\<name>\<name>.wkbmap` | wkbais Zugaben: feine Höhen und Seen nach dem 63. (nur bei Bedarf) |
| `Maps\<name>\<name>.water` | Der Wasserentwurf (nur, wenn es einen gibt) |
| `Maps\Map_Textures\<name>.lttt` | Die Texturübersetzung der Karte, kopiert von der Ausgangskarte (wenn sie eine hat) |

„Gespeichert: My map.lvl (unter Gefecht)“ bestätigt es. Um eine solche Karte zu teilen, schicke diese Dateien; sie kommen in dieselben Ordner im Benutzerordner des anderen Spielers.

## Für das Original exportieren <!-- #export-for-the-original -->

Das Original *Warrior Kings: Battles* kann Karten aus wkbais Editor spielen, aber es liest nur Karten, die in Archiven in seinem eigenen Ordner verpackt sind, und seine Gefechtsliste zeigt nur seine eigenen Karten. **Für das Original exportieren ...** verpackt deine Karte dafür:

1. Klicke auf **Für das Original exportieren ...**
2. Wähle unter **Im Gefecht auch ersetzen**:
   - **Keines (nur über Spiel laden):** Du startest die Karte im Original über „Spiel laden“;
   - **eine der Gefechtskarten des Originals:** Deine Karte nimmt dann in der Gefechtsliste des Originals den Platz dieser Karte ein, unter deren Namen. Nimm eine mit derselben Spielerzahl wie deine.
3. Klicke auf **Exportieren**. Der Editor speichert zuerst deine Karte im Originalformat und schreibt dann zwei Dateien nach `saved\Export` in deinem Benutzerordner: `<name>.bcp` (die Karte) und `<name>.sav` (das Level).
4. Kopiere `<name>.bcp` in den Ordner des Originalspiels, neben dessen `data.bcp`, und `<name>.sav` in dessen Ordner `saved\Save_Games`.

Um eine ersetzte Gefechtskarte zurückzubekommen, entferne die `.bcp`-Datei aus dem Ordner des Originals.

**Was das Original sieht:** Höhen in ganzen Stufen (deine Hügel leicht abgerundet), die ersten 63 Seen und deinen Boden, deine Objekte, Spieler, Zonen und Aliase. Wasserentwürfe, Wasserfälle, Meeresregionen und Regionen der Zeitleiste kennt es nicht.
