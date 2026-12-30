---
title: Bewegung und Gelände
order: 100
translation-of: 6f06e8c52702
---

# Bewegung und Gelände <!-- #movement-and-terrain -->

## Tempo und Boden <!-- #speed-and-ground -->

Jeder Einheitentyp hat ein Grundtempo (ein Bauer geht mit 4, die meiste Kavallerie ist viel schneller). Der Boden darunter ändert es:

| Boden | Zu Fuß | Zu Pferd |
|---|---|---|
| Pflaster (Straßen, Gassen der Stadt) | ×1,65 | ×1,65 |
| Gras aller Art | ×1 | ×1 |
| Hügel, felsiges Gras, Gras und Wald | ×0,85 | ×0,8 |
| Sand | ×0,8 | ×0,8 |
| Schnee, Erde, Wald, Furt | ×0,75 | ×0,7 bis ×0,75 |
| Ufer | ×0,7 | ×0,75 |
| Gras und Wasser | ×0,6 | ×0,5 |
| Fels, Berge | ×0,5 | ×0,5 |
| Sumpf | ×0,5 | ×0,45 |

- **Hänge bremsen niemanden.** Höhe lohnt sich trotzdem: siehe [Kampf](combat.md#hand-to-hand-damage) und [Sicht](fog-of-war.md#how-far-a-unit-sees).
- **Ein Marsch besteht aus Teilstrecken.** Das Tempo wird zu Beginn einer Strecke festgelegt, eine Einheit behält das Tempo einer Straße also noch ein paar Meter weit im Gras.
- **Stürmende Kavallerie** wird nahe dem Ziel schneller ([Kampf](combat.md#hand-to-hand-damage)).
- **Formationen** haben ihr eigenes Tempo ([Formationen](formations.md#bonuses)).

## Wohin Einheiten gehen können <!-- #where-units-can-go -->

- **Boden nach Typ.** Jeder Einheitentyp hat eine Liste der Geländearten, die er betreten darf. Landeinheiten meiden tiefes Wasser, Küstenlinien und Flussbetten; Belagerungsgeräte und Wagen meiden außerdem Wald und Fels. Schiffe fahren nur auf dem Wasser.
- **Steilheit.** Die meisten Einheiten erklimmen Hänge bis 45°. Schweres Gerät (Rammbock, Bombarde, Todeswurm) schafft nur 30°. Auf den eigenen Karten von wkbai ist ein Klippenfeld, dessen flache Hälfte eben liegt, dort begehbar ([Klippen über die Diagonale](../ui/editor/map-format.md#cliffs-across-the-diagonal)).
- **Wasser.** Landeinheiten waten durch flaches Wasser. Erzengel, Abaddon und die großen Elementare waten durch jede Tiefe. Mit der [Flussströmung](water-and-currents.md) von wkbai schiebt und verletzt fließendes Wasser die Einheiten darin, und sie schwimmen ans Ufer.
- **Gebäude und Mauern** versperren den Weg; ein offenes Torhaus lässt Einheiten durch. Einheiten versperren einander den Weg nicht: Sie gehen durcheinander hindurch und verteilen sich, wo sie anhalten.

## Wege <!-- #paths -->

- Rechtsklicke auf ein Ziel: Die Einheit sucht sich einen Weg um die Hindernisse. Ist der Ort nicht erreichbar, geht sie so nah heran, wie sie kann.
- Gruppen verteilen sich um das Ziel, statt sich auf einem Fleck zu drängen.
- **Wegpunkte:** Umschalttaste+Rechtsklick fügt einen Wegpunkt hinzu, Strg+Rechtsklick setzt einen an den Anfang ([Steuerung](../controls/index.md)).

![Eine Kolonne marschiert auf einer gepflasterten Straße an einem Wald vorbei](shot:mech-movement-road)

> **wkbai.** In dieser Version von wkbai werden die Geländelisten und Neigungsgrenzen der einzelnen Typen noch nicht angewandt: Alle Landeinheiten folgen denselben Regeln und klettern bis 45°, Belagerungsgeräte und Wagen dürfen in Wald und Fels, und Wasser über 1,5 m Tiefe hält alle außer Schiffe auf (auch Erzengel, Abaddon und die Elementare). Das wird dem Original angeglichen.

> **wkbai.** Die Wegsuche läuft auf mehreren Threads und ist viel schneller als im Original, sodass auch große Spiele flüssig bleiben. Mit den Jahreszeiten von wkbai bremst nasser und verschneiter Boden alle weiter, und über zugefrorene Flüsse kann man gehen ([Jahreszeiten und Wetter](seasons-weather.md#effects-on-play)). Mit der Flussströmung meiden Wege Wasser, das eine Einheit mitreißen oder verletzen würde ([Flussströmung und Schwimmen](water-and-currents.md#paths-and-the-ai)).
