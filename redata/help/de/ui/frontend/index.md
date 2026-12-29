---
title: Menüs
order: 20
translation-of: 1fc7ffee463d
---

# Menüs <!-- #menus -->

Zu den Menüs gehört alles, was du siehst, bevor ein Spiel beginnt und wenn du im Spiel Esc drückst. Sie verwenden die Bilder, Schriften und Klänge des Originalspiels und sind für heutige Breitbildschirme eingerichtet.

![Das Hauptmenü über dem ziehenden Abendhimmel](shot:frontend-main)

## Die Seiten <!-- #the-screens -->

| Seite | Wofür sie da ist | Hilfe dazu |
|---|---|---|
| Hauptmenü | Hier beginnt alles | [Hauptmenü](main.md) |
| Spiel laden | Spielstände und aufgezeichnete Spiele | [Spiel laden](load.md) |
| Kampagne | Deine Kingmaker-Kampagnen | [Kampagne](campaign.md) |
| Kampagnenkarte | Die Provinzen einer Kampagne | [Kampagnenkarte](campaign-map.md) |
| Gefecht | Ein Spiel gegen KI-Generäle auf einer beliebigen Karte | [Gefechtslobby](skirmish/index.md) |
| Mehrspieler | Spiele im Netzwerk hosten, ihnen beitreten oder sie suchen | [Mehrspieler](multiplayer/index.md) |
| Tutorial | Das interaktive Tutorial und vier Lektionen | [Tutorials](tutorial.md) |
| Optionen | Grafik, Steuerung, Ton und mehr | [Optionen](../../options/index.md) |
| Mods | Mods ein- und ausschalten und ihre Reihenfolge festlegen | [Mods](mods.md) |
| Karteneditor | Eine Karte öffnen, um sie zu ändern | [Karteneditor](map-editor.md) |
| KI-General-Editor | Eigene KI-Generäle erschaffen | [KI-General-Editor](general-editor.md) |
| Mitwirkende | Die Leute hinter dem Spiel und hinter wkbai | [Mitwirkende](credits.md) |
| Spielmenü | Anhalten, speichern, laden, neu starten, verlassen | [Spielmenü](ingame-menu.md) |
| Speichern unter | Im Spiel einen Spielstand benennen | [Speichern unter](save.md) |

## So funktionieren die Menüs <!-- #how-the-menus-work -->

- **Schaltflächen:** Ein Klick auf eine helle Schaltfläche führt sie aus. Eine graue lässt sich noch nicht benutzen; ihre Hilfeseite sagt, worauf sie wartet (dass eine Karte gewählt oder ein Name eingegeben wird und so weiter).
- **Listen:** Ein Klick wählt eine Zeile aus, ein Doppelklick wirkt wie die wichtigste Schaltfläche der Seite (Laden, Bearbeiten, Beitreten). Das Mausrad scrollt. Passen nicht alle Zeilen hinein, erscheint am rechten Rand eine Bildlaufleiste: Zieh sie oder klicke darüber oder darunter in die Leiste.
- **Textfelder:** Klicke in ein Feld, um darin zu schreiben; der blinkende Strich zeigt, in welchem Feld dein Text landet. Die Rücktaste löscht, die Eingabetaste bestätigt, wo die Seite etwas zum Bestätigen hat. Zeichen, die in Dateinamen nicht erlaubt sind (`\ / : * ? " < > |`), werden in Namensfeldern ignoriert.
- **Reiter:** Die Reihe von Reitern oben auf einer Seite wechselt zwischen ihren Teilen. Ein grauer Reiter ist noch nicht verfügbar.
- **Esc** geht eine Seite zurück (im Hauptmenü bewirkt es nichts). In den Optionen wirkt Esc wie „Abbrechen“.
- **Größe:** Die Menüs sind für ein Fenster von 1920 x 1080 gezeichnet und wachsen mit der Höhe des Fensters, sehen also bei jeder Auflösung gleich aus. Breite Fenster zeigen an den Seiten mehr vom Hintergrund.

## Fragen und Meldungen <!-- #questions-and-messages -->

- **Fragen:** Vor allem, was sich nicht rückgängig machen lässt (beenden, löschen, überschreiben, neu starten), fragt ein Fenster mit goldenem Rahmen **Ja** oder **Nein**. Esc zählt als „Nein“. Schließt du das Fenster von wkbai, wirst du genauso gefragt: im Hauptmenü mit der Frage von „Beenden“, im Spiel öffnet sich dazu das [Spielmenü](ingame-menu.md#exit-to-windows).
- **Meldungen:** Ein kurzer Hinweis wie „Spiel gespeichert“ erscheint für ein paar Sekunden unten auf dem Bildschirm und verschwindet von selbst.

## Hintergrund und Musik <!-- #the-background-and-music -->

- Der Abendhimmel und die Karte hinter der Armee ziehen langsam vorbei; auf der Kampagnenkarte ist es stattdessen das Meer.
- Läuft in den Menüs gerade keine Musik, beginnt eines der vier Titelstücke des Originals, zufällig ausgewählt. Der Schalter und die Lautstärke für Musik unter [Ton](../../options/sound.md) gelten auch hier.
- Vor dem ersten Menü läuft das Introvideo des Originals, wenn es im Spielordner liegt. Esc, die Leertaste, die Eingabetaste oder ein Klick überspringt es.

> wkbai: Das Originalspiel kennt weder die Seiten für Mods, Karteneditor und Aufzeichnungen noch den Reiter „Jahreszeiten & Wetter“; sie stammen von wkbai. Auch die Optionen sind wkbais eigene, mit weit mehr Einstellungen als im Original.

## Für Modder <!-- #for-modders -->

Eine Mod kann eigene Seiten und Einträge im Hauptmenü hinzufügen: Skripte im Ordner `Lua\FrontEnd` einer Mod laufen nach den Menüs des Spiels und erreichen sie über die Tabelle `UI` (`UI.Screens`, `UI.push`, `MainMenuItems`).
