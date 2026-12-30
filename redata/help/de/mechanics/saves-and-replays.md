---
title: Spielstände und Aufzeichnungen
order: 220
translation-of: 5dcc459c965d
---

# Spielstände und Aufzeichnungen <!-- #saves-and-replays -->

## Speichern <!-- #saving -->

- **Spiel speichern** und **Speichern unter** findest du im Menü im Spiel (Esc). Spielstände landen in deinem eigenen Ordner (`saved\Save_Games` unter `%APPDATA%\wkbai`), nie im Ordner des Spiels.
- Ein Spielstand enthält das ganze Spiel: jede Einheit und jedes Gebäude mit ihren Befehlen (Patrouillen mit ihren Punkten und dem nächsten, das Sammelziel eines Gebäudes mit dem Ort, an dem es zuletzt gesehen wurde), Vorräte und Forschung der Spieler, Beziehungen, Angebote und den Zustand der KI. Er bewahrt auch die Zielmarkierungen auf der Minikarte und bei einem Spieler, den ein KI-General übernommen hat, welche Art von Spieler er vorher war; ein Mensch, der den Platz zurücknimmt, spielt ihn also wie zuvor. Ein geladenes Spiel geht weiter, wie es stand: Eine Formation, die sich formiert oder marschiert, macht mit jedem Mitglied an seinem Platz und in ihrem Tempo weiter; eine Einheit, die auf das Ende einer nicht unterbrechbaren Handlung wartet (ein Raketenwerfer beim Aufprotzen, das Erklimmen eines Belagerungsturms, die Lunte eines Sprengkarrens), bekommt trotzdem ihren nächsten Befehl; ein Angriff auf einen unerreichbaren Feind wird trotzdem aufgegeben; untätige Einheiten lösen weiter die Skripte aus, die auf sie warten, ein Übender tritt weiter von seiner Puppe zurück, ein Arbeiter an seinem Baum oder Feld macht genau so weiter, wie er es getan hätte, eine Einheit behält ihre Größe (und ihre Pfeile fliegen von derselben Höhe los), ein Pfeil oder Schuss in der Luft fliegt weiter, und eine KI-Armee, die die Verfolgung eines fliehenden Feindes aufgegeben hat, lässt ihn für den Rest ihrer 30 Sekunden in Ruhe; auch die Werte, die die Skripte des Spiels für jeden Spieler über einen anderen führen, bleiben erhalten. Die [Sicht bei Nacht](day-night.md#night-sight) bleibt so kurz, wie sie war, und ein [kurzes Aufdecken](fog-of-war.md#brief-reveals) endet, wann es geendet hätte; ein KI-General behält seinen Charakter und seine Einstellungen. Speicherst du ein geladenes Spiel noch einmal, entsteht dieselbe Datei. Eigene Zusätze bewahrt wkbai neben der Spielstanddatei auf: die KI-Einstellungen, Wetter und Jahreszeit, Verkleidungen, die Einheitengeschichte und die Zeitleiste. Sind Eis, Gezeiten oder Flussströmung an, hat ein geladenes Spiel sie vom ersten Augenblick an, ebenso ein Gast, der einem laufenden Spiel beitritt oder wieder beitritt.
- **Laden** (Hauptmenü oder Menü im Spiel) setzt die Kamera jedes Menschen an seine Startposition zurück.
- **Löschen:** Auf dem Bildschirm „Spiel laden“ kannst du deine eigenen Spielstände löschen; die des Spiels lassen sich nicht löschen.
- **Mehrspieler:** Nur der Host speichert, und jeder Gast, wenn der Host ein laufendes Spiel verlässt ([Mehrspieler](multiplayer.md#the-host)). Ein Spielstand bewahrt die KI-Generäle, mit denen gespielt wurde.

wkbai schreibt Spielstände im Textformat des Originals und liest die Spielstände des Originals.

## Was ein Spielstand nicht bewahrt <!-- #not-kept-by-a-save -->

- Der laufende Plan der KI beginnt nach dem Laden von vorn (ihre Städte, Armeen und Befehle bleiben).
- Textfenster des Spiels, die beim Speichern offen waren, kommen nicht wieder.
- Einheiten und Gebäude, die die Spieldaten nicht haben (ein Spielstand von einer Karte oder einem Mod für andere Spieldaten), werden ausgelassen, samt allem darin; der Rest des Spiels wird geladen.
- Ein beschädigter Spielstand (eine fehlende Zeile, eine Zahl außerhalb des Bereichs) wird trotzdem geladen, ohne das, was sich nicht lesen lässt. Ist er so weit abgeschnitten, dass Spieldaten oder Level verloren sind, lässt er sich nicht spielen: wkbai meldet, dass der Spielstand beschädigt oder keiner ist, und schließt sich.

## Aufzeichnungen <!-- #recordings -->

> **wkbai.** Aufzeichnungen und ihre Wiedergabe gibt es nur in wkbai.

- Schalte in den Einstellungen der Lobby **Spiel aufzeichnen** ein. Auch der Host im Mehrspieler zeichnet auf, und in einem Lockstep-Spiel auch jeder Gast. Ein Gast kann die Spiele, denen er beitritt, auch von sich aus aufzeichnen ([die Option](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- Eine Aufzeichnung ist kein Film: Sie hält den Start und jeden gegebenen Befehl fest, sodass sich das Spiel genau so wieder abspielen lässt, wie es verlief. Ein 25-Minuten-Spiel ohne menschliche Befehle braucht ein paar Bytes, eines mit deinen Befehlen etwas mehr.
- Weil das Spiel noch einmal gespielt wird, kann eine Aufzeichnung aus einer anderen Version von wkbai anders verlaufen als das aufgezeichnete Spiel. Das gilt für Aufzeichnungen aus 0.9.2 oder älter, in denen KI-Spieler mitspielen oder geschossen wird: Die KI spielt inzwischen anders, und Geschosse treffen Einheiten viel öfter.
- Aufzeichnungen liegen in `saved\Recordings`, ein Ordner je Spiel.
- Lässt sich eine Aufzeichnung nicht weiterschreiben (etwa weil die Festplatte voll ist), endet sie beim letzten vollständig geschriebenen Teil, und das Spiel geht weiter; das [Protokoll](../troubleshooting.md#the-log) vermerkt es. Die Aufzeichnung läuft dann bis zu dieser Stelle. Eine Aufzeichnung, die gar nicht erst beginnen kann, hinterlässt nichts in der Liste.

## Eine Aufzeichnung ansehen <!-- #watching-a-replay -->

Öffne **Spiel laden → Aufzeichnungen** ([Steuerung der Aufzeichnung](../ui/hud/replay-controls.md)). Die Liste zeigt Name, Karte, Datum und Länge jeder Aufzeichnung; *Umbenennen* gibt ihr einen eigenen Namen.

- Du schaust als der aufgezeichnete Spieler zu, **ohne Kriegsnebel**, und kannst keine Befehle geben.
- **Steuerung:** Pause und Abspielen (P), Tempo von 0,5× bis 16× (+ und − auf dem Ziffernblock) und ein Sprung nach vorn. Zurück geht es in einer Aufzeichnung nicht.
- **Der Fortschrittsbalken** markiert die Schlachten (rot) und neuen Siedlungen (weiß) des Spiels; klicke auf eine Markierung, um dorthin zu springen.
- **Ansagen** am oberen Rand: Schlachten und Belagerungen, fertige, zerstörte oder eroberte Gebäude, besiegte Spieler und ausgebildete Einheiten, mit Markierungen auf der Minikarte. **L** öffnet das Protokoll davon; klicke auf einen Eintrag, um die Kamera hinzubewegen.
- Eine beschädigte Aufzeichnung läuft ohne das, was sich nicht lesen lässt (ein Befehl für eine Einheit, die es nicht gibt, wird ausgelassen). Eine, die sich gar nicht lesen lässt, wird mit einer Fehlermeldung („Fehler: …“) abgelehnt, und wkbai schließt sich.

![Eine Aufzeichnung mit ihrer Steuerung, dem Fortschrittsbalken und einer angesagten Schlacht](shot:mech-replay-viewer)
