---
title: Maniero
order: 10
translation-of: 1499f6046693
---

# Maniero

<!-- gen:icon -->
![Maniero](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 750 legna, 150 oro |
| Tempo di costruzione | 20 s |
| Solidità (stato dell'edificio) | 600 |
| Attacco a distanza | 15 per freccia |
| Costo di riparazione | 750 legna, 150 oro |
| Raggio visivo | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il maniero è il cuore della tua città. Addestra contadini e carretti, conserva le merci, tira agli attaccanti ed è il punto di partenza di quasi tutte le partite. Man mano che costruisci gli edifici di una via cresce: diventa un mastio, poi un castello, poi un palazzo, ogni volta più robusto.

## Effetto <!-- #what-it-does -->

- **Arcieri propri:** all'interno vivono quattro arcieri. Ogni 5 secondi circa ciascuno scocca una freccia. La gittata è pari al raggio visivo (10, circa 50 m, un po' di più dalle alture). Mirano solo alle unità nemiche, mai agli edifici: alle più vicine, un bersaglio ogni due tiri. Le frecce infliggono 15 danni, di più se il bersaglio sta più in basso (fino al doppio), e le [armi della fanteria leggera](../upgrades/light-infantry-iron-tipped-weapon.md) della fucina le rendono più efficaci.
- **Rifugio per i contadini:** 50 posti. [Rifugio (suonare la campana)](../commands/ring-bell.md) manda ogni contadino nel più vicino dei tuoi edifici con posti liberi entro 200 m; [Rifugio (richiamare i contadini)](../commands/recall-peasants.md) li rimanda al lavoro che avevano lasciato. Ai soldati non si può ordinare di entrare (può farlo solo Artos). Dopo la ricerca [Balestra](../upgrades/crossbow.md) tira anche chiunque si trovi all'interno, compresi i contadini al riparo.
- **Conserva le merci:** contadini e carretti consegnano qui, direttamente nelle tue scorte. Se un nemico distrugge l'edificio, si prende una parte delle tue scorte ([sacchi e perdite](../mechanics/resources.md#sacks-and-losses)).
- **Milizia:** [Arruolare tutti i contadini nella milizia](../commands/conscript-all-peasants.md) arma in un colpo solo tutti i contadini; [Rimandare tutta la milizia nei campi](../commands/demob-all-militia.md) li fa tornare al lavoro.

## Difesa <!-- #defence -->

- **Solidità:** 600.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Castello imperiale](castle-celestial.md) o costruire: [Castello pagano](castle-pagan.md) o costruire: [Castello rinascimentale](castle-tech.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Contadino](../units/peasant.md), [Carretto](../units/cart.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Attaccare (forte)](../commands/fort-attack.md)
- [Far uscire il presidio](../commands/ungarrison.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Rifugio (suonare la campana)](../commands/ring-bell.md)
- [Rifugio (richiamare i contadini)](../commands/recall-peasants.md)
- [Arruolare tutti i contadini nella milizia](../commands/conscript-all-peasants.md)
- [Rimandare tutta la milizia nei campi](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Per gran parte della fase iniziale fagli addestrare contadini senza sosta.
- Quando arrivano i predoni suona la campana ([Rifugio (suonare la campana)](../commands/ring-bell.md)): i contadini si nascondono e tornano al lavoro quando li richiami.
- Tira anche senza presidio, ma solo quattro frecce alla volta: contro un vero attacco ha bisogno di soldati intorno.
- [Arruolare tutti i contadini nella milizia](../commands/conscript-all-peasants.md) arma in un colpo solo tutta la città; [Rimandare tutta la milizia nei campi](../commands/demob-all-militia.md) li fa tornare al lavoro.
- Per un secondo maniero serve prima un castello.
