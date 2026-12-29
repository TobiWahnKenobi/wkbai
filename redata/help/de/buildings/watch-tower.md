---
title: Wachturm
order: 10
translation-of: f804f876f2a9
---

# Wachturm

<!-- gen:icon -->
![Wachturm](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 400 Holz |
| Bauzeit | 15 s |
| Festigkeit (Zustand des Gebäudes) | 150 |
| Fernkampfangriff | 18 pro Pfeil |
| Reparaturkosten | 400 Holz |
| Sichtweite | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Wachturm ist ein einzeln stehender Ausguck aus Holz. Er sieht weit, warnt dich vor Feinden und schießt auf sie, wenn Truppen darin sind. Er braucht eine Kaserne und lässt sich zu einem [Fort](fort-wood.md) ausbauen.

## Was es bewirkt <!-- #what-it-does -->

- **Besatzung:** 5 deiner Einheiten haben Platz, zu Fuß oder zu Pferd, auch Bauern (keine Belagerungsgeräte oder Karren). Wähle sie aus und klicke mit rechts auf das Gebäude ([Besetzen](../commands/garrison.md)).
- **Schießen:** Geschossen wird nur, solange jemand drin ist. Etwa alle 5 Sekunden schießt jeder Bogenschütze im Innern einen Pfeil und jeder Musketier eine Kugel ab (28 Schaden). Andere Truppen finden Schutz, schießen aber nicht, bis du in der Kathedrale die [Armbrust](../upgrades/crossbow.md) erforscht hast: Von da an schießt jeder im Innern.
- **Reichweite und Schaden:** Die Reichweite entspricht der Sichtweite (15, etwa 75 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 18 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Befehle:** [Angreifen (Fort)](../commands/fort-attack.md) wählt ein Ziel in Reichweite; [Nicht schießen](../commands/hold-fire.md) stellt das Feuer ein, [Feuer frei](../commands/fire-at-will.md) eröffnet es wieder.
- **Verlassen:** [Besatzung herausschicken](../commands/ungarrison.md) lässt alle heraus, in einen Ring von 10 m um das Gebäude; [Nahkämpfer herausschicken](../commands/ungarrison-hand-to-hand-units.md) nur die, die nicht schießen. Sinkt die Festigkeit unter 10 %, laufen alle unverletzt heraus.
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.
- **Ausguck:** Er warnt dich wie ein Späher, wenn er Feinde entdeckt.
- **Ausbau:** [Wachturm zum Fort ausbauen](../upgrades/upgrade-to-wooden-fort.md) macht aus ihm ein [Fort](fort-wood.md) (10 Plätze, mehr Festigkeit), sobald im Gildenhaus das [Fort](../upgrades/fort-wood.md) erforscht ist.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 150. Schwach für einen Stützpunkt: Ein paar Treffer von Belagerungsgeräten bringen ihn zu Fall.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 7,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kaserne](barracks-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Forschung hier:** [Wachturm zum Fort ausbauen](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Angreifen (Fort)](../commands/fort-attack.md)
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nahkämpfer herausschicken](../commands/ungarrison-hand-to-hand-units.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Ein leerer Wachturm schießt nicht. Steck fünf Bogenschützen hinein.
- Stell an jeden Zugang zu einem abgelegenen Dorf einen: Seine Warnung verschafft dir Zeit.
- Bau ihn auf eine Anhöhe: Er sieht und schießt weiter, und seine Pfeile treffen härter.
- [Wachturm zum Fort ausbauen](../upgrades/upgrade-to-wooden-fort.md) nach der Fort-Forschung im Gildenhaus.
