---
title: Auswählen
order: 30
translation-of: f289b9a1ba96
---

# Auswählen <!-- #selecting -->

Was du auswählst, bekommt deine Befehle. Die [Auswahlanzeige](../ui/hud/selection-panel.md) und die [Befehlsschaltflächen](../ui/hud/command-panel.md) dazu erscheinen unten links.

## Klicken <!-- #clicking -->

- **Klick** auf eine eigene Einheit oder ein eigenes Gebäude: Nur sie oder es ist ausgewählt.
- **Umschalt + Klick:** fügt sie der Auswahl hinzu. (Was schon ausgewählt ist, bleibt es dabei.)
- **Klick auf den Boden:** Es ist nichts mehr ausgewählt.
- Zeigst du auf etwas, das du nicht auswählen kannst (einen Feind, einen Baum), erscheint es trotzdem in der Auswahlanzeige, solange nichts ausgewählt ist.

## Alle einer Art <!-- #all-of-a-kind -->

So wählst du alle Einheiten einer Art **im Umkreis von 25 m** um die angeklickte aus:

- **Doppelklick** auf eine Einheit: alle ihrer Art in der Nähe.
- **Manche Soldaten** (wo die Spieldaten es so vorsehen) funktionieren umgekehrt: Ein **einfacher** Klick nimmt alle ihrer Art in der Nähe, ein Doppelklick nur den einen.
- **Ein Klick wählt alle Einheiten** ([Option](help:option/singleClickSelectsAll), zu Beginn an): Schalte sie aus, und ein einfacher Klick nimmt immer nur eine Einheit, ein Doppelklick immer alle ihrer Art.

> wkbai: Das Original spricht von Einheiten „in der Nähe“; wkbai versteht darunter 25 m um die angeklickte Einheit, ob im Bild oder nicht.

## Mit dem Rahmen auswählen <!-- #box-selection -->

![Ein Auswahlrahmen um eine Gruppe Bogenschützen](shot:controls-box-select)

Drücke die linke Maustaste auf dem Boden und ziehe: Ein weißer Rahmen folgt der Maus. Wenn du loslässt, wird alles Eigene, dessen Mitte im Rahmen liegt, **hinzugefügt**. Ohne Umschalt hat das Drücken die Auswahl schon geleert, du bekommst also nur den Inhalt des Rahmens; mit Umschalt kommt er zu dem hinzu, was du schon hattest.

## Was sich zusammen auswählen lässt <!-- #what-can-be-selected-together -->

Das Spiel räumt die Auswahl ständig auf:

- nur **deine eigenen** Einheiten und Gebäude bleiben; Feinde und Neutrales kannst du nicht auswählen;
- ist eine Einheit ausgewählt, **fallen Gebäude heraus**: Ein Rahmen über einer Stadt und ihren Bauern wählt die Bauern aus;
- ein Soldat in einer **Formation** steht für seine Formation: Ausgewählt wird stattdessen die Formation;
- für die Anzahl gibt es **keine Grenze**.

## Gruppen <!-- #control-groups -->

| Tasten | Wirkung |
|---|---|
| **Strg + 1 ... 9, 0** (oder Strg + Ziffernblock 1 ... 9) | Speichert die Auswahl als diese Gruppe und ersetzt, was darin war |
| **1 ... 9, 0** (oder Ziffernblock 1 ... 9) | Wählt diese Gruppe wieder aus |
| Dieselbe Zahl **zweimal** innerhalb von 0,4 Sekunden | Bewegt außerdem die Kamera zur Mitte der Gruppe |

Einheiten, die du inzwischen verloren hast, fehlen dann. Ziffernblock 0 ist keine Gruppe: Diese Taste dreht die Kamera.

## Auswahltasten <!-- #selection-keys -->

Eine Taste je Art; jeder weitere Druck nimmt das nächste Objekt, angefangen bei dem, das der Kamera am nächsten ist. Die Kamera springt hin, und ein weißer Ring markiert die Stelle auf der Minikarte. Drückst du zwischendurch eine andere Taste, geht es von vorn los.

| Taste | Wählt aus |
|---|---|
| **V** | Ein Dorf |
| **I** | Einen untätigen Bauern |
| **X** | Einen Priester, Bischof, Inquisitor, Druiden, Sukkubus, eine Hohepriesterin oder einen Sappeur |
| **B** | Eine Kaserne (oder Halle der Krieger) |
| **L** | Ställe |
| **K** | Ein Wirtschaftsgebäude |
| **M** | Deinen Gutshof, Bergfried, deine Burg oder deinen Palast |
| **Z** | Ein brennendes Gebäude |
| **N** | Einen Späher oder Spion |
| **C** | Einen Vorratswagen |
| **T** | Einen Handelsposten |
| **Y** | Einen Turm oder ein Fort |
| **U** | Einen Hafen |
| **J** | Einen interessanten Ort (wird nur gezeigt, nicht ausgewählt) |

Die Listen stammen aus den Spieldaten (ihren „Hot Key“-Suchen), ein Mod kann also ändern, was die Tasten auswählen.

## Nach Tätigkeit <!-- #by-activity -->

Die Röhren der [Bauernübersicht](../ui/hud/peasant-activity.md) wählen alle Bauern aus, die dieselbe Arbeit tun: Klicke auf das Symbol für Feldarbeit, und alle deine Feldarbeiter sind ausgewählt.

> wkbai: Im Original antworten Einheiten mit einer Stimme, wenn du sie auswählst; wkbai spielt das noch nicht ab.
