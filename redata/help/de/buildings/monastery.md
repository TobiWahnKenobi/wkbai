---
title: Kloster
order: 10
translation-of: f9a4b5e06b02
---

# Kloster

<!-- gen:icon -->
![Kloster](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 50 Gold |
| Bauzeit | 60 s |
| Festigkeit (Zustand des Gebäudes) | 500 |
| Reparaturkosten | 300 Holz, 50 Gold |
| Sichtweite | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Kloster bildet Mönche aus, erforscht das [Rittertum](../upgrades/chivalry.md) (Waffenknechte und Ritter) und lässt sich zum Heiligen Kapitel ausbauen. Es macht aus deinem Gutshof den Imperialen Bergfried.

## Was es bewirkt <!-- #what-it-does -->

- **Ein eigener Mönch.** Zu jedem Kloster gehört ein Mönch, der im Umkreis von 50 m deine Verwundeten und die deiner Verbündeten heilt. Kommen Feinde näher als 50 m, geht er hinein, und die Glocke läutet; sind sie fort, kommt er wieder heraus. Wählst du das Kloster aus, siehst du die 50 m.
- **Bildet aus:** Mönche; erforscht das [Rittertum](../upgrades/chivalry.md).
- **Imperialer Bergfried:** Ist das Kloster fertig, wird dein Gutshof zum Imperialen Bergfried.
- **Heiliges Kapitel:** Der [Ausbau zum Heiligen Kapitel](../upgrades/upgrade-holy-chapter.md) macht es zum [Heiligen Kapitel](holy-chapter.md).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 500.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 2,5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kirche](church-stone.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Bildet aus:** [Mönch](../units/monk.md)
- **Forschung hier:** [Rittertum](../upgrades/chivalry.md), [Ausbau zum Heiligen Kapitel](../upgrades/upgrade-holy-chapter.md)
- **Der Bau schaltet frei:** [Mönch](../units/monk.md), [Kathedrale](cathedral-stone.md), [Fort](../upgrades/fort-wood.md), [Schwere Kavallerie: Rossharnisch aus Kettengeflecht](../upgrades/heavy-cavalry-mail-barding.md), [Schwere Infanterie: Kettenhemd](../upgrades/heavy-infantry-chainmail.md), [Schwere Infanterie: Schweißdamast](../upgrades/heavy-infantry-pattern-welded-blade.md), [Leichte Kavallerie: Rossharnisch aus Kettengeflecht](../upgrades/light-cavalry-mail-barding.md), [Leichte Kavallerie: Waffen mit Stahlspitze](../upgrades/light-cavalry-steel-tipped-weapon.md), [Leichte Infanterie: Gehärtete Lederrüstung](../upgrades/light-infantry-hardened-leather-armour.md), [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md)
- **Nach der Fertigstellung entsteht oder erscheint:** [Mönch](../units/monk.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Erforsche das Rittertum früh, wenn du Waffenknechte und Ritter willst.
- Bau es dort, wohin sich deine Armee zurückzieht: Verwundete Truppen in seiner Nähe werden geheilt.
- Schaltet die Kathedrale frei.
