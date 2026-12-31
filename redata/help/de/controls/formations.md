---
title: Formationen
order: 50
translation-of: def62aa13419
---

# Formationen <!-- #formations -->

![Zwölf Speerkämpfer in Linie schwenken in die gezogene Blickrichtung](shot:controls-formation-line)

Eine Formation ist ein Block von Soldaten, der sich geschlossen bewegt und dreht. Wofür Formationen gut sind, steht unter [Formationen](help:mechanic/formations).

## Eine Formation bilden <!-- #making-a-formation -->

1. Wähle **8 oder mehr** Soldaten aus.
2. Klicke auf ihre Schaltfläche **Formieren**.

Sie nehmen ihre Plätze ein und blicken dorthin, wohin die meisten von ihnen geblickt haben. Mit weniger als 8 passiert nichts.

## Die vier Formen <!-- #the-four-shapes -->

Ist eine Formation ausgewählt, änderst du ihre Form mit dem [Formationsfeld](../ui/hud/command-panel.md#formation-buttons) im Fenster der Auswahlanzeige: Kolonne oben links, Linie oben rechts, Keil unten links, Kreis unten rechts.

| Form | Aufstellung |
|---|---|
| **Linie** | Breit und flach: mindestens zwei Reihen, etwa ein Dutzend nebeneinander. |
| **Kolonne** | Schmal und tief, zum Marschieren. |
| **Keil** | Einer vorn, dahinter zwei, drei, ...: mit der Spitze voran. |
| **Kreis** | Ringe um eine hohle Mitte, alle blicken nach außen. |

## Eine Formation auswählen <!-- #selecting-a-formation -->

- Zeigst du auf ein Mitglied, leuchtet die ganze Formation auf; ein Klick wählt sie aus. Ein Klick auf einen einzelnen Soldaten neben einer Formation wählt die Soldaten seiner Art ringsum aus, aber nie die Mitglieder einer Formation.
- **Ein Rechtsklick in die eigene ausgewählte Formation** ist eine Bewegung zu diesem Punkt und kein Befehl an das Mitglied dort. Ein Feind unter dem Mauszeiger wird trotzdem angegriffen.
- Ein Rahmen über ihren Mitgliedern wählt die Formation aus, nicht die Einzelnen.
- **Leertaste** springt zu ihrer Mitte.
- Über der Anzeige steht in einer Zeile, wie viele Gegner sie getötet hat und welche Helden in ihr stehen.

## Bewegen <!-- #moving -->

- **Rechtsklick** auf den Boden: Die Mitte der vordersten Reihe endet auf dem Punkt.
- **Rechts ziehen**: Sie blickt am Ende auch in die gezogene Richtung und schwenkt beim Einmarsch dorthin ([Blickrichtung durch Ziehen mit rechts](orders.md#facing-with-a-right-drag)).
- Ein **Kreis** kann sich nicht bewegen: Ändere zuerst seine Form, wenn du mit ihm marschieren willst.
- Eine Formation marschiert mit drei Vierteln des Tempos ihres langsamsten Mitglieds. Die hinteren Reihen folgen dem Weg der vorderen, deshalb biegt sie als Block um Ecken.
- Geht es in eine ganz andere Richtung, stellt sie sich erst in Marschrichtung auf und marschiert dann los.

## Kämpfen <!-- #fighting -->

Ein Mitglied, das in einen Kampf gerät, verlässt seinen Platz; die anderen schließen die Lücke. Eine einfache Bewegung endet, wenn der Kampf beginnt. Ist kein Mitglied mehr im Kampf unterwegs, kehren alle auf ihre Plätze zurück.

## Auflösen <!-- #breaking-up -->

- **Halt (H)** bei einer Formation: Sie stellt sich dort, wo sie steht, neu auf.
- Eine Formation mit **weniger als 8** verbliebenen Mitgliedern löst sich auf.
- Ihre Schaltfläche **Entlassen** löst sie sofort auf.
- **Formieren** mit einer Formation und einzelnen Einheiten in der Auswahl: Die Mitglieder der Formation gehen in die neue über.
- **Üben:** Eine Formation oder ihre Mitglieder kannst du nicht zum Üben an eine [Übungspuppe](../buildings/training-dummy.md) schicken. Ein übender Soldat hört auf, wenn er in eine Formation eintritt.

> wkbai: Die Plätze in den Formationen sind die des Originals; der Marsch auf einer gemeinsamen Spur und das Schwenken hat wkbai dem Original genau nachgebildet.
