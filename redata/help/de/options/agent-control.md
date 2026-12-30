---
title: Agentensteuerung
order: 70
translation-of: cfb1105b2d2f
---

# Agentensteuerung <!-- #agent-control -->

Lässt ein Programm auf diesem Computer, etwa einen KI-Assistenten oder ein Testskript, wkbai so spielen wie du: Es bewegt den Mauszeiger, klickt und drückt Tasten, und das Spiel macht daraus Befehle, genau wie bei dir. Auf anderem Weg gibt es dem Spiel nie Befehle. Standardmäßig aus.

Ist die Agentensteuerung eingeschaltet, kann das jeder sehen: „[AGENT]“ hinter dem Namen des Spielers in der Lobby, eine Zeile unter der Lobby und unter der oberen Leiste im Spiel, die nennt, bei wem sie läuft, eine Chatzeile beim Ein- und Ausschalten und auf deinem eigenen Bildschirm ein Banner und der gezeichnete Mauszeiger mit dem Schild „AGENT“. Ein Host kann solche Spieler ablehnen (siehe [Agenten als Spieler](../ui/frontend/multiplayer/host.md#agent-players)).

![Die Seite „Agentensteuerung“](shot:options-agent)

## Agentensteuerung <!-- #agent-control -->

Die Beschriftung lautet „Agentensteuerung (ein Programm auf diesem Computer spielt für dich)“. An: wkbai wartet am Port unten auf ein Programm auf diesem Computer. Aus (Standard): Nichts kann sich verbinden. Gilt, sobald du auf OK klickst.

Solange das Programm die Eingabe hat, werden deine eigene Maus und Tastatur im Spielfenster ignoriert, außer **Strg+Alt+F12** ([`agentTakeOver`](help:key/agentTakeOver)): Damit übernimmst du die Eingabe wieder selbst; drücke es noch einmal, um sie dem Programm zurückzugeben.

## Sein Port <!-- #its-port -->

Die Beschriftung lautet „Sein Port (nur 127.0.0.1)“: der Netzwerkport, mit dem sich das Programm verbindet, 1024 bis 65535. Leer: 7790. Nur Programme auf demselben Computer können sich verbinden.

## Menschliche Grenze: Aktionen pro Minute <!-- #human-limit-actions-per-minute -->

Die Beschriftung lautet „Menschliche Grenze: Aktionen pro Minute (leer: keine)“: höchstens so viele Aktionen pro Minute (bis 2.000), damit das Programm nicht schneller spielt, als ein Mensch es könnte. Eine Aktion ist das Drücken einer Maustaste oder einer Taste (außer Strg, Umschalt und Alt). Leer: keine Grenze.

## Eine Karte verändern <!-- #changing-a-map -->

Wo Cheats wirken (im Karteneditor, im Einzelspieler mit eingeschaltetem Cheat-Modus, in Testläufen), kann ein Programm über die Agentensteuerung auch die Karte verändern: den Boden heben, senken, ebnen und glätten oder eine Rampe anlegen, den Boden bemalen, Seen hinzufügen und entfernen, Objekte platzieren, entfernen und bewegen, die Karte prüfen, die Kamera bewegen, rückgängig machen, wiederholen und speichern. Jede Änderung ist ein Schritt für [Rückgängig](../ui/editor/index.md#undo-and-redo) im Karteneditor, also nimmt auch Strg+Z sie zurück. In einer normalen Partie geht nichts davon.

## Menschliche Grenze: Reaktionszeit <!-- #human-limit-reaction-delay -->

Die Beschriftung lautet „Menschliche Grenze: Reaktionszeit in ms (leer: keine)“: Alles, was das Programm verlangt, beginnt erst so viele Millisekunden später (bis 5.000), denn auch ein Mensch braucht Zeit zum Reagieren. Leer: keine Verzögerung.

> wkbai: Die Agentensteuerung gibt es nur in wkbai, zum Testen des Spiels und für KI-Spieler, die fair spielen.
