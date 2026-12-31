---
title: Schiffe
order: 115
translation-of: 2d65ccaad1b8
---

# Schiffe <!-- #ships -->

## Häfen nur ohne KI-Generäle <!-- #docks-only-without-ai-generals -->

Der [Hafen](../buildings/dock-wood.md) erscheint nur dann in deinem Baumenü, wenn **kein KI-General mitspielt**: in Mehrspielerspielen nur mit Menschen oder in einem Gefecht, in dem du allein auf der Karte bist. Die KI des Originals konnte keine Schiffe benutzen, deshalb nehmen die Spieldaten sie heraus, wenn sie mitspielt. Ein Hafen braucht ein [Dorf](../buildings/village-wood.md).

> wkbai: Seine KIs benutzen Schiffe von sich aus ([die KI zur See](ai-opponents.md#the-ai-at-sea)); deine Schaltfläche für den Hafen folgt weiter der Regel der Spieldaten.

## Schiffstypen <!-- #boats -->

Der Hafen baut:

| Schiff | Aufgabe |
|---|---|
| [Kogge](../units/cog.md) | Transport für Truppen und Nachschublinien |
| [Korsar](../units/arrow-boat.md) | schießt Bolzen auf Schiffe und Ufer |
| [Brander](../units/fire-boat.md) | ein Kriegsschiff, das wie der Korsar schießt |
| [Karacke](../units/mangonel-boat.md) | wirft Steine (braucht eine Waffenkammer oder ein Arkanum) |
| [Galeasse](../units/bombard-boat.md) | feuert Kanonenkugeln (nicht mit einer Kathedrale oder einem Mondtempel) |

- Schiffe fahren nur auf dem Wasser und werden vom Boden nicht gebremst.
- Ein beschädigtes Schiff wird am Hafen repariert ([Reparieren (im Hafen)](../commands/docking.md)).
- Sind in der Lobby die Gezeiten an, läuft ein Schiff in weniger als 0,8 m Wasser auf Grund, bis die Flut zurückkommt ([Schiffe auf Grund](tides.md#boats-aground)).

## Segeln und der Wind <!-- #sailing-and-the-wind -->

Sind in der Lobby der [Wind](../ui/frontend/skirmish/wind.md) und seine **Wirkung auf das Spiel** an (nur in wkbai), ändert der Wind das Tempo eines Schiffs je nach Fahrtrichtung. Die Schiffe haben Rahsegel und Ruder, laufen also mit dem Wind im Rücken am besten und genau dagegen am schlechtesten:

| Kurs | Wind von 8 m/s | Wind von 16 m/s oder mehr |
|---|---|---|
| Wind von hinten | +25 % | +50 % |
| Wind von der Seite | +12 % | +24 % |
| Gegen den Wind | −35 % | −65 % |

Ein Schiff ist nie langsamer als 35 % seines Tempos und nie schneller als 160 %. Der [Windmesser](../ui/hud/top-bar.md#wind-gauge) zeigt, in welche Richtung der Wind weht: Sein Pfeil weist dorthin, wohin der Wind zieht. Das gilt mit und ohne Jahreszeiten.

> wkbai: Im Original gibt es keinen Wind, und Schiffe behalten auf jedem Kurs ihr Tempo.

## Truppen befördern <!-- #carrying-troops -->

- Eine Kogge trägt eine **Last von 40**. Jeder Fahrgast wiegt: Fußsoldaten und Bauern 1, die meisten Reiter 2, Karren, Wagen, Rammböcke, Bombarden und Raketenwerfer 5, einige große Einheiten 3 oder 4, die größten Kreaturen 10 bis 15.
- Wähle die Truppen aus und rechtsklicke auf die Kogge ([An Bord gehen](../commands/board-vessel.md)), oder lass die Kogge sie [abholen](../commands/pick-up-passenger.md). Sie fährt zum nächsten Ufer in ihrer Nähe.
- [An Land gehen](../commands/unload-passengers.md) setzt sie am nächsten Ort ab, an dem sie stehen können.
- Fahrgäste zählen weiter zu deiner Bevölkerung und essen. Sinkt die Kogge, gehen sie mit ihr unter.

## Nachschublinien <!-- #supply-routes -->

Eine Kogge kann Waren zwischen Häfen befördern ([Nachschublinie übers Meer einrichten](../commands/set-up-oversea-supply-route.md)), wie es Karren über Land tun ([Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md)). [Nachschublinie aufheben](../commands/clear-supply-route.md) beendet sie.

![Eine Kogge nimmt an einem Hafen Waffenknechte auf](shot:mech-naval-cog)
