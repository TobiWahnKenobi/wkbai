---
title: Der Karteneditor
order: 30
translation-of: 9c2cbe50b3c4
---

# Der Karteneditor <!-- #the-map-editor -->

Mit wkbais Karteneditor änderst du eine Karte, während sie im Spiel offen ist: ihre Hügel und Täler, ihren Boden, ihr Wasser, ihre Objekte und ihre Spieler. Das Ergebnis speicherst du als neue, eigene Karte, die du dann im Gefecht spielen kannst.

![Das Fenster des Karteneditors neben der Karte, im Modus „Gelände“](shot:editor-terrain)

- **Neu hier?** [Eine Gefechtskarte bauen](make-a-map.md) führt dich von Anfang bis Ende hindurch.
- **Die Modi:** [Gelände](terrain.md), [Texturen](textures.md), [Wasser](water.md), [Objekte](objects.md), [Spieler](players.md), [Zonen](zones.md), [Skripte](scripts.md) und [Regionen](regions.md).
- **Behalten:** [Speichern, Testen und Teilen](saving.md) sowie [wkbais Kartenformat](map-format.md) für Kartenbauer.

## Öffnen und schließen <!-- #opening-and-closing-it -->

1. Klicke im Hauptmenü auf **Editoren**, dann auf **Karteneditor**.
2. Wähle eine Karte aus der [Kartenliste](../frontend/map-editor.md) und klicke auf **Bearbeiten** (oder doppelklicke auf die Karte).

