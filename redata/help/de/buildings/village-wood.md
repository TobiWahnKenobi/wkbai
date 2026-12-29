---
title: Dorf
order: 10
translation-of: 9fa1cdefa5c0
---

# Dorf

<!-- gen:icon -->
![Dorf](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz |
| Bauzeit | 30 s |
| Festigkeit (Zustand des Gebäudes) | 400 |
| Reparaturkosten | 300 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Dorf ist eine kleine Bauernsiedlung abseits des Gutshofs. Es bildet Bauern aus und baut Karren, nimmt Waren aus der Umgebung an und schickt sie mit dem Karren nach Hause. Die meisten anderen Gebäude brauchen zuerst ein Dorf.

## Was es bewirkt <!-- #what-it-does -->

- **Lager:** Bauern, die in der Nähe arbeiten, liefern hier ab, statt nach Hause zu laufen. Die Waren bleiben im eigenen Lager des Dorfes.
- **Karren:** Ist das Dorf fertig, schickt ihm der nächste Gutshof kostenlos einen [Karren](../units/cart.md). Der Karren bringt bis zu 500 auf einmal in deinen Vorrat ([tragen und abliefern](../mechanics/resources.md#carrying-and-delivering)).
- **Bildet aus:** Bauern; baut auch Karren.
- **Verluste:** Wird es zerstört, während Waren darin liegen, bleiben sie als Säcke am Boden, die die Bauern jedes Spielers aufheben können.
- **Nachschublinie:** [Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md) legt eine Karrenroute fest.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 400.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 15 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
- **Entsteht aus:** Bau: [Imperiale Burg](castle-celestial.md), Bau: [Heidnische Burg](castle-pagan.md), Bau: [Renaissance-Burg](castle-tech.md), Bau: [Imperialer Bergfried](keep-celestial.md), Bau: [Heidnischer Bergfried](keep-pagan.md), Bau: [Renaissance-Bergfried](keep-tech.md), Bau: [Gutshof](manor.md), Bau: [Imperialer Palast](palace-celestial.md), Bau: [Heidnischer Palast](palace-pagan.md), Bau: [Renaissance-Palast](palace-tech.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bauer](../units/peasant.md), [Karren](../units/cart.md)
- **Der Bau schaltet frei:** [Kaserne](barracks-stone.md), [Kirche](church-stone.md), [Hafen](dock-wood.md), [Gildenhaus](guildhall-stone.md), [Maibaum](maypole.md), [Laden](shop-stone.md), [Ställe](stables.md), [Normaler Bauernhof](standard-farm.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Nachschublinie über Land einrichten](../commands/set-up-overland-supply-route.md)
- [Nachschublinie aufheben](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bau Dörfer neben gutes Ackerland, Wälder oder Minen, um Wege zu sparen.
- Karren bringen die Waren des Dorfes in deinen Vorrat: Schütze die Straße.
- Lass ein Dorf fern der Heimat nicht volllaufen: Fällt es, ist sein Inhalt an den Feind verloren.
- Schaltet Bauernhof, Kaserne, Ställe, Kirche, Maibaum, Gildenhaus, Laden und Hafen frei.
