---
title: Stazione commerciale
order: 10
translation-of: a1f4debab25c
---

# Stazione commerciale

<!-- gen:icon -->
![Stazione commerciale](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 175 legna |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 500 |
| Costo di riparazione | 175 legna |
| Raggio visivo | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Nella stazione commerciale ingaggi esploratori, barbari e barbari vandavar, e trovi la ricerca [Visuale condivisa](../upgrades/reconnaissance.md). Vede lontano (raggio visivo 30).

## Effetto <!-- #what-it-does -->

- **Commercio:** i [mercanti](../units/merchant.md) caricano merci in una stazione commerciale (1 ogni 2 secondi, fino a 10) e le portano a un villaggio, a un magazzino o a una residenza. Ogni viaggio frutta oro: merci × distanza ÷ 400, più distanza ÷ 50, più 50 se la stazione è di un nemico.
- **Tributi:** finché ne possiedi una, puoi inviare cibo, materiali od oro ad altri giocatori ([tributi](../mechanics/diplomacy.md#tributes)).
- **Vedetta:** vede lontano (raggio visivo 30, circa 150 m).
- **Ingaggia** esploratori, barbari e barbari vandavar, e offre la ricerca [Visuale condivisa](../upgrades/reconnaissance.md).

## Difesa <!-- #defence -->

- **Solidità:** 500.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 15% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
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
- **Addestra:** [Esploratore](../units/scout.md), [Barbaro](../units/barbarian.md), [Barbaro vandavar](../units/vandavar.md)
- **Ricerche qui:** [Visuale condivisa](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: esploratori](../commands/scout-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Un modo economico per mandare presto in giro un esploratore.
- Più la stazione è lontana dal luogo di consegna dei mercanti, più vale ogni viaggio: a 400 m un carico pieno vale circa 18 oro.
- Barbari e barbari vandavar richiedono gli edifici pagani (albero di maggio, bosco sacro).
