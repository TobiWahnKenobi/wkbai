---
title: Reiter „Spieler“
order: 10
translation-of: 9d20ad93f9a0
---

# Reiter „Spieler“ <!-- #players-tab -->

Wer an den Startpositionen der Karte spielt: du, ein KI-General oder niemand. Jede Position hat außerdem eine Farbe und ein Team.

![Der Reiter „Spieler“ mit drei KI-Generälen](shot:frontend-skirmish-players)

## Startpositionen <!-- #start-positions -->

Die Liste oben links hat eine Zeile je Startposition, nummeriert wie auf der Karte:

- **Deine Position** zeigt deinen Namen (oder „Menschlicher Spieler“) in Orange.
- **Die Position eines KI-Generals** zeigt den Namen des Generals oder „Zufälliger KI-General“, wenn das Spiel erst beim Start einen aussucht. Eine gewählte [Lua-KI oder die Ministerien](#ai) stehen in Klammern dahinter.
- **Eine leere Position** zeigt in Grau „&lt;Platz für KI-General&gt;“: Dort spielt niemand, und die Gebäude und Einheiten dieses Startplatzes werden beim Spielstart entfernt.
- **Im Walhalla-Modus** zeigt die Zeile jedes Menschen auch die Punkte der Armee, die er ausgehoben hat.

Ein Klick auf eine Zeile wählt die Position; die Schaltflächen darunter und die Liste der Generäle gelten für sie. Eine neue Karte setzt dich auf die erste Position und zufällige KI-Generäle auf alle anderen.

## Farbe <!-- #colour -->

Das Farbfeld in jeder Zeile ist die Farbe des Spielers. Ein Klick darauf nimmt die nächste der acht Farben. Jeder Spieler braucht eine eigene Farbe, sonst bleibt „Starten“ grau.

## Team <!-- #team -->

Die Zahl in jeder Zeile ist das Team des Spielers: Ein Klick geht durch 1, 2, 3, 4 und „-“ (kein Team). Spieler eines Teams sind Verbündete und mit allen anderen verfeindet. Ist gar kein Team gewählt, gelten die Bündnisse der Karte. Ein Spieler ohne Team kämpft allein.

## Menschlicher Spieler <!-- #human-player -->

Macht die gewählte Position zu deiner. Du kannst nur eine Position haben: Die, die du vorher hattest, wird leer.

## KI entfernen <!-- #kick-ai-general -->

Leert die gewählte Position eines KI-Generals.

## KI hinzufügen <!-- #add-ai-general -->

Setzt einen zufälligen KI-General auf die gewählte Position, wenn sie leer ist oder dir gehört.

## Stufen <!-- #tiers -->

Die drei Balken über der Liste der Generäle bestimmen, welche Stufe von KI-Generälen sie zeigt: **Rekrut** (die leichteste), **Veteran** oder **Elite** (die schwerste).

## KI-Generäle <!-- #ai-generals -->

Die Generäle der gewählten Stufe mit Namen, zuoberst **Zufälliger KI-General**. Ein Klick setzt den General auf die gewählte Position (sie wird zur KI-Position, falls sie keine war). Die Zeile des Generals, der dort schon steht, ist hervorgehoben. Deine eigenen Generäle aus dem [KI-General-Editor](../general-editor.md) stehen ebenfalls unter ihrer Stufe.

## KI <!-- #ai -->

Ist eine KI-Position gewählt, zeigt die Schaltfläche **KI** unter der Liste der Generäle, welche KI dort spielt. Ein Klick nimmt die nächste:

- **Königsmacher (Standard):** Der General spielt allein mit den KI-Skripten des Spiels.
- **Ministerien:** die [Ministerien-KI](../../../mechanics/ai-opponents.md#the-ministry-ai): Der General arbeitet als Regierung mit mehreren Ressorts, zusätzlich zu den Skripten.
- **Lua *Name*** (wkbai bringt **Advanced** mit; Mods können weitere hinzufügen): Die Königsmacher-Skripte bauen weiter die Wirtschaft auf und entscheiden, welche Soldaten ausgebildet werden, aber das Lua-Skript entscheidet, wo und wann die Armee angreift, verteidigt und sich zurückzieht.
- **Lua *Name* + Ministerien:** die Lua-KI mit den Ministerien unter sich, die sie abfragt und lenkt.

Jede KI-Position hat ihre eigene Wahl. Ein General kann also mit den Ministerien spielen und ein anderer ohne. In der Spielerliste steht sie hinter dem Namen: „[Ministerien]“, „[Advanced]“ oder „[Advanced+Min]“. Für eine Lua-KI muss [Aggressive KI](settings.md#aggressive-ai) an sein.

## Porträt und Geschichte <!-- #portrait-and-story -->

Das große Feld zeigt Porträt, Namen und Geschichte des Generals, auf den die Maus in der Liste zeigt, oder des Generals auf der gewählten Position. Ist deine eigene Position gewählt, zeigt es dein Porträt (siehe „Porträt wählen“).

## Die Karte <!-- #the-map -->

Unten rechts im Feld: die gewählte Karte mit einer Flagge an jeder Startposition, in der Farbe des Spielers und mit der Nummer darüber. Leere Positionen haben eine blasse Flagge.

## Umbenennen <!-- #rename -->

Gibt der gewählten Position (deiner oder der eines KI-Generals) für dieses Spiel einen Namen. Ein Fenster öffnet sich: Gib den Namen ein, dann **OK** oder die Eingabetaste; **Abbrechen** oder Esc lässt den alten. Ein leerer Name bringt den eigentlichen Namen der Position zurück.

## Porträt wählen <!-- #select-portrait -->

Wenn deine eigene Position gewählt ist: blättert durch die Porträts für dich. Dein Porträt ist nur in dieser Lobby zu sehen, nicht im Spiel.

> wkbai: Die Lobby des Originals hat dieselben Positionen, Farben, Teams und Stufen und auch „Umbenennen“ und „Porträt wählen“. Die Karte mit den Flaggen und die Lua-KI sind wkbais eigene.
