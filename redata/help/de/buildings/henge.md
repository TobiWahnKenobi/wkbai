---
title: Steinkreis
order: 10
translation-of: 9362dd3c3945
---

# Steinkreis

<!-- gen:icon -->
![Steinkreis](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 400 Holz |
| Bauzeit | 40 s |
| Festigkeit (Zustand des Gebäudes) | 300 |
| Reparaturkosten | 375 Holz, 75 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Steinkreis ist der heidnische Ort der Macht, errichtet von einer Hohepriesterin. Er bringt Schnatternde Horde, Sukkuben, Spinnendämonen, Fomorische Bestien, Todeswürmer und den Behemoth hervor.

## Was es bewirkt <!-- #what-it-does -->

- **Gebaut** nur von einer [Hohepriesterin](../units/high-priestess.md).
- **Bringt** die heidnischen Kreaturen **hervor** (siehe Liste unten).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 300. Schwach: Versteck ihn hinter deiner Stadt.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Hohepriesterin](../units/high-priestess.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Heiliger Hain](temple.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Schnatternde Horde](../units/gibbering-horde.md), [Sukkubus](../units/succubus.md), [Spinnendämon](../units/horde-spewer.md), [Fomorische Bestie](../units/rock-thrower.md), [Todeswurm](../units/infernal-engine.md), [Behemoth](../units/behemoth.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Sukkuben finden](../commands/succubi-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bilde zuerst im Heiligen Hain eine Hohepriesterin aus: Nur sie kann ihn bauen.
