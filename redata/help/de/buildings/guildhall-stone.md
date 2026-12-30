---
title: Gildenhaus
order: 10
translation-of: f769ea00f5da
---

# Gildenhaus

<!-- gen:icon -->
![Gildenhaus](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Im Gildenhaus lernt die Stadt ihr Handwerk. Hier erforschst du bessere Landwirtschaft, hölzerne Forts, Brandpfeile und die Ausbaustufen der Mauer, und es schaltet Schmiede, Lagerhaus, Windmühle und Sägewerk frei.

## Was es bewirkt <!-- #what-it-does -->

- **Forschung:** Landwirtschaft (jeder Feldarbeiter ernährt mehr), das Fort, Brandpfeile und die drei Ausbaustufen der Mauer (siehe Liste unten).
- **Schaltet frei:** Schmiede, Lagerhaus, Windmühle und Sägewerk.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 600.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 2,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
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
- **Forschung hier:** [Pferdegeschirr](../upgrades/horse-harness.md), [Schwerer Pflug](../upgrades/heavy-plough.md), [Fruchtfolge](../upgrades/crop-rotation.md), [Fort](../upgrades/fort-wood.md), [Brandpfeile](../upgrades/flaming-arrow.md), [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md), [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md), [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md)
- **Der Bau schaltet frei:** [Schmiede](blacksmith.md), [Sägewerk](sawmill.md), [Lagerhaus](warehouse-stone.md), [Windmühle](windmill.md), [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bau es früh: Fast jedes spätere Wirtschaftsgebäude braucht es.
- Die Mauerforschung läuft der Reihe nach: erst der [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md), dann der [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md), dann der [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md).
