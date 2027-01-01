---
title: Steuerung der Aufzeichnung
order: 100
translation-of: 457ac40b6cd2
---

# Steuerung der Aufzeichnung <!-- #replay-controls -->

![Die Steuerung der Aufzeichnung unter der oberen Leiste](shot:hud-replay-controls)

Ein aufgezeichnetes Spiel läuft im normalen Spielbildschirm ab, mit einer Steuerleiste in der Mitte unter der oberen Leiste. Du kannst die Kamera bewegen, Einheiten auswählen, um sie anzusehen, und [Statistik und Zeitleiste](chronicle.md) öffnen, die alle Spieler zeigen. Befehle geben kannst du nicht: Es gibt keine Befehlsschaltflächen. Lade eine Aufzeichnung über **Spiel laden > Aufzeichnungen** (siehe [Spiel laden](help:ui/frontend/load)).

## Die Schaltflächen <!-- #the-controls -->

Von links nach rechts:

- **Abspielen / Pause** (**P**). Startet auch eine Aufzeichnung, die [pausiert begonnen](../frontend/load.md#start-paused) hat.
- **Die Tempostufen** 0,5x, 1x, 2x, 4x, 8x und 16x; die aktuelle leuchtet. **Ziffernblock +** und **Ziffernblock −** schalten sie durch.
- **„>> 1:00“** springt eine Minute vor.
- **Protokoll** öffnet das [Ereignisprotokoll](#the-event-log) (**L**).
- **Die gespielte Zeit / die gesamte Länge**, zum Beispiel „12:40 / 25:03“.

Darunter sagt eine Zeile, was gerade geschieht: „Pausiert“, „Springe vor zu 15:00...“, „Ende der Aufzeichnung“ oder „Tempo 16x (erreicht: 6,2x)“, wenn der Computer nicht so schnell abspielen kann.

## Der Balken <!-- #the-bar -->

Unter den Schaltflächen füllt sich ein Balken, während die Aufzeichnung läuft. Striche darauf markieren Ereignisse: **rot** für Kämpfe, **weiß** für Siedlungen und Spieler. Zeige auf einen Strich, um das Ereignis zu lesen; klicke ihn an, um dessen Ort zu sehen.

## Vorspringen <!-- #jumping-ahead -->

Klicke auf den Balken **hinter** dem schon gespielten Teil, um dorthin zu springen, oder drücke „>> 1:00“. Das Spiel läuft vor deinen Augen so schnell wie möglich bis zu diesem Punkt; das Ziel ist auf dem Balken heller. Zurück kann eine Aufzeichnung nicht.

## Das Ereignisprotokoll <!-- #the-event-log -->

![Das Ereignisprotokoll der Aufzeichnung mit allen Filtern an](shot:hud-replay-log)

**L** oder **Protokoll** öffnet ein Fenster mit allen bisher gemeldeten Ereignissen, das neueste zuerst, jeweils mit Zeit und Symbol. Die Schalter oben filtern es: **Kämpfe**, **Siedlungen**, **Gebäude**, **Einheiten**. Klicke auf eine Zeile, um den Ort zu sehen.

Die Zeilen erscheinen in der [Sprache](help:option/language), die du gewählt hast. Wechselst du die Sprache, bleiben die Zeilen, die schon im Protokoll stehen, wie sie waren; neue folgen ihr.

## Ereignisse <!-- #events -->

Während die Aufzeichnung läuft, wird jedes Ereignis oben auf dem Bildschirm in einer Zeile gemeldet (sie verblasst nach 6 Sekunden) und eine Zeit lang auf der Minikarte markiert:

- Schlachten (gekreuzte Schwerter; ein Boot für eine Seeschlacht), Belagerungen, Überfälle, und am Ende einer Schlacht, wer wie viele verloren hat;
- gegründete Siedlungen, fertige, zerstörte oder eroberte Gebäude;
- ausgebildete Einheiten (je Spieler alle 15 Spielsekunden zusammengefasst);
- besiegte Spieler (ein rotes Kreuz);
- aufgestiegene und gefallene Helden.

> wkbai: Aufzeichnungen und ihre Wiedergabe sind eine eigene Funktion von wkbai. „Spiel aufzeichnen“ in den Einstellungen der Lobby schaltet die Aufzeichnung ein.
