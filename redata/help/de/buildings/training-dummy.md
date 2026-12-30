---
title: Übungspuppe
order: 10
translation-of: 914e99359741
---

# Übungspuppe

<!-- gen:icon -->
![Übungspuppe](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 50 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 50 |
| Reparaturkosten | 50 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

An der Übungspuppe üben Soldaten ohne Kampf: Einheiten, die du zum [Üben](../commands/train.md) hinschickst, schlagen auf sie ein und sammeln langsam [Erfahrung](../mechanics/experience.md). Sie braucht eine Kaserne und kostet nur 50 Holz.

## Was es bewirkt <!-- #what-it-does -->

- **Vier auf einmal.** Eine Puppe hat vier Plätze, zwei vorn und zwei hinten. Eine fünfte Einheit geht weiter zur nächsten Puppe mit freiem Platz im Umkreis von 350 m, ob deine oder die eines Verbündeten; ist keine frei, wartet sie bei der, die du angeklickt hast.
- **Wie viel.** Jeder Schlag bringt 0,0025 Erfahrung. Das Üben endet bei der **Hälfte** des Höchstwerts der Einheit: 0,375 bei den einfachen frühen Truppen (150 Schläge), 0,5 bei den meisten anderen (200 Schläge). Dann hört die Einheit von selbst auf und meldet, dass ihre Ausbildung abgeschlossen ist.
- **Wer.** Die meisten Soldaten, zu Fuß und zu Pferd: Bogenschützen, Speerkämpfer, Waffenknechte, Ritter, Reiter, Musketiere, Späher, Söldner, die heidnischen Truppen. Bauern, Miliz, Geistliche und Belagerungsgeräte können nicht üben.
- **Die Schaltfläche „Üben“** erscheint bei deinen Soldaten, sobald du eine Puppe besitzt. Eine Formation, die du zum Üben schickst, löst sich auf, und ihre Mitglieder üben einzeln.
- **Gleich nach der Ausbildung.** Setz den Sammelpunkt eines Gebäudes auf eine Puppe: Neue Rekruten fangen an zu üben, sobald sie herauskommen.
- **Was es bringt.** Erfahrung schlägt ihren Anteil auf jeden Hieb im Nahkampf auf (bei 0,5 um die Hälfte mehr) und lässt Schüsse näher am Ziel einschlagen ([Erfahrung](../mechanics/experience.md#what-it-does)).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 50.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 15 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md), [Sappeur](../units/sapper.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kaserne](barracks-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bau zwei oder drei neben die Kaserne und setz den Sammelpunkt der Kaserne auf eine davon.
- Lass auch Kavallerie üben: Ritter und Reiter gewinnen genauso viel wie Fußsoldaten.
- Die Puppe bringt eine Einheit nur bis zur Hälfte; die restliche Erfahrung muss aus der Schlacht kommen.
- Die Puppe eines Verbündeten taugt auch für deine Truppen.
