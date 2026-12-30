---
title: Segheria
order: 10
translation-of: ab7a6f89d118
---

# Segheria

<!-- gen:icon -->
![Segheria](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 300 legna, 25 oro |
| Tempo di costruzione | 50 s |
| Solidità (stato dell'edificio) | 400 |
| Costo di riparazione | 300 legna, 25 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La segheria migliora la produzione di legna e, come il mulino a vento, trasforma il tuo maniero nel mastio rinascimentale.

## Effetto <!-- #what-it-does -->

- **Raddoppia la legna.** Un boscaiolo che le passa accanto entro 40 m mentre va a consegnare raddoppia il suo carico; ×2,5 dopo [Segheria avanzata](../upgrades/advanced-sawmill.md). Selezionandola vedi il raggio di 40 m. Il lavoratore passa prima dalla segheria, e questo richiede tempo: nel complesso la raccolta aumenta quindi di circa un quarto (con la segheria a 30 m dal deposito).
- **Mastio rinascimentale:** il primo mulino a vento o la prima segheria che termini trasforma il tuo maniero nel mastio rinascimentale.
- Il contadino che la costruisce va subito ad abbattere l'albero più vicino.

## Difesa <!-- #defence -->

- **Solidità:** 400.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 15% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Sede delle gilde](guildhall-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruirlo sblocca:** [Osservatorio](observatory.md), [Forte (ricerca)](../upgrades/fort-wood.md), [Cavalleria pesante: Barda di maglia](../upgrades/heavy-cavalry-mail-barding.md), [Fanteria pesante: Cotta di maglia](../upgrades/heavy-infantry-chainmail.md), [Fanteria pesante: Acciaio a strati](../upgrades/heavy-infantry-pattern-welded-blade.md), [Finimenti](../upgrades/horse-harness.md), [Cavalleria leggera: Barda di maglia](../upgrades/light-cavalry-mail-barding.md), [Cavalleria leggera: Armi con punta d'acciaio](../upgrades/light-cavalry-steel-tipped-weapon.md), [Fanteria leggera: Armatura di cuoio indurito](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Per ottenere di più, ricerca [Segheria avanzata](../upgrades/advanced-sawmill.md) all'università.
- Costruiscila tra il bosco e il punto in cui i boscaioli consegnano.
