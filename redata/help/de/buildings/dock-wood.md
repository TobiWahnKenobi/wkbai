---
title: Hafen
order: 10
translation-of: 854aa0e022ec
---

# Hafen

<!-- gen:icon -->
![Hafen](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 200 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Hafen baut Schiffe: Koggen, die Truppen und Waren befördern, und Kriegsschiffe (Korsaren, Brander, Karacken, Galeassen). Er kann auch Nachschublinien über See oder über Land betreiben.

## Was es bewirkt <!-- #what-it-does -->

- **Baut Schiffe** (siehe Liste unten; [Schiffe](../mechanics/naval.md)).
- **Repariert Schiffe:** Ein beschädigtes Schiff wird in einem Hafen ausgebessert ([Reparieren (im Hafen)](../commands/docking.md)).
- **Nachschublinien:** Koggen bringen Waren von Hafen zu Hafen, Karren über Land ([Nachschublinien](../mechanics/naval.md#supply-routes)).
- **Nur ohne Computergeneräle:** Er wird nur angeboten, wenn kein Computergeneral mitspielt ([Häfen](../mechanics/naval.md#docks-only-without-ai-generals)).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 600.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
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
- **Bildet aus:** [Kogge](../units/cog.md), [Brander](../units/fire-boat.md), [Korsar](../units/arrow-boat.md), [Galeasse](../units/bombard-boat.md), [Karacke](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Nachschublinie übers Meer einrichten](../commands/set-up-oversea-supply-route.md)
- [Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md)
- [Nachschublinie aufheben](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Nur Karten mit Wasser brauchen einen.
- Mit [Nachschublinie übers Meer einrichten](../commands/set-up-oversea-supply-route.md) bringen Koggen Waren von weit her nach Hause.
