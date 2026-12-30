---
title: Palisade
order: 10
translation-of: e7ef95f71f2a
---

# Palisade

<!-- gen:icon -->
![Palisade](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 30 Holz |
| Bauzeit | 5 s |
| Festigkeit (Zustand des Gebäudes) | 100 |
| Reparaturkosten | 30 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Palisade ist die erste Mauer: ein Holzzaun, billig (30 Holz) und schnell gebaut, aber schwach (Festigkeit 100). Nach dem [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md) baust du stattdessen Steinmauern.

## Was es bewirkt <!-- #what-it-does -->

- **Wächst mit der Stadt.** Jedes neue Stadtgebäude schiebt die Palisade um sich herum nach außen ([ein Gebäude platzieren](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Versperrt den Weg:** Feinde müssen durchbrechen oder durch ein Tor hereinkommen.
- **Wird zu Stein** nach dem [Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 100.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 30 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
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
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Zieh mit der rechten Maustaste eine Linie davon; zieh von der Linie weg, um um eine Ecke zu bauen ([eine Mauer ziehen](../controls/building-placement.md#laying-a-wall)).
- Setz ein [Torhaus](stockade-gatehouse-closed.md) in die Linie, damit deine eigenen Einheiten hindurchkommen.
- Sie brennt leicht: Erforsche die Steinmauer, bevor der Feind Brandpfeile hat.
