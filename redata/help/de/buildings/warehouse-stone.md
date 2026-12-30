---
title: Lagerhaus
order: 10
translation-of: b28e9ca4b5de
---

# Lagerhaus

<!-- gen:icon -->
![Lagerhaus](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 800 |
| Reparaturkosten | 150 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Lagerhaus lagert Waren, bildet Händler aus und baut Vorratswagen. Es braucht ein Gildenhaus.

## Was es bewirkt <!-- #what-it-does -->

- **Lager:** Bauern und Karren liefern hier ab, direkt in deinen Vorrat, wie beim Gutshof. Ein Lagerhaus nahe an entfernten Arbeitsplätzen spart lange Wege.
- **Bildet aus:** Händler; baut auch Vorratswagen.
- **Verluste:** Zerstört es ein Feind, nimmt er sich einen Teil deines Vorrats, wie bei einem Gutshof ([Säcke und Verluste](../mechanics/resources.md#sacks-and-losses)).

## Verteidigung <!-- #defence -->

- **Festigkeit:** 800.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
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
- **Bildet aus:** [Händler](../units/merchant.md), [Vorratswagen](../units/supply-wagon.md)
- **Forschung hier:** [Nachschubwesen](../upgrades/logistics.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Vorratswagen von hier versorgen eine Armee im Feld mit Nahrung und Munition.
- Erforsche hier das [Nachschubwesen](../upgrades/logistics.md).
- Händler, die von einem Handelsposten kommen, können hier abliefern.
