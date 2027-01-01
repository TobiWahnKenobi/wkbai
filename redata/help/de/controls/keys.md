---
title: Tasten
order: 70
translation-of: 3519353677ce
---

# Tasten <!-- #keys -->

Jede Taste auf dieser Seite gehört zu einer **Tastenaktion**: Diese hat bis zu zwei Tasten, und beide lassen sich ändern (siehe [Tasten ändern](#changing-the-keys)). Die Tabellen zeigen die Voreinstellung, geordnet wie auf der Seite **Optionen > Steuerung > Tastatur**. Tasten mit dem Vermerk *halten* wirken, solange du sie hältst; die übrigen wirken einmal je Druck.

„Wo“ sagt, wann eine Taste funktioniert: **immer** (in einer Partie, einer Aufzeichnung oder den Menüs darüber), **Spiel** (beim Spielen, nicht in einer Aufzeichnung), **Editor** oder **Aufzeichnung**.

## Kamera <!-- #camera -->

| Aktion | Tasten | Wo | Wirkung |
|---|---|---|---|
| Nach vorn scrollen | Pfeil hoch, W | immer, *halten* | Bewegt die Kamera in Blickrichtung |
| Nach hinten scrollen | Pfeil runter, S | immer, *halten* | Zurück |
| Nach links scrollen | Pfeil links, A | immer, *halten* | Links |
| Nach rechts scrollen | Pfeil rechts, D | immer, *halten* | Rechts |
| Schneller scrollen | Umschalt links, Umschalt rechts | immer, *halten* | Scrollt dreimal so schnell und macht die Schritte des Mausrads dreimal so groß (Option) |
| Kamera drehen | Ziffernblock 0 | immer, *halten* | Zum Drehen die Maus bewegen, wie mit der mittleren Maustaste |
| Zur Auswahl springen | Leertaste | Spiel | Nochmals: die nächste ausgewählte Einheit; eine Formation zählt als ein Ziel |

Siehe [Kamera](camera.md).

## Auswahl und Befehle <!-- #selection-and-orders -->

| Aktion | Tasten | Wo | Wirkung |
|---|---|---|---|
| Nächster Befehl am Mauszeiger | E | Spiel | Der nächste Befehl, der unter der Maus passt ([Mauszeiger](../ui/hud/cursors.md#more-than-one-order)) |
| Auswahl zerstören | Entf | Spiel | Zerstört sofort, was ausgewählt ist (im Karteneditor: entfernt es, lässt sich rückgängig machen) |
| Zu platzierendes Gebäude nach links drehen | [ | Spiel | Eine Vierteldrehung |
| Zu platzierendes Gebäude nach rechts drehen | ] | Spiel | Eine Vierteldrehung in die andere Richtung |
| Dorf auswählen | V | Spiel | Nochmals: das nächste |
| Untätigen Bauern auswählen | I | Spiel | Nochmals: der nächste |
| Priester, Druiden, Sukkubus oder Sappeur auswählen | X | Spiel | Nochmals: der nächste |
| Kaserne auswählen | B | Spiel | Nochmals: die nächste |
| Ställe auswählen | L | Spiel | Nochmals: die nächsten |
| Wirtschaftsgebäude auswählen | K | Spiel | Nochmals: das nächste |
| Gutshof, Bergfried, Burg oder Palast auswählen | M | Spiel | Nochmals: der nächste |
| Brennendes Gebäude auswählen | Z | Spiel | Nochmals: das nächste |
| Späher oder Spion auswählen | N | Spiel | Nochmals: der nächste |
| Vorratswagen auswählen | C | Spiel | Nochmals: der nächste |
| Handelsposten auswählen | T | Spiel | Nochmals: der nächste |
| Turm oder Fort auswählen | Y | Spiel | Nochmals: der nächste |
| Hafen auswählen | U | Spiel | Nochmals: der nächste |
| Interessanten Ort zeigen | J | Spiel | Nochmals: der nächste (die Kamera springt hin; ausgewählt wird nichts) |
| Folgen | F | Spiel, *halten* | Rechtsklick auf eine Einheit, um ihr zu folgen |
| Bewachen | G | Spiel, *halten* | Rechtsklick auf eine Einheit oder ein Gebäude, um sie oder es zu bewachen |
| Halt | H | Spiel | Hält die Auswahl an |
| Patrouille | R | Spiel, *halten* | Rechtsklick: dorthin patrouillieren; mit Umschalt: ein weiterer Punkt |
| Zur letzten Warnung | Pos1 | Spiel | Die Kamera springt zur neuesten Warnung; nochmals: zur vorigen (bis zu vier) |

Die Auswahltasten nehmen zuerst, was der Kamera am nächsten ist; siehe [Auswahltasten](selection.md#selection-keys). Zu den Befehlen: [Befehle](orders.md).

## Kontrollgruppen <!-- #control-groups -->

| Aktion | Tasten | Wo |
|---|---|---|
| Kontrollgruppe 1 ... 9 speichern | Strg+1 ... Strg+9, Strg+Ziffernblock 1 ... Strg+Ziffernblock 9 | Spiel |
| Kontrollgruppe 0 speichern | Strg+0 | Spiel |
| Kontrollgruppe 1 ... 9 auswählen (zweimal: hinspringen) | 1 ... 9, Ziffernblock 1 ... Ziffernblock 9 | Spiel |
| Kontrollgruppe 0 auswählen (zweimal: hinspringen) | 0 | Spiel |

Jede Gruppennummer ist eine eigene Aktion (insgesamt 20). Siehe [Gruppen](selection.md#control-groups).

## Spiel <!-- #game -->

| Aktion | Tasten | Wo | Wirkung |
|---|---|---|---|
| Spielmenü | Esc | immer | Öffnet das Spielmenü; hält eine Einzelspielerpartie an |
| Optionen | F10 | immer | Öffnet die Optionen über dem Spiel; „Zurück“ führt zum Spielmenü. Hält eine Einzelspielerpartie an |
| Chat | Tab, Eingabe | immer | Öffnet im Mehrspieler die Chatzeile ([Chat](../ui/hud/chat.md)) |
| Pause | P | Spiel | Hält an oder spielt weiter. Startet auch ein Spiel, das [pausiert begonnen](../ui/frontend/skirmish/settings.md#start-paused) hat. In einer Mehrspielerpartie nur, solange du noch [Pausenzeit](../ui/frontend/multiplayer/host.md#pause-time) hast |
| Spiel schneller | Ziffernblock + | Spiel | Verdoppelt das Tempo (nicht in einer Mehrspielerpartie) |
| Spiel langsamer | Ziffernblock − | Spiel | Halbiert das Tempo (nicht in einer Mehrspielerpartie) |
| Missionsziele | O | Spiel | Öffnet oder schließt das Fenster mit den Zielen, in Leveln, die welche haben |
| Agentensteuerung: selbst übernehmen | Strg+Alt+F12 | immer | Nimmt einem Agenten die Eingabe ab; nochmals: gibt sie zurück ([Agentensteuerung](developer-tools.md#agent-control)) |

## Fenster und Werkzeuge <!-- #windows-and-tools -->

| Aktion | Tasten | Wo | Wirkung |
|---|---|---|---|
| Oberfläche ein- oder ausblenden | F3 | immer | [Die Oberfläche ausblenden](../ui/hud/index.md#hiding-the-interface) |
| Hilfe zu dem, was unter dem Mauszeiger ist | F1 | immer | [Die Hilfe benutzen](../using-help.md) |
| Was ist das? (dann etwas anklicken) | Umschalt+F1 | immer | [Die Hilfe benutzen](../using-help.md#whats-this) |
| Statistik | F6 | immer | [Statistik](../ui/hud/chronicle.md#statistics) |
| Zeitleiste | F7 | immer | [Zeitleiste](../ui/hud/chronicle.md#timeline) |
| Bildzeiten | Strg+F12 | immer | [Bildzeiten](developer-tools.md#frame-timings) |
| Karteneditor | F8 | Spiel | Öffnet oder schließt den Karteneditor: nur im Einzelspieler und in Leveln, die zum Bearbeiten geöffnet wurden |

## Karteneditor (F8) <!-- #map-editor-f8 -->

| Aktion | Tasten | Wo |
|---|---|---|
| Rückgängig | Strg+Z | Editor |
| Wiederholen | Strg+Y, Strg+Umschalt+Z | Editor |
| Gewählte Objekte bewegen | G | Editor |
| Gewählte Objekte drehen | R | Editor |
| Gewählte Objekte zurückdrehen | Umschalt+R | Editor |

Zum Editor selbst siehe [der Karteneditor](help:ui/editor).

## Aufzeichnungen <!-- #replays -->

| Aktion | Tasten | Wo |
|---|---|---|
| Pause oder Wiedergabe | P | Aufzeichnung |
| Protokoll anzeigen | L | Aufzeichnung |
| Schneller | Ziffernblock + | Aufzeichnung |
| Langsamer | Ziffernblock − | Aufzeichnung |

Siehe [Steuerung der Aufzeichnung](../ui/hud/replay-controls.md).

## Cheat-Tasten (nur im Cheat-Modus) <!-- #cheat-keys-cheat-mode-only -->

| Aktion | Tasten | Wo |
|---|---|---|
| Serverfenster | Strg+F1 | Spiel, Cheats |
| Debugger | F2 | Spiel, Cheats |
| Umgebungsfenster | F9 | Spiel, Cheats |

Sie funktionieren nur im Einzelspieler mit eingeschaltetem Cheat-Modus; siehe [Entwickler- und Cheat-Werkzeuge](developer-tools.md).

## Tasten mit Strg, Umschalt oder Alt <!-- #keys-with-ctrl-shift-or-alt -->

- Eine Tastenaktion, die du **einmal drückst**, braucht genau ihre Zusatztasten: Hältst du Umschalt, ist **E** nicht „Nächster Befehl“ und **1** nicht „Kontrollgruppe 1 auswählen“.
- Eine Tastenaktion, die du **hältst** (die Kameratasten, F, G, R), braucht mindestens ihre Zusatztasten. So kannst du beim Scrollen Umschalt halten, damit es schneller geht.
- Eine Zusatztaste allein (Umschalt links für „Schneller scrollen“) wirkt, egal was du sonst noch hältst.
- Während du tippst (in der Chatzeile, bei einem Namen), wirkt keine Tastenaktion.

## Tasten ändern <!-- #changing-the-keys -->

Unter **Optionen > Steuerung > Tastatur** hat jede Aktion zwei Tastenfelder:

1. Klicke auf ein Feld; es wartet auf eine Taste.
2. Drücke die Taste, wenn du willst mit Strg, Umschalt oder Alt. Drückst du eine Zusatztaste allein und lässt sie los, wird sie selbst zur Taste. **Esc** bricht ab.
3. Benutzt eine andere Aktion diese Taste dort, wo beide wirken, wirst du vorher gefragt.

Jede Aktion lässt sich auf ihre Voreinstellung zurücksetzen, auch alle auf einmal. Geänderte Tasten werden bei deinen Einstellungen gespeichert (unter `keyBindings` in `wkconfig.json`).

> wkbai: Die Buchstaben des Originals sind geblieben (die Tastenkürzel seiner Spieldaten: V, I, X, B, L, K, M, Z, N, C, T, Y, U, J sowie E, F, G, H, O, P, R, Leertaste, Pos1). wkbai fügt die übrigen hinzu, macht jede Taste änderbar und gibt jeder Aktion zwei Plätze. Das Q des Originals („ignore distance check“, etwa „Entfernung nicht prüfen“) gibt es in wkbai nicht: Was es bewirkte, ist unbekannt.
