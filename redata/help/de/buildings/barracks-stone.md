---
title: Kaserne
order: 10
translation-of: 7d6ac3918cf0
---

# Kaserne

<!-- gen:icon -->
![Kaserne](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 50 s |
| Festigkeit (Zustand des Gebäudes) | 600 |
| Reparaturkosten | 200 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Kaserne bildet Fußsoldaten aus: Bogenschützen und Speerkämpfer von Anfang an, später Waffenknechte, Imperiale Pikeniere, Imperiale Bogenschützen und Musketiere, je nachdem, was du erforschst. Sie schaltet außerdem die Waffenkammer, die Übungspuppe, den Wachturm und das Fort frei.

## Was es bewirkt <!-- #what-it-does -->

- **Bildet aus:** Fußsoldaten, einen nach dem anderen aus der Warteschlange (siehe Liste unten).
- **Nachschub:** Bogenschützen, Musketiere, Belagerungsgeräte und andere Truppen mit Munition, deine und die deiner Verbündeten, bekommen etwa alle 5 Sekunden 10 Schuss zurück, solange sie höchstens 25 m entfernt sind; mit dem [Nachschubwesen](../upgrades/logistics.md) sind es 50 m.
- **Sammelpunkt:** Setz ihn auf eine [Übungspuppe](training-dummy.md), und neue Rekruten fangen sofort an zu üben.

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
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Bogenschütze](../units/archer.md), [Speerkämpfer](../units/spearman.md), [Waffenknecht](../units/pikeman.md), [Imperialer Bogenschütze](../units/celestial-archer.md), [Imperialer Pikenier](../units/man-at-arms.md), [Musketier](../units/gunner.md), [Musketier mit Bajonett](../units/gunner-bayonet.md)
- **Der Bau schaltet frei:** [Waffenkammer](armoury-stone.md), [Fort](fort-wood.md), [Übungspuppe](training-dummy.md), [Wachturm](watch-tower.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Bau sie früh; ein paar Bogenschützen und Speerkämpfer schrecken die ersten Überfälle ab.
- Stell sie dorthin, wo deine Bogenschützen kämpfen: Sie füllt ihre Pfeile auf.
- Zwei oder drei Übungspuppen daneben geben jedem Rekruten etwas Erfahrung.
