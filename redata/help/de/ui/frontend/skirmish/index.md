---
title: Gefechtslobby
order: 50
translation-of: e59c020da9d3
---

# Gefechtslobby <!-- #skirmish-lobby -->

Hier stellst du ein Spiel gegen KI-Generäle auf einer beliebigen Karte ein: wer an welcher Startposition spielt, die Karte und die Regeln und (nur in wkbai) Tag und Nacht, Jahreszeiten, Wetter und Wind. Klicke dann auf „Starten“.

Dieselbe Lobby, ergänzt um eine Liste der Gäste und einen Chat, ist die Lobby des Hosts bei einem [Mehrspielerspiel](../multiplayer/host.md).

![Die Gefechtslobby, Reiter „Spieler“](shot:frontend-skirmish-players)

## Die Reiter <!-- #the-tabs -->

- **[Spieler](players.md):** die Startpositionen: du, KI-Generäle oder niemand, mit Farben und Teams.
- **[Einstellungen](settings.md):** die Karte, die Rohstoffe zu Beginn, die Spielart und die Schalter für die Regeln.
- **[Jahreszeiten & Wetter](weather.md):** Tag und Nacht, die Jahreszeiten, das Wetter, der Himmel und die Flussströmung.
- **[Wind & Gezeiten](wind.md):** Richtung und Stärke des Windes, ob er auf das Spiel wirkt, und Ebbe und Flut des Meeres.
- **[Armee ausheben](army.md):** nur im Walhalla-Modus: die Kompanien, mit denen deine Armee beginnt.

## Starten <!-- #start -->

Startet das Spiel mit diesen Einstellungen. Solange etwas dagegen spricht, ist die Schaltfläche grau; der Grund steht in Rot daneben.

## Warum „Starten“ grau ist <!-- #why-start-is-grey -->

- **Keine Karte gewählt:** Wähle eine im [Reiter „Einstellungen“](settings.md#the-map-list).
- **KI-Generäle auf einer Inselkarte:** Die KI kann „3 Isles“ und „Four Islands“ nicht spielen; gib ihre Positionen Menschen, mach sie leer oder wähle eine andere Karte.
- **Zwei Spieler mit derselben Farbe:** Jeder Spieler braucht eine eigene Farbe; klicke im [Reiter „Spieler“](players.md#colour) auf eine Farbe, um sie zu ändern.
- **Walhalla ohne Armee:** Im Walhalla-Modus muss jeder menschliche Spieler im [Reiter „Armee ausheben“](army.md) eine Armee ausheben.
- **Keine Position für einen Menschen:** Eine Position muss deine sein.
- Im Mehrspielermodus außerdem: ein Gast, der nicht bereit ist, oder eine Position, deren Gast gegangen ist.

## Rückfragen beim Start <!-- #questions-at-the-start -->

Manche Einstellungen sind erlaubt, aber du wirst erst gefragt:

- **Nur ein Spieler:** ein Start ganz ohne Gegner.
- **Alle in einem Team:** Es gibt niemanden zu bekämpfen.
- **Zu viele Gäste** (Mehrspieler): Gäste ohne Position, die über die erlaubten Zuschauer hinausgehen, werden beim Start entfernt.

## Zurück <!-- #back -->

Führt zurück ins [Hauptmenü](../main.md). Esc tut dasselbe. Die Lobby behält ihre Einstellungen für das nächste Mal, bis du wkbai schließt.

## Tipps <!-- #tips -->

- Die Lobby merkt sich die Karte, die du zuletzt gewählt hast; bei einer neuen Karte werden die Positionen neu besetzt (du auf der ersten, zufällige KI-Generäle auf den anderen).
- Zeig in der Liste mit der Maus auf einen KI-General, um seine Geschichte zu lesen, bevor du ihn nimmst.

> wkbai: Die Prüfungen vor dem Start sind die des Originals, in derselben Reihenfolge. „Jahreszeiten & Wetter“, die Lua-KI, die Ministerien-KI, „Aggressive KI“ und „Spiel aufzeichnen“ sind wkbais eigene.
