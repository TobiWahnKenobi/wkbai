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

La banca è un edificio economico avanzato della parte rinascimentale. Costa 600 legna, richiede un osservatorio e non è più disponibile quando imbocchi una via pura (statua dell'Arcangelo o Uomo di vimini).

## Effetto <!-- #what-it-does -->

- **Più oro dalle botteghe.** Un bottegaio che le passa accanto entro 60 m ricava dal suo commercio 1,5 volte l'oro ([oro](../mechanics/resources.md#gold)). Selezionandola vedi il raggio di 60 m.
- Da sola non serve a nulla: deve avere delle botteghe intorno.

## Difesa <!-- #defence -->

- **Solidità:** 300.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 7,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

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
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- È fragile (solidità 300): costruiscila dentro le mura.
- Mettila al centro di un anello di botteghe.
