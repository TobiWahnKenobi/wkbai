---
title: Maibaum
order: 10
translation-of: 1adf2ed8a6d9
---

# Maibaum

<!-- gen:icon -->
![Maibaum](game:interface/icons/buildings/Pagan_Maypole.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Maypole
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 150 Holz |
| Bauzeit | 30 s |
| Festigkeit (Zustand des Gebäudes) | 200 |
| Reparaturkosten | 150 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Maibaum ist das erste heidnische Gebäude. Er schaltet Barbaren und den Heiligen Hain frei. Mit seinem Bau schlägst du den heidnischen Weg ein: Imperiale Gebäude und Einheiten werden nicht mehr angeboten.

## Was es bewirkt <!-- #what-it-does -->

- **Tanz.** Bei jeder siebten Lieferung ruht sich ein Bauer aus; auf dem Rückweg besucht er im Umkreis von 50 m einen Maibaum von dir oder einem Verbündeten, tanzt und arbeitet von da an auf dem Feld 1,5-mal so schnell ([Kirche und Maibaum](../mechanics/peasants-and-work.md#church-and-maypole)). Wählst du den Maibaum aus, siehst du die 50 m.
- **Schaltet frei:** Barbaren und den Heiligen Hain.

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
- Bau: [Dorf](village-wood.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Der Bau schaltet frei:** [Barbar](../units/barbarian.md), [Heiliger Hain](temple.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Überleg es dir vor dem Bau: Er versperrt dir den imperialen Weg für den Rest der Partie.
- Stell ihn zwischen deine Bauernhöfe: Der Tanz hilft den Feldarbeitern am meisten.
