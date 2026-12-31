---
title: Laden
order: 10
translation-of: a5531b0b04ec
---

# Laden

<!-- gen:icon -->
![Laden](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 300 |
| Reparaturkosten | 100 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Im Laden werden aus Waren Gold. Bauern und Händler gehen dorthin, um zu handeln.

## Was es bewirkt <!-- #what-it-does -->

- **Ein Ladenbetreiber.** Immer nur ein Bauer handelt dort ([Im Laden handeln](../commands/shop.md)); schickst du weitere hin, suchen sie sich einen freien Laden.
- **Aus Material wird Gold.** Jede Runde nimmt 1 Material aus deinem Vorrat und macht daraus 0,28 Gold ([Gold](../mechanics/resources.md#gold)). Ein [Händler](../units/merchant.md) als Ladenbetreiber bringt um die Hälfte mehr ein.
- **Bank.** Steht eine [Bank](bank.md) im Umkreis von 60 m am Weg des Ladenbetreibers, ist das Gold 1,5-mal so viel wert. Wählst du einen Laden aus, siehst du deine Banken.
- Er hört auf, wenn dein Material zu Ende geht.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 300.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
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
- **Der Bau schaltet frei:** [Taverne](tavern-wood.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Handel im Laden anhalten](../commands/pause-shopping.md)
- [Weiter im Laden handeln](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Handel im Laden anhalten](../commands/pause-shopping.md) und [Weiter im Laden handeln](../commands/continue-shopping.md) unterbrechen den Handel und setzen ihn fort, falls du das Material selbst brauchst.
- Bau mehrere Läden um eine Bank.
- Ein Laden schaltet die Taverne frei.
