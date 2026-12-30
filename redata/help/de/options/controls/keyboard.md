---
title: Tastatur
order: 10
translation-of: c5b413e9196b
---

# Tastatur <!-- #keyboard -->

Alle Tastenaktionen des Spiels, nach Gruppen geordnet, jede mit zwei Tasten. Jede davon lässt sich ändern, auch auf Kombinationen mit Strg, Umschalt und Alt. Was jede Aktion tut, steht in der [Liste der Tasten](help:controls/keys).

![Steuerung > Tastatur](shot:options-keyboard)

## Die Gruppen <!-- #the-groups -->

- **Kamera:** Scrollen, Drehen der Kamera, Sprung zur Auswahl.
- **Auswahl und Befehle:** Gebäude und Einheiten einer Art auswählen, Befehle wie Halt, Patrouille, Folgen und Bewachen, ein Gebäude beim Platzieren drehen.
- **Kontrollgruppen:** Gruppen 0 bis 9 speichern und auswählen.
- **Spiel:** Spielmenü, Optionen, Chat, Pause, Spielgeschwindigkeit, Missionsziele, die Übernahmetaste der Agentensteuerung.
- **Fenster und Werkzeuge:** Oberfläche ausblenden, Statistik, Zeitleiste, Bildzeiten, Karteneditor.
- **Karteneditor (F8):** Rückgängig, Wiederholen, Objekte im Editor bewegen und drehen.
- **Aufzeichnungen:** Pause, Protokoll, schneller und langsamer beim Ansehen einer Aufzeichnung.
- **Cheat-Tasten (nur im Cheat-Modus):** grau dargestellt; sie wirken nur in einem Gefecht mit eingeschaltetem [Cheat-Modus](../../ui/frontend/skirmish/weather.md#cheat-mode).

Mit dem Mausrad scrollst du durch die Liste; „Für mehr Tasten scrollen“ erscheint, wenn nicht alle hineinpassen.

## Taste und Zweite Taste <!-- #key-and-second-key -->

Die beiden Schaltflächen in jeder Zeile: die erste und die zweite Taste der Aktion oder „(keine)“. Beide lösen die Aktion aus.

## Eine Taste ändern <!-- #changing-a-key -->

Klicke auf die Schaltfläche einer Taste: Dort steht nun „Taste drücken ...“. Drücke die Taste, oder halte Strg, Umschalt oder Alt und drücke die Taste für eine Kombination. **Esc** bricht ab und lässt die Taste, wie sie war.

## Löschen <!-- #clear -->

Erscheint, während auf eine Taste gewartet wird: Dieser Platz bleibt dann ganz ohne Taste.

## Standard <!-- #default -->

Stellt die beiden ursprünglichen Tasten der Aktion wieder her. Grau, wenn sie es schon sind.

## Wenn eine Taste schon belegt ist <!-- #when-a-key-is-already-used -->

Eine Taste, die eine andere Aktion zur selben Zeit am selben Ort nutzt, hat einen roten Rahmen. Gibst du einer Aktion eine solche Taste, wirst du gefragt, was geschehen soll:

- **Tauschen:** Die andere Aktion bekommt die alte Taste dieser Aktion.
- **Andere löschen:** Die andere Aktion verliert die Taste.
- **Abbrechen:** Nichts ändert sich.

Tasten kommen sich nur in die Quere, wo beide Aktionen wirken: Die Tasten des Karteneditors und der Aufzeichnungen dürfen dieselben sein wie die des Spiels, denn sie gelten zu anderen Zeiten.

## Alle zurücksetzen <!-- #reset-all-to-defaults -->

Setzt nach einer Rückfrage jede Taste jeder Aktion auf den Standard zurück.

## Tipps <!-- #tips -->

- Wie bei allen anderen Einstellungen behält OK die Änderungen, und Abbrechen verwirft sie.
- Die Tasten stehen in der Einstellungsdatei unter `keyBindings`.

> wkbai: Im Original lassen sich die Tasten nicht ändern. Die Standardtasten von wkbai folgen dem Original, wo es für die Aktion eine Taste hat (zum Beispiel O für die Missionsziele), und jede Taste lässt sich ändern.
