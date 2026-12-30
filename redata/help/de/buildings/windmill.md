---
title: Windmühle
order: 10
translation-of: 2e13abe0a914
---

# Windmühle

<!-- gen:icon -->
![Windmühle](game:interface/icons/buildings/windmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Windmill
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 25 Gold |
| Bauzeit | 40 s |
| Festigkeit (Zustand des Gebäudes) | 400 |
| Reparaturkosten | 300 Holz, 25 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Windmühle verbessert deine Nahrungsproduktion und ist eines der Gebäude, die aus deinem Gutshof den Renaissance-Bergfried machen.

## Was es bewirkt <!-- #what-it-does -->

- **Verdoppelt die Ernte.** Ein Feldarbeiter, der auf dem Weg zum Abliefern im Umkreis von 40 m an ihr vorbeikommt, verdoppelt seine Last; ×2,5 mit der [Verbesserten Windmühle](../upgrades/advanced-windmill.md). Wählst du die Windmühle aus, siehst du die 40 m. Der Arbeiter geht erst an der Mühle vorbei, und das kostet Zeit; insgesamt wächst der Ertrag deshalb um etwa ein Viertel (wenn die Mühle 30 m vom Lager entfernt ist).
- **Renaissance-Bergfried:** Die erste Windmühle oder das erste Sägewerk, das du fertigstellst, macht aus deinem Gutshof den Renaissance-Bergfried.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 400.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 15 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Gildenhaus](guildhall-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Der Bau schaltet frei:** [Observatorium](observatory.md), [Fort](../upgrades/fort-wood.md), [Schwere Kavallerie: Rossharnisch aus Kettengeflecht](../upgrades/heavy-cavalry-mail-barding.md), [Schwere Infanterie: Kettenhemd](../upgrades/heavy-infantry-chainmail.md), [Schwere Infanterie: Schweißdamast](../upgrades/heavy-infantry-pattern-welded-blade.md), [Pferdegeschirr](../upgrades/horse-harness.md), [Leichte Kavallerie: Rossharnisch aus Kettengeflecht](../upgrades/light-cavalry-mail-barding.md), [Leichte Kavallerie: Waffen mit Stahlspitze](../upgrades/light-cavalry-steel-tipped-weapon.md), [Leichte Infanterie: Gehärtete Lederrüstung](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Noch mehr bringt die [Verbesserte Windmühle](../upgrades/advanced-windmill.md), die du in der Universität erforschst.
- Mit einem Sägewerk oder einer Windmühle kannst du das Observatorium bauen.
