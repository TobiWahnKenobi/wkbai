---
title: Gutshof
order: 10
translation-of: ceac2ce68c7e
---

# Gutshof

<!-- gen:icon -->
![Gutshof](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 750 Holz, 150 Gold |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Fernkampfangriff | 15 pro Pfeil |
| Reparaturkosten | 750 Holz, 150 Gold |
| Sichtweite | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Gutshof ist das Herz deiner Stadt. Er bildet Bauern aus und baut Karren, lagert Waren, schießt auf Angreifer, und bei ihm beginnen die meisten Partien. Baust du die Gebäude eines Weges, wächst er mit: zum Bergfried, dann zur Burg, dann zum Palast, jedes Mal stärker.

## Was es bewirkt <!-- #what-it-does -->

- **Eigene Bogenschützen:** Im Innern leben vier Bogenschützen. Etwa alle 5 Sekunden schießt jeder einen Pfeil ab. Die Reichweite entspricht der Sichtweite (10, etwa 50 m, von einer Anhöhe etwas mehr). Ziel sind nur feindliche Einheiten, nie Gebäude: immer die nächsten, je zwei Schüsse auf ein Ziel. Pfeile richten 15 Schaden an, mehr, wenn das Ziel tiefer steht (bis zum Doppelten), und die [Waffen der leichten Infanterie](../upgrades/light-infantry-iron-tipped-weapon.md) aus der Schmiede machen sie stärker.
- **Schutz für Bauern:** 50 Plätze. [Zuflucht (Glocke läuten)](../commands/ring-bell.md) schickt jeden Bauern in das nächste deiner Gebäude, das im Umkreis von 200 m noch Platz hat; [Zuflucht (Bauern zurückrufen)](../commands/recall-peasants.md) schickt sie zurück an die Arbeit, die sie verlassen haben. Soldaten kannst du nicht hineinschicken (nur Artos kann hinein). Nach der Forschung [Armbrust](../upgrades/crossbow.md) schießt jeder im Innern mit, auch die Bauern, die hier Schutz suchen.
- **Lagert Waren:** Bauern und Karren liefern hier ab, direkt in deinen Vorrat. Zerstört ein Feind das Gebäude, nimmt er sich einen Teil deines Vorrats ([Säcke und Verluste](../mechanics/resources.md#sacks-and-losses)).
- **Miliz:** [Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md) bewaffnet alle Bauern auf einmal; [Alle Milizionäre wieder zu Bauern machen](../commands/demob-all-militia.md) schickt sie zurück an die Arbeit.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 600.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Imperiale Burg](castle-celestial.md) oder Bau: [Heidnische Burg](castle-pagan.md) oder Bau: [Renaissance-Burg](castle-tech.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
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

- Lass ihn am Anfang der Partie fast ununterbrochen Bauern ausbilden.
- Läute die Glocke ([Zuflucht (Glocke läuten)](../commands/ring-bell.md)), wenn Plünderer kommen: Die Bauern verstecken sich und gehen wieder an die Arbeit, wenn du sie zurückrufst.
- Er schießt auch ohne Besatzung, aber nur vier Pfeile auf einmal: Gegen einen echten Angriff braucht er Soldaten um sich.
- [Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md) bewaffnet die ganze Stadt auf einmal; [Alle Milizionäre wieder zu Bauern machen](../commands/demob-all-militia.md) schickt sie zurück an die Arbeit.
- Für einen zweiten Gutshof brauchst du zuerst eine Burg.
