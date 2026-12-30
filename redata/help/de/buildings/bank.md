---
title: Bank
order: 10
translation-of: 485136cd4ac9
---

# Bank

<!-- gen:icon -->
![Bank](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 600 Holz |
| Bauzeit | 60 s |
| Festigkeit (Zustand des Gebäudes) | 300 |
| Reparaturkosten | 600 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Bank ist ein spätes Wirtschaftsgebäude der Renaissance. Sie kostet 600 Holz, braucht ein Observatorium und wird nicht mehr angeboten, sobald du einen reinen Weg einschlägst (Statue des Erzengels oder Weidenmann).

## Was es bewirkt <!-- #what-it-does -->

- **Mehr Gold aus den Läden.** Ein Ladenbetreiber, der im Umkreis von 60 m an ihr vorbeikommt, erhält für seinen Handel 1,5-mal so viel Gold ([Gold](../mechanics/resources.md#gold)). Wählst du die Bank aus, siehst du die 60 m.
- Allein bewirkt sie nichts: Sie braucht Läden um sich herum.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 300.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 7,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Observatorium](observatory.md)
- Nicht auf den reinen Wegen: Die Schaltfläche verschwindet, sobald du eines dieser Gebäude baust: [Statue des Erzengels](michael-statue.md) oder [Der Weidenmann](wickerman.md).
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

- Sie hält wenig aus (Festigkeit 300): Bau sie innerhalb deiner Mauern.
- Stell sie in die Mitte eines Rings aus Läden.
