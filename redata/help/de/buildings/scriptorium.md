---
title: Skriptorium
order: 10
translation-of: 51a43299e7da
---

# Skriptorium

<!-- gen:icon -->
![Skriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 400 Holz, 200 Gold |
| Bauzeit | 80 s |
| Festigkeit (Zustand des Gebäudes) | 500 |
| Reparaturkosten | 400 Holz, 200 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The scriptorium researches [Greek Fire](../upgrades/greek-fire.md), [Gunpowder](../upgrades/celestial-gunpowder.md), [Witch Hunt](../upgrades/malleus-maleficarum.md) and the bayonet. It needs a Cathedral and an Observatory, and it turns your Castle into a Palace.

## Was es bewirkt <!-- #what-it-does -->

- **Research:** Greek Fire, Gunpowder, Witch Hunt and the bayonet (see the list below).
- **Palace:** finishing it turns your Castle into a Palace: Imperial if your Castle is Imperial, else Renaissance ([the five paths](../mechanics/alignment.md#the-five-paths)).

## Verteidigung <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Observatorium](observatory.md)
- Bau: [Kathedrale](cathedral-stone.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Forschung hier:** [Griechisches Feuer](../upgrades/greek-fire.md), [Schießpulver](../upgrades/celestial-gunpowder.md), [Hexenjagd](../upgrades/malleus-maleficarum.md), [Bajonett](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Keine eigenen.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Greek Fire](../upgrades/greek-fire.md) makes your trebuchets set buildings alight.
