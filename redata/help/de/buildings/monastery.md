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

The monastery trains monks, researches [Chivalry](../upgrades/chivalry.md) (pikemen and knights) and can be raised into a Holy Chapter. It turns your Manor into the Imperial Keep.

## Was es bewirkt <!-- #what-it-does -->

- **Its own monk.** A Monastery comes with a monk who heals your and your allies' wounded within 50 m of it. When enemies come within 50 m, he goes inside and the bell rings; he comes out again when they have gone. Selecting it shows the 50 m.
- **Trains** monks; researches [Chivalry](../upgrades/chivalry.md).
- **Imperial Keep:** finishing it turns your Manor into the Imperial Keep.
- **Holy Chapter:** [Holy Chapter Upgrade](../upgrades/upgrade-holy-chapter.md) raises it into a [Holy Chapter](holy-chapter.md).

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

- Research Chivalry early if you want pikemen and knights.
- Build it where your army falls back to: wounded troops near it are healed.
- Unlocks the Cathedral.
