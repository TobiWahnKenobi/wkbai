---
title: Taverne
order: 10
translation-of: e369d7f7075f
---

# Taverne

<!-- gen:icon -->
![Taverne](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 200 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

In der Taverne heuerst du Söldner (kosten nur Gold, verbrauchen keine Nahrung) und Spione an. Sie braucht einen Laden.

## Was es bewirkt <!-- #what-it-does -->

- **Heuert an:** Söldner und Spione (siehe Liste unten). Söldner essen keine Nahrung.
- **Diplomatie:** Solange du eine Taverne besitzt, steht dir das Fenster „Weltdiplomatie“ offen: die Beziehungen aller zu allen ([Diplomatie](../mechanics/diplomacy.md#the-windows)).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 200.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 15 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Laden](shop-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Söldner](../units/mercenary.md), [Spion](../units/spy.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Spione finden](../commands/spy-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Heuere Söldner an, wenn deine Bauernhöfe keine weiteren Soldaten ernähren können.
