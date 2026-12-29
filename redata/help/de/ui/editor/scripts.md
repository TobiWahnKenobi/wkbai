---
title: Skripte
order: 70
translation-of: 1b8c1e8feba3
---

# Skripte <!-- #scripts -->

Der Modus **Skripte** verbindet die Karte mit den Skripten einer Mission. Eine Gefechtskarte braucht ihn nicht.

Ein Level hat keine eigenen Auslöser. Es nennt eine **Spieldaten-Datei**, und diese Datei enthält die Auslöser der Mission. Die Auslöser finden die Objekte des Levels über **Aliase**: benannte Listen von Objekten, die die Spieldaten deklarieren und das Level füllt.

Der Editor schreibt keine Auslöser. Du schreibst sie außerhalb des Spiels in die Spieldaten-Datei.

## Spieldaten-Datei <!-- #game-set-file -->

Die Datei, mit der das Level gespeichert wird. Um sie zu ändern, gib die neue Datei ein und klicke auf **Für das gespeicherte Level verwenden**. Die verwendeten Spieldaten ändern sich jetzt noch nicht: Die neuen werden geladen, wenn das gespeicherte Level das nächste Mal geladen wird.

## Aliase <!-- #aliases -->

„Aliase (31 in den Spieldaten)“: alle Aliase, die die Spieldaten deklarieren, jeder mit der Zahl seiner Objekte. **Alias-Filter** kürzt die Liste. Klicke einen Alias an, um ihn zu wählen; die Zeile darunter sagt, wie viele Objekte er enthält und wie viele ausgewählt sind.

Wähle zuerst die Objekte aus, mit dem Werkzeug **Auswählen, bewegen, drehen** im Modus [Objekte](objects.md#select-move-turn) oder indem du sie auf der Karte anklickst.

## Auswahl hinzufügen und Auswahl herausnehmen <!-- #add-the-selection-and-take-the-selection-out -->

Nehmen die ausgewählten Objekte in den gewählten Alias auf oder nehmen sie heraus.

## Seine Objekte auswählen <!-- #select-its-objects -->

Macht die Objekte des Alias zur Auswahl, damit du sie sehen kannst.

## Leeren <!-- #empty-it -->

Nimmt alle Objekte aus dem gewählten Alias heraus.

Änderungen an Aliasen lassen sich rückgängig machen und werden mit der Karte gespeichert.
