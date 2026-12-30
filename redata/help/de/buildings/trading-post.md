---
title: Handelsposten
order: 10
translation-of: a1f4debab25c
---

# Handelsposten

<!-- gen:icon -->
![Handelsposten](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 175 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 500 |
| Reparaturkosten | 175 Holz |
| Sichtweite | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Im Handelsposten heuerst du Späher, Barbaren und die Barbaren der Vandavar an; er bietet auch die Forschung [Gemeinsame Sicht](../upgrades/reconnaissance.md). Er sieht weit (Sichtweite 30).

## Was es bewirkt <!-- #what-it-does -->

- **Handel:** [Händler](../units/merchant.md) laden an einem Handelsposten Waren (1 alle 2 Sekunden, bis zu 10) und bringen sie zu einem Dorf, einem Lagerhaus oder einem Gutshof (auch Bergfried, Burg oder Palast). Jede Fahrt bringt Gold: Waren × Entfernung ÷ 400, dazu Entfernung ÷ 50, dazu 50, wenn der Handelsposten einem Feind gehört.
- **Tribute:** Solange du einen besitzt, kannst du anderen Spielern Nahrung, Material oder Gold schicken ([Tribute](../mechanics/diplomacy.md#tributes)).
- **Ausguck:** Er sieht weit (Sichtweite 30, etwa 150 m).
- **Heuert an:** Späher, Barbaren und die Barbaren der Vandavar; bietet auch [Gemeinsame Sicht](../upgrades/reconnaissance.md).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 500.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 15 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Späher](../units/scout.md), [Barbar](../units/barbarian.md), [Barbar der Vandavar](../units/vandavar.md)
- **Forschung hier:** [Gemeinsame Sicht](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Späher finden](../commands/scout-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Ein billiger Weg, früh einen Späher loszuschicken.
- Je weiter der Handelsposten vom Ziel der Händler entfernt ist, desto mehr bringt jede Fahrt: Bei 400 m ist eine volle Ladung etwa 18 Gold wert.
- Barbaren und die Barbaren der Vandavar brauchen die heidnischen Gebäude (Maibaum, Heiliger Hain).
