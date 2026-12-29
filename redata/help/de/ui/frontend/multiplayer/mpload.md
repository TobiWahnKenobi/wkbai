---
title: Ein gespeichertes Spiel hosten
order: 30
translation-of: 553d30cf6f92
---

# Ein gespeichertes Spiel hosten <!-- #hosting-a-saved-game -->

Setzt ein gespeichertes Mehrspielerspiel fort. Jeder menschliche Spieler des Spielstands bekommt eine Zeile; du legst fest, wer ihn spielt: du, ein Gast oder ein KI-General.

![Die Lobby des gespeicherten Spiels](shot:frontend-mpload)

## Gespeicherte Spieler <!-- #saved-players -->

Eine Zeile je menschlichem Spieler im Spielstand: „Gespeicherter Spieler -> gespielt von“. Die Spieler werden von selbst nach Namen zugeordnet: Dein eigener Name übernimmt deine alte Seite, und ein Gast mit dem Namen eines gespeicherten Spielers übernimmt dessen Seite. Ein Klick wählt eine Zeile aus.

## Ich <!-- #me -->

Du spielst den gewählten gespeicherten Spieler. Die Seite, die du vorher hattest, geht an einen KI-General.

## KI-General <!-- #ai-general -->

Ein KI-General spielt den gewählten gespeicherten Spieler.

## Die Gäste <!-- #the-guests -->

Die Gäste, die beigetreten sind. Ein Klick auf einen Gast gibt ihm den gewählten gespeicherten Spieler; hinter seinem Namen steht die Nummer der Seite, die er spielt.

## Chat <!-- #chat -->

Unter den Gästen: Schreib etwas und drücke die Eingabetaste, um es zu senden.

## Anbieten über <!-- #offer-on -->

Wie in der [Lobby des Hosts](host.md#offer-on): wo das Spiel angeboten wird.

## Starten <!-- #start -->

Lädt das gespeicherte Spiel mit diesen Spielern. Du brauchst eine eigene Seite, und jeder Gast auch. Seiten, die niemand nimmt, spielen KI-Generäle.

## Zurück <!-- #back -->

Beendet das Hosten und führt zurück zur Seite „Mehrspieler“. Esc tut dasselbe.