Die Karte öffnet sich pausiert, mit dem Fenster des Editors links. Deine Änderungen wirken sofort im laufenden Spiel; auf die Festplatte kommt nichts, bis du [speicherst](saving.md#save-map).

- **F8** ([`mapEditor`](help:key/mapEditor)) blendet das Fenster des Editors aus und wieder ein. Auch das Kreuz in der Titelleiste blendet es aus.
- F8 geht nur bei einer so geöffneten Karte, im Einzelspieler. In einem normalen Spiel, einem Gefecht, im Mehrspieler oder in einer Aufzeichnung bewirkt die Taste nichts.
- Zum Verlassen nimm wie in jedem Spiel das Spielmenü (Esc). Was du nicht gespeichert hast, ist verloren.

Solange der Editor an ist:

- **Kein Kriegsnebel:** Du siehst die ganze Karte.
- **Keine Kartenerweiterung:** Das Land jenseits des Kartenrands wird nicht gezeichnet, damit du siehst, wo die Karte wirklich endet.
- **Die Entwicklerwerkzeuge gehen:** das [Serverfenster (Strg+F1), der Debugger (F2) und das Umgebungsfenster (F9)](../../controls/developer-tools.md), wie im Cheat-Modus.

## Das Fenster des Karteneditors <!-- #the-map-editor-window -->

Das Fenster heißt **Karteneditor (F8)**. Du kannst es verschieben und seine Größe ändern. Von oben nach unten:

1. **Die Modi:** eine Reihe von Schaltflächen, mit denen du wählst, woran du arbeitest (unten).
2. **Der Bereich des Modus:** seine Werkzeuge und Einstellungen. Jeder Modus hat eine eigene Seite.
3. **Der gemeinsame Teil:** [Sonne und Breitengrad](latitude.md), [Klima](climate.md), [Gezeiten](tides.md), der Name der Karte, Rückgängig und Wiederholen, Speichern und die Schaltflächen für die ganze Karte. Siehe [Name der Karte](#map-name), [Rückgängig und Wiederholen](#undo-and-redo) und [Speichern](saving.md).
4. **Meldungen:** was die letzte Aktion bewirkt hat, und die Ergebnisse von **Prüfen** (unten).

## Die Modi <!-- #the-modes -->

| Modus | Woran du arbeitest | Seite |
|---|---|---|
| **Gelände** | Die Höhen: den Boden anheben, absenken, glätten und einebnen | [Gelände](terrain.md) |
| **Texturen** | Die Bilder des Bodens, Feld für Feld (Gras, Fels, Sand, Schnee ...) | [Texturen](textures.md) |
| **Wasser** | Seen und Meere und wie das Wasser aussieht und fließt | [Wasser](water.md) |
| **Objekte** | Gebäude, Einheiten, Bäume, Vorkommen, Requisiten und Markierungen: platzieren, bewegen, drehen, entfernen, bearbeiten | [Objekte](objects.md) |
| **Spieler** | Startrohstoffe und Diplomatie jedes Spielers | [Spieler](players.md) |
| **Zonen** | Gebiete aus Feldern, die die Skripte einer Mission abfragen können | [Zonen](zones.md) |
| **Skripte** | Die Spieldaten-Datei des Levels und ihre Aliase | [Skripte](scripts.md) |
| **Regionen** | Die benannten Gebiete, die die Zeitleiste (F7) verwendet | [Regionen](regions.md) |

## Maus und Tasten <!-- #mouse-and-keys -->

Die Kamera bewegt sich wie im Spiel: siehe [die Kamera](../../controls/camera.md).

| Was | Wie | Wo |
|---|---|---|
| Einen Pinsel benutzen (Höhen, Texturen, Wasseroberfläche, Zonen, Regionen malen) | Linke Maustaste auf dem Boden halten und bewegen | Gelände, Texturen, Wasser (Oberfläche), Zonen, Regionen |
| Einen See, ein Objekt, einen Punkt eines Wasserlaufs, das Ende eines Wasserfalls setzen | Linksklick auf den Boden | Wasser, Objekte |
| Den letzten Punkt des Wasserlaufs entfernen; den nächsten Wasserfall entfernen | Rechtsklick | Wasser |
| Auswählen | Klicken oder einen Rahmen ziehen, wie im Spiel | Objekte (Auswählen, bewegen, drehen), Skripte |
| Die Auswahl bewegen | **G**, dann Linksklick zum Absetzen, Rechtsklick zum Zurückstellen | Objekte |
| Die Auswahl um 15° drehen | **R**; **Umschalt+R** dreht zurück | Objekte |
| Die Auswahl entfernen | **Entf** | Jeder Modus |
| Rückgängig | **Strg+Z** | Jeder Modus |
| Wiederholen | **Strg+Y** oder **Strg+Umschalt+Z** | Jeder Modus |
| Den Editor zeigen oder ausblenden | **F8** | Jeder Modus |

Solange die Maus über dem Fenster des Editors ist, erreichen Klicks und Pinsel die Karte nicht. Tasten wirken nicht, während du in ein Textfeld tippst. Du kannst diese Tasten ändern: siehe [die Tastenliste](../../controls/keys.md#map-editor-f8) und [die Tasten ändern](../../controls/keys.md#changing-the-keys).

## Name der Karte <!-- #map-name -->

**Name der Karte** ist der Name, unter dem deine Karte gespeichert wird (am Anfang „My map“). So heißt sie auch in der Liste des [Karteneditors](../frontend/map-editor.md) und unter „Gefecht“.

- Ein Name darf `\ / : * ? " < > |` nicht enthalten.
- Ein Name der Form **„4 Player Green Vale“** gibt deiner Karte in der Lobby vier Startpositionen. Siehe [Der richtige Name fürs Gefecht](saving.md#name-it-for-skirmish).

## Rückgängig und Wiederholen <!-- #undo-and-redo -->

**Rückgängig (Strg+Z)** nimmt deine letzte Änderung zurück, **Wiederholen (Strg+Y)** macht sie erneut. Daneben zählt „3 / 1 Schritte“ die Schritte, die du zurücknehmen und wiederholen kannst.

- **Gemerkt:** die letzten 30 Schritte in jede Richtung. Eine neue Änderung nach einem Rückgängig löscht die Schritte zum Wiederholen.
- **Was ein Schritt ist:** ein Pinselstrich (vom Drücken der Maustaste bis zum Loslassen), ein hinzugefügter oder entfernter See, platzierte, entfernte, bewegte oder gedrehte Objekte, eine Änderung an Name, Besitzer oder Eigenschaften eines Objekts, eine Änderung an einem Alias, eine Änderung am Wasserentwurf, eine Änderung an den Regionen.
- **Nicht rückgängig zu machen:** Rohstoffe und Diplomatie im Modus „Spieler“ und Änderungen an Zonen. [Neue leere Karte](saving.md#new-blank-map) und [Neue Karte anderer Größe](saving.md#new-map-of-another-size) löschen alle Schritte.
- **Ein entferntes Objekt, das du mit „Rückgängig“ zurückholst,** hat wieder seinen Typ, seinen Besitzer, seinen Platz und seine Blickrichtung, aber nicht seine Eigenschaften und Befehle.

## Meldungen <!-- #messages -->

Unter den Schaltflächen sagt der Editor, was die letzte Aktion bewirkt hat: „See hinzugefügt“, „Platziert: Manor“, „Gespeichert: Maps\My map.wkbai (unter Gefecht)“, oder was schiefging („Kein gültiger Name“, „Wähle zuerst Objekte aus“). Die Ergebnisse von **Prüfen** stehen darüber in Orange. Siehe [Prüfen](saving.md#check).

## Grenzen <!-- #limits -->

- **Nur im Einzelspieler,** auf einer Karte, die über die Liste des Karteneditors geöffnet wurde.
- **Spieler:** Du kannst keine Spieler hinzufügen oder entfernen. Eine Karte behält die Spieler der Karte, mit der du begonnen hast. Wähle eine mit der gewünschten Spielerzahl.
- **Startkameras:** Die Startkamera eines Spielers (wo seine Sicht beginnt) kannst du nicht verschieben. Siehe [Startpositionen](make-a-map.md#7-set-up-the-start-positions).
- **Größe:** 16 bis 1024 Felder je Seite, jedes Feld 5 m ([Neue Karte anderer Größe](saving.md#new-map-of-another-size)).
- **Seen:** bis zu 1024; das Originalspiel sieht die ersten 63.
- **Höhen:** 256 ganze Stufen; feinere Höhen nur in wkbai ([Feine Höhen](terrain.md#fine-heights)).
- **Nicht im Editor:** die Befehle einer Einheit und die Auslöser einer Mission. Auslöser stehen in der Spieldaten-Datei des Levels ([Skripte](scripts.md)).

> wkbai: Das Originalspiel hat keinen Karteneditor im Spiel. Karten aus wkbais Editor werden in den Dateiformaten des Originals geschrieben, und [Für das Original exportieren](saving.md#export-for-the-original) packt sie so, dass das Original sie laden kann.
