---
title: Befestigter Turm
order: 10
translation-of: d2e8583d5591
---

# Befestigter Turm

<!-- gen:facts -->
```facts
blueprint: Unaligned Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| Festigkeit (Zustand des Gebäudes) | 400 |
| Fernkampfangriff | 15 pro Pfeil |
| Sichtweite | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Ein befestigter Turm ist ein Abschnitt einer befestigten Mauer, der zum Turm ausgebaut wurde ([Mauer zum befestigten Turm ausbauen](../upgrades/upgrade-to-unaligned-tower.md)). Truppen, die ihn besetzen, schießen heraus.

## Was es bewirkt <!-- #what-it-does -->

- **Besatzung:** 5 deiner Einheiten haben Platz, zu Fuß oder zu Pferd, auch Bauern (keine Belagerungsgeräte oder Karren). Wähle sie aus und klicke mit rechts auf das Gebäude ([Besetzen](../commands/garrison.md)).
- **Schießen:** Er schießt nur, solange jemand drin ist. Etwa alle 5 Sekunden schießt jeder Bogenschütze im Innern einen Pfeil ab. Andere Truppen finden Schutz, schießen aber nicht, bis du in der Kathedrale die [Armbrust](../upgrades/crossbow.md) erforscht hast: Von da an schießt jeder im Innern.
- **Reichweite und Schaden:** Die Reichweite entspricht der Sichtweite (19, etwa 95 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 15 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Befehle:** [Angreifen (Fort)](../commands/fort-attack.md) wählt ein Ziel in Reichweite; [Nicht schießen](../commands/hold-fire.md) stellt das Feuer ein, [Feuer frei](../commands/fire-at-will.md) eröffnet es wieder.
- **Verlassen:** [Besatzung herausschicken](../commands/ungarrison.md) lässt alle heraus, in einen Ring von 10 m um den Turm. Sinkt seine Festigkeit unter 10 %, laufen alle unverletzt heraus.
- **Aus einer Mauer gemacht:** Ein Turm ist ein Mauerabschnitt, den eine Forschung an diesem Abschnitt ausgebaut hat. Er versperrt den Weg wie die Mauer ringsum.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 400.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Entsteht aus:** [Mauer zum befestigten Turm ausbauen](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Angreifen (Fort)](../commands/fort-attack.md)
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Ein leerer Turm schießt nicht: Steck in jeden fünf Bogenschützen.
- Bau Türme an Ecken und neben Toren, wo sich die Angreifer drängen.
