---
title: Heilige Festung
order: 10
translation-of: efe8843ca555
---

# Heilige Festung

<!-- gen:icon -->
![Heilige Festung](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 1000 Holz, 150 Gold |
| Bauzeit | 60 s |
| Festigkeit (Zustand des Gebäudes) | 900 |
| Fernkampfangriff | 20 pro Pfeil |
| Reparaturkosten | 1000 Holz, 150 Gold |
| Sichtweite | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Heilige Festung ist der stärkste einzeln stehende Stützpunkt: Festigkeit 900, Platz für 20 Mann und die größte Reichweite aller Gebäude (Sichtweite 23). Sie braucht [Schild Gottes](../upgrades/masonry.md) und wird auf dem heidnischen Weg nicht angeboten.

## Was es bewirkt <!-- #what-it-does -->

- **Besatzung:** 20 deiner Einheiten haben Platz, zu Fuß oder zu Pferd, auch Bauern (keine Belagerungsgeräte oder Karren). Wähle sie aus und klicke mit rechts auf das Gebäude ([Besetzen](../commands/garrison.md)).
- **Schießen:** Geschossen wird nur, solange jemand drin ist. Etwa alle 5 Sekunden schießt jeder Bogenschütze im Innern einen Pfeil und jeder Musketier eine Kugel ab (30 Schaden). Andere Truppen finden Schutz, schießen aber nicht, bis du in der Kathedrale die [Armbrust](../upgrades/crossbow.md) erforscht hast: Von da an schießt jeder im Innern.
- **Reichweite und Schaden:** Die Reichweite entspricht der Sichtweite (23, etwa 115 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 20 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Befehle:** [Angreifen (Fort)](../commands/fort-attack.md) wählt ein Ziel in Reichweite; [Nicht schießen](../commands/hold-fire.md) stellt das Feuer ein, [Feuer frei](../commands/fire-at-will.md) eröffnet es wieder.
- **Verlassen:** [Besatzung herausschicken](../commands/ungarrison.md) lässt alle heraus, in einen Ring von 10 m um das Gebäude; [Nahkämpfer herausschicken](../commands/ungarrison-hand-to-hand-units.md) nur die, die nicht schießen. Sinkt die Festigkeit unter 10 %, laufen alle unverletzt heraus.
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 900.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 1 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
- **Entsteht aus:** [Zur Heiligen Festung ausbauen](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Schild Gottes](../upgrades/masonry.md)
- [Fort](../upgrades/fort-wood.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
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

- Füll sie mit Bogenschützen oder Musketieren: Zwanzig Schützen geben alle 5 Sekunden zwanzig Schüsse ab.
- Mit der Forschung [Armbrust](../upgrades/crossbow.md) schießt jeder im Innern, nicht nur Bogenschützen.
- Bau sie dort, wo sich deine Armeen sammeln: Sie füllt ihre Munition auf.
