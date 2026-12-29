---
title: Sägewerk
order: 10
translation-of: ab7a6f89d118
---

# Sägewerk

<!-- gen:icon -->
![Sägewerk](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 25 Gold |
| Bauzeit | 50 s |
| Festigkeit (Zustand des Gebäudes) | 400 |
| Reparaturkosten | 300 Holz, 25 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Sägewerk verbessert deine Holzproduktion und macht wie die Windmühle aus deinem Gutshof den Renaissance-Bergfried.

## Was es bewirkt <!-- #what-it-does -->

- **Verdoppelt das Holz.** Ein Holzfäller, der auf dem Weg zum Abliefern im Umkreis von 40 m daran vorbeikommt, verdoppelt seine Last; ×2,5 mit dem [Verbesserten Sägewerk](../upgrades/advanced-sawmill.md). Wählst du das Sägewerk aus, siehst du die 40 m. Der Arbeiter geht erst am Sägewerk vorbei, und das kostet Zeit; insgesamt wächst der Ertrag deshalb um etwa ein Viertel (wenn das Sägewerk 30 m vom Lager entfernt ist).
- **Renaissance-Bergfried:** Die erste Windmühle oder das erste Sägewerk, das du fertigstellst, macht aus deinem Gutshof den Renaissance-Bergfried.
- Der Bauer, der es baut, fällt danach gleich den nächsten Baum.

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

- Noch mehr bringt das [Verbesserte Sägewerk](../upgrades/advanced-sawmill.md), das du in der Universität erforschst.
- Bau es zwischen den Wald und den Ort, an dem die Holzfäller abliefern.
