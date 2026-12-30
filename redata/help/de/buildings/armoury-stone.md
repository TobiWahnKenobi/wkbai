---
title: Waffenkammer
order: 10
translation-of: 48c1c23307fa
---

# Waffenkammer

<!-- gen:icon -->
![Waffenkammer](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 50 Gold |
| Bauzeit | 70 s |
| Festigkeit (Zustand des Gebäudes) | 800 |
| Reparaturkosten | 300 Holz, 50 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Waffenkammer bildet Sappeure aus und baut Belagerungsgeräte (Mangonels, Bombarden, Sprengkarren und auf dem imperialen Weg Kriegselefanten). Sie braucht eine Kaserne.

## Was es bewirkt <!-- #what-it-does -->

- **Bildet aus:** Sappeure und Belagerungsgeräte (siehe Liste unten).
- **Forschung:** [Sprengmine](../upgrades/explosive-mine.md); damit können Sappeure [Sprengminen](explosive-mine.md) vergraben.
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 800.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kaserne](barracks-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Sappeur](../units/sapper.md), [Mangonel](../units/mangonel.md), [Bombarde](../units/bombard.md), [Imperialer Kriegselefant](../units/war-elephant.md), [Sprengkarren](../units/explosive-cart.md)
- **Forschung hier:** [Sprengmine](../upgrades/explosive-mine.md)
- **Der Bau schaltet frei:** [Karacke](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Sappeure finden](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bilde hier Sappeure aus, die im Feld Rammböcke, Belagerungstürme und Triboke bauen.
- Belagerungsgeräte, die neben ihr stehen, füllen ihre Munition auf.
- Erforsche hier die [Sprengmine](../upgrades/explosive-mine.md).
