---
title: Caserma
order: 10
translation-of: d4eb925cfa12
---

# Caserma

<!-- gen:icon -->
![Caserma](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 50 s |
| Solidità (stato dell'edificio) | 600 |
| Costo di riparazione | 200 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La caserma addestra i soldati a piedi: arcieri e lancieri fin dall'inizio, poi armigeri, picchieri imperiali, arcieri imperiali e moschettieri man mano che li ricerchi. Sblocca anche l'armeria, il fantoccio da addestramento, la torre di guardia e il forte.

## Effetto <!-- #what-it-does -->

- **Addestra** soldati a piedi, uno dopo l'altro secondo la coda (vedi l'elenco più sotto).
- **Munizioni:** arcieri, moschettieri, macchine d'assedio e altre truppe che usano munizioni, tuoi e dei tuoi alleati, ne recuperano 10 ogni 5 secondi circa finché restano entro 25 m dall'edificio; entro 50 m dopo la ricerca [Logistica](../upgrades/logistics.md).
- **Punto di raccolta:** mettilo su un [fantoccio da addestramento](training-dummy.md) e le nuove reclute cominciano subito ad allenarsi.

## Difesa <!-- #defence -->

- **Solidità:** 600.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 2,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Arciere](../units/archer.md), [Lanciere](../units/spearman.md), [Armigero](../units/pikeman.md), [Arciere imperiale](../units/celestial-archer.md), [Picchiere imperiale](../units/man-at-arms.md), [Moschettiere](../units/gunner.md), [Moschettiere con baionetta](../units/gunner-bayonet.md)
- **Costruirlo sblocca:** [Armeria](armoury-stone.md), [Forte](fort-wood.md), [Fantoccio da addestramento](training-dummy.md), [Torre di guardia](watch-tower.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Costruiscila presto: qualche arciere e qualche lanciere scoraggiano le prime incursioni.
- Mettila dove combattono i tuoi arcieri: li rifornisce di frecce.
- Due o tre fantocci da addestramento lì accanto danno a ogni recluta un po' di esperienza.
