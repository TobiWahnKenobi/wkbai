---
title: Normaler Bauernhof
order: 10
translation-of: 4dd7492659b8
---

# Normaler Bauernhof

<!-- gen:icon -->
![Normaler Bauernhof](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 50 Holz |
| Bauzeit | 15 s |
| Festigkeit (Zustand des Gebäudes) | 100 |
| Reparaturkosten | 50 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Vom Bauernhof kommt deine Nahrung. Bauern bestellen seine Felder; jeder Soldat isst Nahrung, und so bestimmt die Zahl der Feldarbeiter, wie groß deine Armee sein kann. Fruchtbares Land gibt mehr, karges weniger.

## Was es bewirkt <!-- #what-it-does -->

- **Ein Feldarbeiter.** Auf einem Bauernhof arbeitet immer nur ein Bauer; ein zweiter geht zum nächsten freien Bauernhof.
- **Der Boden entscheidet.** Auf fruchtbarem Boden wird er zum Fruchtbaren Bauernhof (1,5 Nahrung pro Hackenschlag), auf kargem zum Kargen Bauernhof (0,5) ([Bauernhöfe und der Boden](../mechanics/resources.md#farms-and-the-ground)).
- **Versorgung der Armee.** Jeder Feldarbeiter deckt 4 vom Nahrungsverbrauch deiner Armee, nach der Landwirtschaftsforschung mehr ([Versorgung mit Nahrung](../mechanics/population-and-food.md#the-food-support)).
- **Mühlen.** Eine [Windmühle](windmill.md) im Umkreis von 40 m am Heimweg des Feldarbeiters verdoppelt seine Last. Wählst du einen Bauernhof aus, siehst du die Reichweite deiner Windmühlen.
- **Pfeile fliegen darüber hinweg:** Er hält keine Geschosse auf.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 100. Felder sind leicht niederzubrennen und leicht zu ersetzen.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 20 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Dorf](village-wood.md)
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

- Achte auf deinen Nahrungsverbrauch: Eine neue Einheit, mit der du mehr verbrauchst, als du erzeugst, wird abgelehnt, oder du wirst gewarnt.
- Mit der Landwirtschaftsforschung im Gildenhaus ([Schwerer Pflug](../upgrades/heavy-plough.md), [Pferdegeschirr](../upgrades/horse-harness.md), [Fruchtfolge](../upgrades/crop-rotation.md)) ernährt jeder Feldarbeiter mehr.
