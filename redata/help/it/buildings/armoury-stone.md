---
title: Armeria
order: 10
translation-of: 48c1c23307fa
---

# Armeria

<!-- gen:icon -->
![Armeria](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 50 oro |
| Tempo di costruzione | 70 s |
| Solidità (stato dell'edificio) | 800 |
| Costo di riparazione | 300 legna, 50 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'armeria addestra zappatori e costruisce macchine d'assedio (mangani, bombarde, carretti esplosivi e, sulla via imperiale, elefanti da guerra). Richiede una caserma.

## Effetto <!-- #what-it-does -->

- **Addestra** zappatori e costruisce macchine d'assedio (vedi l'elenco più sotto).
- **Ricerca:** [Mina esplosiva](../upgrades/explosive-mine.md), che permette agli zappatori di interrare [mine esplosive](explosive-mine.md).
- **Munizioni:** arcieri, moschettieri, macchine d'assedio e altre truppe che usano munizioni, tuoi e dei tuoi alleati, ne recuperano 10 ogni 5 secondi circa finché restano entro 25 m dall'edificio; entro 50 m dopo la ricerca [Logistica](../upgrades/logistics.md).

## Difesa <!-- #defence -->

- **Solidità:** 800.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Caserma](barracks-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Zappatore](../units/sapper.md), [Mangano](../units/mangonel.md), [Bombarda](../units/bombard.md), [Elefante da guerra imperiale](../units/war-elephant.md), [Carretto esplosivo](../units/explosive-cart.md)
- **Ricerche qui:** [Mina esplosiva](../upgrades/explosive-mine.md)
- **Costruirlo sblocca:** [Caracca](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: zappatori](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Addestra qui gli zappatori: sul campo costruiscono arieti, torri d'assedio e trabucchi.
- Le macchine d'assedio ferme qui accanto fanno di nuovo scorta di munizioni.
- Ricerca qui la [mina esplosiva](../upgrades/explosive-mine.md).
