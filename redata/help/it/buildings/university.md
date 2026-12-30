---
title: Università
order: 10
translation-of: 0d1e66fdfd24
---

# Università

<!-- gen:icon -->
![Università](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 1000 legna, 400 oro |
| Tempo di costruzione | 200 s |
| Solidità (stato dell'edificio) | 500 |
| Costo di riparazione | 1000 legna, 400 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'università è il centro rinascimentale della ricerca: bombarde, razzi da guerra, spionaggio, baionetta e mulini e segherie avanzati. È cara (1000 legna, 400 oro) e non compare sulle vie pure.

## Effetto <!-- #what-it-does -->

- **Ricerche:** Bombarda, Razzi da guerra, Spionaggio, Baionetta, Mulino a vento avanzato e Segheria avanzata (vedi l'elenco più sotto).
- **Palazzo rinascimentale:** una volta terminata, trasforma il tuo castello nel palazzo rinascimentale.

## Difesa <!-- #defence -->

- **Solidità:** 500.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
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
- **Ricerche qui:** [Mulino a vento avanzato](../upgrades/advanced-windmill.md), [Segheria avanzata](../upgrades/advanced-sawmill.md), [Bombarda (ricerca)](../upgrades/gunpowder.md), [Razzi da guerra](../upgrades/rocketry.md), [Spionaggio](../upgrades/espionage.md), [Baionetta](../upgrades/upgrade-to-bayonet.md)
- **Costruirlo sblocca:** [Moschettiere](../units/gunner.md), [Rotazione delle colture](../upgrades/crop-rotation.md), [Cavalleria pesante: Barda a piastre](../upgrades/heavy-cavalry-plate-barding.md), [Fanteria pesante: Armatura a piastre](../upgrades/heavy-infantry-plate-armour.md), [Fanteria pesante: Acciaio temprato](../upgrades/heavy-infantry-tempered-steel-blade.md), [Cavalleria leggera: Armi perforanti](../upgrades/light-cavalry-armour-piercing-weapon.md), [Cavalleria leggera: Barda a piastre](../upgrades/light-cavalry-plate-barding.md), [Fanteria leggera: Armi perforanti](../upgrades/light-infantry-armour-piercing-weapon.md), [Fanteria leggera: Armatura ad anelli](../upgrades/light-infantry-ringmail-armour.md), [Baionetta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- Nessuno proprio.
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Costruendola sblocchi subito i [moschettieri](../units/gunner.md). Bombarde e galeazze richiedono la ricerca [Bombarda](../upgrades/gunpowder.md).
- Terminarla trasforma anche il tuo castello nel palazzo rinascimentale.
