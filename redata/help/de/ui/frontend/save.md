---
title: Speichern unter
order: 35
translation-of: 930477d27d97
---

# Speichern unter <!-- #save-game-as -->

Speichert das laufende Spiel unter einem Namen. Das Fenster öffnet sich aus dem [Spielmenü](ingame-menu.md) (Esc) mit **Speichern unter** und, wenn du ein Spiel zum ersten Mal speicherst, auch mit **Spiel speichern**.

![Das Fenster „Speichern unter“](shot:frontend-save)

## Die Liste der Spielstände <!-- #the-list-of-saves -->

Deine bisherigen Spielstände. Ein Klick trägt den Namen unten ein, damit du den Spielstand überschreiben kannst. Ein Doppelklick überschreibt ihn sofort (nach der Rückfrage).

## Dateiname <!-- #filename -->

Der Name für den Spielstand. Vorgegeben ist der, unter dem du dieses Spiel zuletzt gespeichert hast. Zeichen, die in Dateinamen nicht erlaubt sind (`\ / : * ? " < > |`), werden ignoriert, und ein Name nur aus Punkten wird nicht angenommen.

## Speichern <!-- #save -->

Speichert das Spiel. Gibt es schon einen Spielstand mit diesem Namen, wirst du gefragt, ob er überschrieben werden soll. Die Eingabetaste im Namensfeld tut dasselbe. Ist der Spielstand geschrieben, erscheint „Spiel gespeichert“, und du bist wieder im Spielmenü; lässt er sich nicht schreiben, sagt dir das eine Meldung. Jeder Spielstand wird zuerst neben seinem Platz geschrieben, vollständig auf den Datenträger gebracht und erst dann an seine Stelle gesetzt, wenn er ganz ist: Bricht das Spiel mittendrin ab, fällt der Strom aus oder lässt sich der ältere Spielstand nicht ersetzen (etwa weil die Datei schreibgeschützt ist), bleibt der ältere, wie er war. Reste eines abgebrochenen Speicherns werden aufgeräumt.

## Zurück <!-- #back -->

Führt zurück ins Spielmenü, ohne zu speichern.

## Tipps <!-- #tips -->

- **Spiel speichern** im Spielmenü überschreibt direkt den zuletzt benutzten Namen, ohne dieses Fenster.
- Speichern können Einzelspieler und der Host eines Mehrspielerspiels. Ein Gast im Spiel eines anderen kann nicht speichern; die Schaltflächen sind dann grau.

> wkbai: Spielstände werden im Format des Originalspiels geschrieben und sehen deshalb aus wie die des Originals. Einiges, was das Original festhält, wird noch nicht gespeichert: Nach dem Laden beginnt die KI ihren Plan wieder von vorn.
