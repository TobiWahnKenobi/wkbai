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

Il monastero addestra monaci, offre la ricerca [Cavalleria errante](../upgrades/chivalry.md) (armigeri e cavalieri) e può essere elevato a santo capitolo. Trasforma il tuo maniero nel mastio imperiale.

## Effetto <!-- #what-it-does -->

- **Un monaco tutto suo.** Ogni monastero ha un monaco che cura i feriti tuoi e dei tuoi alleati entro 50 m. Quando dei nemici arrivano entro 50 m, il monaco si chiude dentro e suona la campana; esce di nuovo quando se ne sono andati. Selezionandolo vedi il raggio di 50 m.
- **Addestra** monaci; ricerca [Cavalleria errante](../upgrades/chivalry.md).
- **Mastio imperiale:** una volta terminato, trasforma il tuo maniero nel mastio imperiale.
- **Santo capitolo:** [Potenziamento: Santo capitolo](../upgrades/upgrade-holy-chapter.md) lo eleva a [santo capitolo](holy-chapter.md).

## Difesa <!-- #defence -->

- **Solidità:** 500.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 2,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Se vuoi armigeri e cavalieri, ricerca presto Cavalleria errante.
- Costruiscilo dove si ritira il tuo esercito: le truppe ferite nelle vicinanze vengono curate.
- Sblocca la cattedrale.
