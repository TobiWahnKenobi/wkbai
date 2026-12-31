---
title: Halle der Krieger
order: 10
translation-of: d8bf9687c1eb
---

# Halle der Krieger

<!-- gen:icon -->
![Halle der Krieger](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 50 Gold |
| Bauzeit | 80 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 400 Holz, 50 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Halle der Krieger bildet das heidnische Fußvolk aus: Kriegerinnen der Morgenröte, Jägerinnen und Krieger der Sonne, später auch die Untote Legion. Sie braucht einen Mondtempel und wird auf dem imperialen Weg nicht angeboten.

## Was es bewirkt <!-- #what-it-does -->

- **Bildet aus:** die heidnischen Fußsoldaten (siehe Liste unten).
- **Sammelpunkt:** Setz ihn auf eine [Übungspuppe](training-dummy.md), und neue Krieger fangen sofort an zu üben.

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
- Bau: [Mondtempel](black-mass.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Kriegerin der Morgenröte](../units/pagan-spearwoman.md), [Jägerin der Morgenröte](../units/pagan-archer.md), [Jägerin der Sonne](../units/pagan-archer-upgrade.md), [Krieger der Sonne](../units/pagan-pikeman.md), [Untote Legion](../units/undead-legion.md)
- **Der Bau schaltet frei:** [Jägerin der Morgenröte](../units/pagan-archer.md), [Kriegerin der Morgenröte](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Sie braucht den Mondtempel: Schütze auch ihn, denn er macht außerdem deine Burg.
