---
title: Imperiale Burg
order: 10
translation-of: 0106a9ea8a34
---

# Imperiale Burg

<!-- gen:facts -->
```facts
blueprint: Castle_Celestial
```

<!-- facts:static -->
| | |
|---|---|
| Festigkeit (Zustand des Gebäudes) | 2000 |
| Fernkampfangriff | 15 pro Pfeil |
| Reparaturkosten | 750 Holz, 150 Gold |
| Sichtweite | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Imperiale Burg ist die dritte Ausbaustufe deines Gutshofs. Der Bergfried wird von selbst zu dieser Burg, wenn du eine Kathedrale fertigstellst. Sie hat Festigkeit 2000 und öffnet die dritte Forschungsstufe in der Schmiede; mit einer Burg darfst du auch einen weiteren Gutshof bauen.

## Was es bewirkt <!-- #what-it-does -->

- **Eigene Bogenschützen:** Im Innern leben vier Bogenschützen. Etwa alle 5 Sekunden schießt jeder einen Pfeil ab. Die Reichweite entspricht der Sichtweite (10, etwa 50 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 15 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Schutz für Bauern:** 50 Plätze. [Zuflucht (Glocke läuten)](../commands/ring-bell.md) schickt jeden Bauern in das nächste deiner Gebäude, das im Umkreis von 200 m noch Platz hat; [Zuflucht (Bauern zurückrufen)](../commands/recall-peasants.md) schickt sie zurück an die Arbeit, die sie verlassen haben. Soldaten kannst du nicht hineinschicken (nur Artos kann hinein). Nach der Forschung [Armbrust](../upgrades/crossbow.md) schießt jeder im Innern mit, auch die Bauern, die hier Schutz suchen.
- **Lagert Waren:** Bauern und Karren liefern hier ab, direkt in deinen Vorrat. Zerstört ein Feind das Gebäude, nimmt er sich einen Teil deines Vorrats ([Säcke und Verluste](../mechanics/resources.md#sacks-and-losses)).
- **Miliz:** [Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md) bewaffnet alle Bauern auf einmal; [Alle Milizionäre wieder zu Bauern machen](../commands/demob-all-militia.md) schickt sie zurück an die Arbeit.
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.
- **Kurz vor dem Fall:** Sinkt die Festigkeit unter 10 %, laufen alle unverletzt heraus.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 2000.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 0,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Entsteht aus:** Bau: [Kathedrale](cathedral-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
- **Der Bau schaltet frei:** [Gutshof](manor.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Angreifen (Fort)](../commands/fort-attack.md)
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Zuflucht (Glocke läuten)](../commands/ring-bell.md)
- [Zuflucht (Bauern zurückrufen)](../commands/recall-peasants.md)
- [Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md)
- [Alle Milizionäre wieder zu Bauern machen](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Mit [Zuflucht (Glocke läuten)](../commands/ring-bell.md) bringst du deine Bauern bei einem Überfall in Sicherheit.
- Ein zweiter [Gutshof](manor.md) an anderer Stelle ist ein weiterer Ort, um Bauern auszubilden und Waren zu lagern; er verteilt auch deinen Vorrat, sodass dich der Verlust eines Hauptquartiers weniger kostet.
