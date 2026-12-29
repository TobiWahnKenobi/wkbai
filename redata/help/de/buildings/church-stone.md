---
title: Kirche
order: 10
translation-of: 154c2afb317b
---

# Kirche

<!-- gen:icon -->
![Kirche](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 250 Holz |
| Bauzeit | 40 s |
| Festigkeit (Zustand des Gebäudes) | 500 |
| Reparaturkosten | 275 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Kirche ist das erste imperiale Gebäude: Sie bildet Priester aus, und Bauern und Soldaten finden in ihr Schutz. Mit ihrem Bau schlägst du den imperialen Weg ein: Heidnische Gebäude und Einheiten werden nicht mehr angeboten.

## Was es bewirkt <!-- #what-it-does -->

- **Gebet.** Bei jeder siebten Lieferung ruht sich ein Bauer aus; auf dem Rückweg besucht er im Umkreis von 50 m eine Kirche von dir oder einem Verbündeten, betet und trägt von da an 12 statt 10 ([Kirche und Maibaum](../mechanics/peasants-and-work.md#church-and-maypole)). Wählst du die Kirche aus, siehst du die 50 m.
- **Frömmigkeit.** Lass mit [Beten](../commands/pray-at-church.md) einen [Priester](../units/priest.md), [Bischof](../units/bishop.md) oder [Inquisitor](../units/inquisitor.md) in ihr beten: Bauern, die dort beten, tragen dann 13, 14 oder 15.
- **Schutz:** 20 Plätze für deine Einheiten. Sie schießen nicht heraus. Läutest du die Glocke, laufen Bauern hierher, wenn die Kirche das nächste Gebäude mit freiem Platz ist.
- **Bildet aus:** Priester.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 500.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 7,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Dorf](village-wood.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Priester](../units/priest.md)
- **Der Bau schaltet frei:** [Kloster](monastery.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Besatzung herausschicken](../commands/ungarrison.md)
- [Nahkämpfer herausschicken](../commands/ungarrison-hand-to-hand-units.md)
- [Priester finden](../commands/priest-locator.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Überleg es dir vor dem Bau: Sie versperrt dir den heidnischen Weg für den Rest der Partie.
- Bau sie nahe an den Arbeitsplätzen deiner Bauern, damit sie an ihrem Ruhetag daran vorbeikommen.
- Ein Bischof, der dort betet, bringt für jeden Bauern, der sie besucht, zwei Waren mehr pro Gang.
- Schaltet das Kloster frei.
