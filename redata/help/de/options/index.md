---
title: Optionen
order: 30
translation-of: 67ac7608e9a7
---

# Optionen <!-- #options -->

Die Einstellungen von wkbai: Grafik, Steuerung und Tasten, Oberfläche, Ton, Anzeige, Online-Spiel und Agentensteuerung. Jede Einstellung hat auf diesen Seiten ihren eigenen Eintrag: was sie tut, ihren Bereich, ihren Standardwert und bei der Grafik, was sie kostet.

![Der Optionenbildschirm, Grafik > Sicht und Nebel](shot:options-view)

> wkbai: Die anderen Fenster von wkbai (Statistik, Zeitleiste, die Fenster des Karteneditors, das Umgebungsfenster und die Entwicklerfenster) sind in den Farben von Warrior Kings gehalten: dunkelbraune Fenster, bronzene Titelleisten, Reiter und Schaltflächen, goldene Häkchen und Regler und Text in Pergamentfarbe.

## Die Optionen öffnen <!-- #opening-the-options -->

- **Im Hauptmenü:** Optionen.
- **Im Spiel:** Esc, dann Optionen, oder jederzeit **F10** (die Taste [`openOptions`](help:key/openOptions) lässt sich ändern). Das Spiel bleibt dahinter offen, und die meisten Änderungen siehst du sofort.

## Die Reiter <!-- #the-tabs -->

Die obere Reihe der Reiter enthält die Gruppen; Grafik, Steuerung und Ton haben eine zweite Reihe mit ihren Seiten.

| Reiter | Seiten |
|---|---|
| **Grafik** | [Qualität](graphics/quality.md), [Sicht und Nebel](graphics/view-fog.md), [Himmel und Wetter](graphics/sky-weather.md), [Schatten und Licht](graphics/shadows-light.md), [Wasser](graphics/water.md), [Gelände und Gras](graphics/terrain-grass.md), [Modelle](graphics/models.md), [Bild](graphics/picture.md), [Kantenglättung](graphics/anti-aliasing.md), [Effekte](graphics/effects.md) |
| **Steuerung** | [Tastatur](controls/keyboard.md), [Maus](controls/mouse.md), [Kamera](controls/camera.md) |
| **Oberfläche** | [Oberfläche](interface.md) |
| **Ton** | [Allgemein](sound.md), [Umgebung](ambience.md) |
| **System** | [System](system.md) |
| **Online** | [Online](online.md) |
| **Agentensteuerung** | [Agentensteuerung](agent-control.md) |

Jede Gruppe merkt sich, welche Seite du darin offen hattest. Einige Einstellungen haben gar keinen Platz in den Menüs; sie stehen unter [Einstellungen ohne Menü](config-file.md).

## Die Arten von Einstellungen <!-- #the-kinds-of-setting -->

- **An / Aus:** eine Schaltfläche, die die Einstellung umschaltet.
- **Auswahl:** eine Schaltfläche mit der aktuellen Wahl; jeder Klick nimmt die nächste, und nach der letzten kommt wieder die erste.
- **Regler:** Zieh den Knopf; der Wert steht dahinter.
- **Text:** ein Feld zum Hineinschreiben; ist es leer, steht dort ein grauer Hinweis, und es gilt der Standard.
- **Ausgegraut:** eine Einstellung, die mit den anderen in ihrem jetzigen Stand nichts bewirkt (ihr Eintrag sagt, was sie braucht).
- **(nach einem Neustart):** Die Einstellung wird mit OK gespeichert, gilt aber erst, wenn wkbai das nächste Mal startet.
- **Mehr, als hineinpasst:** eine Bildlaufleiste am rechten Rand der Seite: Zieh sie, klicke in die Leiste, um dorthin zu springen, oder nimm das Mausrad.

## OK und Abbrechen <!-- #ok-and-cancel -->

- **OK** speichert alle Änderungen in der Einstellungsdatei `wkconfig.json` und wendet die an, die darauf warten, etwa die Lautstärken, „Karte erweitern“ und die Online-Einstellungen.
- **Abbrechen** (oder Esc) stellt alles wieder so ein, wie es beim Öffnen der Optionen war, auch die Tasten.

## Standard <!-- #default -->

Auf jeder Grafikseite außer „Qualität“ setzt die Schaltfläche **Standard** unten links die Einstellungen dieser Seite auf die Standardwerte von wkbai zurück. Das sind nicht die Einstellungen deiner [Grafikqualität](graphics/quality.md): Um diese zurückzubekommen, wähle die Qualität erneut. Die anderen Seiten bleiben, wie sie sind. OK behält die Änderung; Abbrechen macht sie mit allem anderen rückgängig.

## Wo du bei der Grafik anfängst <!-- #where-to-start-with-graphics -->

Unter [Grafik](graphics/index.md) steht, was jede Seite tut, welche Einstellungen am meisten kosten und was du auf einem langsameren Computer herunterstellst.

> wkbai: Das Original hat in seinen Optionen eine Handvoll Einstellungen auf wenigen Seiten. wkbai hat eigene und um ein Vielfaches mehr, gezeichnet mit den Reglern und Schaltflächen des Originals. Die Schalter des Originals, die noch eine Rolle spielen („Kamera rastet ein“, „Ein Klick wählt alle Einheiten“, „3D-Ton“), sind auch hier.
