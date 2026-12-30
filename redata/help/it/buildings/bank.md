---
title: Banca
order: 10
translation-of: 485136cd4ac9
---

# Banca

<!-- gen:icon -->
![Banca](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna |
| Tempo di costruzione | 60 s |
| Solidità (stato dell'edificio) | 300 |
| Costo di riparazione | 600 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The bank is a late economy building of the Renaissance side. It costs 600 wood, needs an Observatory and is not offered once you take a pure path (Statue of the Archangel or Wickerman).

## Effetto <!-- #what-it-does -->

- **More gold from shops.** A shopkeeper who passes it within 60 m gets 1.5 times the gold for his trade ([gold](../mechanics/resources.md#gold)). Selecting it shows the 60 m.
- It does nothing on its own: it needs shops around it.

## Difesa <!-- #defence -->

- **Strength:** 300.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 7.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Osservatorio](observatory.md)
- Non sulle vie pure: il pulsante scompare appena costruisci uno di questi edifici: [Statua dell'Arcangelo](michael-statue.md) o [L'Uomo di vimini](wickerman.md).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuna propria.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- It is weak (strength 300): build it inside your walls.
- Put it in the middle of a ring of shops.
