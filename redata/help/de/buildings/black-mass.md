---
title: Mondtempel
order: 10
translation-of: ca7867bc2683
---

# Mondtempel

<!-- gen:icon -->
![Mondtempel](game:interface/icons/buildings/blackmass.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Black Mass
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 800 Holz, 200 Gold |
| Bauzeit | 80 s |
| Festigkeit (Zustand des Gebäudes) | 1000 |
| Reparaturkosten | 800 Holz, 200 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Mondtempel bildet Erzdruiden aus. Hier erforschst du [Fomorer beschwören](../upgrades/sacrifice-for-the-formorians.md), die [Geisterarmee](../upgrades/ghost-army.md) und den [Zauber des Wahnsinns](../upgrades/charm-of-madness.md). Er macht aus deinem Bergfried die Heidnische Burg und schaltet die Halle der Krieger, das Arkanum und den Weidenmann frei.

## Was es bewirkt <!-- #what-it-does -->

- **Bildet aus:** Erzdruiden; erforscht werden hier die Fomorer, die Geisterarmee und der Zauber des Wahnsinns (siehe Liste unten).
- **Aufladung.** Der Tempel sammelt Kraft, 2 alle 1,9 Sekunden, bis höchstens 300 (von leer an etwa 5 Minuten). Der [Zauber des Wahnsinns](../commands/charm-of-madness.md) verbraucht alle 300.
- **Opfer:** Während hier ein Opfer läuft, wähle Bauern aus und klicke mit rechts auf den Tempel ([Opfer im Weidenmann](../commands/wickerman-sacrifice.md)). Jeder verbrannte Bauer verkürzt die Zeit um 10 Sekunden. [Fomorer beschwören](../upgrades/sacrifice-for-the-formorians.md) dauert 300 Sekunden.
- **Heidnische Burg:** Ist der Tempel fertig, wird dein Bergfried zur Heidnischen Burg.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 1000.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Heiliger Hain](temple.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Erzdruide](../units/arch-druid.md)
- **Forschung hier:** [Fomorer beschwören](../upgrades/sacrifice-for-the-formorians.md), [Geisterarmee](../upgrades/ghost-army.md), [Zauber des Wahnsinns](../upgrades/charm-of-madness.md)
- **Der Bau schaltet frei:** [Galeasse](../units/bombard-boat.md), [Arkanum](arcanum.md), [Halle der Krieger](hall-of-warriors.md), [Universität](university.md), [Der Weidenmann](wickerman.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Zauber des Wahnsinns](../commands/charm-of-madness.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Den [Zauber des Wahnsinns](../commands/charm-of-madness.md) wirkt nach der Forschung das Gebäude selbst.
