---
title: Monastero
order: 10
translation-of: f9a4b5e06b02
---

# Monastero

<!-- gen:icon -->
![Monastero](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 50 oro |
| Tempo di costruzione | 60 s |
| Solidità (stato dell'edificio) | 500 |
| Costo di riparazione | 300 legna, 50 oro |
| Raggio visivo | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The monastery trains monks, researches [Chivalry](../upgrades/chivalry.md) (pikemen and knights) and can be raised into a Holy Chapter. It turns your Manor into the Imperial Keep.

## Effetto <!-- #what-it-does -->

- **Its own monk.** A Monastery comes with a monk who heals your and your allies' wounded within 50 m of it. When enemies come within 50 m, he goes inside and the bell rings; he comes out again when they have gone. Selecting it shows the 50 m.
- **Trains** monks; researches [Chivalry](../upgrades/chivalry.md).
- **Imperial Keep:** finishing it turns your Manor into the Imperial Keep.
- **Holy Chapter:** [Holy Chapter Upgrade](../upgrades/upgrade-holy-chapter.md) raises it into a [Holy Chapter](holy-chapter.md).

## Difesa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Chiesa](church-stone.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Monaco](../units/monk.md)
- **Ricerche qui:** [Cavalleria errante](../upgrades/chivalry.md), [Potenziamento: Santo capitolo](../upgrades/upgrade-holy-chapter.md)
- **Costruirlo sblocca:** [Monaco](../units/monk.md), [Cattedrale](cathedral-stone.md), [Forte (ricerca)](../upgrades/fort-wood.md), [Cavalleria pesante: Barda di maglia](../upgrades/heavy-cavalry-mail-barding.md), [Fanteria pesante: Cotta di maglia](../upgrades/heavy-infantry-chainmail.md), [Fanteria pesante: Acciaio a strati](../upgrades/heavy-infantry-pattern-welded-blade.md), [Cavalleria leggera: Barda di maglia](../upgrades/light-cavalry-mail-barding.md), [Cavalleria leggera: Armi con punta d'acciaio](../upgrades/light-cavalry-steel-tipped-weapon.md), [Fanteria leggera: Armatura di cuoio indurito](../upgrades/light-infantry-hardened-leather-armour.md), [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md)
- **Quando è terminato si trasforma in, o fa apparire:** [Monaco](../units/monk.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Research Chivalry early if you want pikemen and knights.
- Build it where your army falls back to: wounded troops near it are healed.
- Unlocks the Cathedral.
