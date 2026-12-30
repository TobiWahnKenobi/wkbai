---
title: Fort
order: 10
translation-of: 10908c932ed4
---

# Fort

<!-- gen:icon -->
![Fort](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 700 Holz, 70 Gold |
| Bauzeit | 40 s |
| Festigkeit (Zustand des Gebäudes) | 400 |
| Fernkampfangriff | 15 pro Pfeil |
| Reparaturkosten | 700 Holz, 70 Gold |
| Sichtweite | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Fort ist ein hölzerner Stützpunkt für zehn Mann. Ist es besetzt, schießt es auf Feinde ringsum und füllt die Munition deiner Bogenschützen auf. Es braucht die Forschung [Fort](../upgrades/fort-wood.md) im Gildenhaus und eine Kaserne und lässt sich in Stein zur [Heiligen Festung](fort-stone.md) ausbauen.

## Was es bewirkt <!-- #what-it-does -->

- **Besatzung:** 10 deiner Einheiten haben Platz, zu Fuß oder zu Pferd, auch Bauern (keine Belagerungsgeräte oder Karren). Wähle sie aus und klicke mit rechts auf das Gebäude ([Besetzen](../commands/garrison.md)).
- **Schießen:** Geschossen wird nur, solange jemand drin ist. Etwa alle 5 Sekunden schießt jeder Bogenschütze im Innern einen Pfeil und jeder Musketier eine Kugel ab (25 Schaden). Andere Truppen finden Schutz, schießen aber nicht, bis du in der Kathedrale die [Armbrust](../upgrades/crossbow.md) erforscht hast: Von da an schießt jeder im Innern.
- **Reichweite und Schaden:** Die Reichweite entspricht der Sichtweite (18, etwa 90 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 15 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Befehle:** [Angreifen (Fort)](../commands/fort-attack.md) wählt ein Ziel in Reichweite; [Nicht schießen](../commands/hold-fire.md) stellt das Feuer ein, [Feuer frei](../commands/fire-at-will.md) eröffnet es wieder.
- **Verlassen:** [Besatzung herausschicken](../commands/ungarrison.md) lässt alle heraus, in einen Ring von 10 m um das Gebäude; [Nahkämpfer herausschicken](../commands/ungarrison-hand-to-hand-units.md) nur die, die nicht schießen. Sinkt die Festigkeit unter 10 %, laufen alle unverletzt heraus.
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.
- **Ausbau:** [Zur Heiligen Festung ausbauen](../upgrades/upgrade-to-stone-fort.md) nach [Schild Gottes](../upgrades/masonry.md): 20 Plätze, Festigkeit 900.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 400.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 7,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
- **Entsteht aus:** [Wachturm zum Fort ausbauen](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Fort](../upgrades/fort-wood.md)
- Bau: [Kaserne](barracks-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Forschung hier:** [Zur Heiligen Festung ausbauen](../upgrades/upgrade-to-stone-fort.md)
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

- Besetze es mit Bogenschützen oder Musketieren: Andere Truppen finden nur Schutz (bis du die Armbrust erforscht hast).
- Zehn Bogenschützen bedeuten alle 5 Sekunden zehn Pfeile auf fünf Ziele.
- Bogenschützen und Belagerungsgeräten, die neben ihm kämpfen, geht die Munition nicht aus.
- [Zur Heiligen Festung ausbauen](../upgrades/upgrade-to-stone-fort.md) nach [Schild Gottes](../upgrades/masonry.md).
