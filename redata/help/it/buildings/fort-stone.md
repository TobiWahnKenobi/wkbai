---
title: Fortezza santa
order: 10
translation-of: efe8843ca555
---

# Fortezza santa

<!-- gen:icon -->
![Fortezza santa](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 1000 legna, 150 oro |
| Tempo di costruzione | 60 s |
| Solidità (stato dell'edificio) | 900 |
| Attacco a distanza | 20 per freccia |
| Costo di riparazione | 1000 legna, 150 oro |
| Raggio visivo | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La fortezza santa è la più robusta delle fortificazioni isolate: solidità 900, posto per 20 uomini e la gittata più lunga di tutti gli edifici (raggio visivo 23). Richiede [Scudo di Dio](../upgrades/masonry.md) e non è disponibile sulla via pagana.

## Effetto <!-- #what-it-does -->

- **Presidio:** può ospitare 20 delle tue unità, a piedi o a cavallo, anche contadini (ma non macchine d'assedio o carretti). Selezionale e fai clic destro sulla fortezza ([Presidiare](../commands/garrison.md)).
- **Tiro:** tira solo se c'è qualcuno all'interno. Ogni 5 secondi circa ogni arciere all'interno scocca una freccia e ogni moschettiere spara un colpo (30 danni). Le altre truppe sono al riparo ma non tirano, fino alla ricerca [Balestra](../upgrades/crossbow.md) della cattedrale: da quel momento tirano tutti.
- **Gittata e danni:** la gittata è pari al raggio visivo (23, circa 115 m, un po' di più dalle alture). Mira solo alle unità nemiche, mai agli edifici: alle più vicine, un bersaglio ogni due tiri. Le frecce infliggono 20 danni, di più se il bersaglio sta più in basso (fino al doppio), e le [armi della fanteria leggera](../upgrades/light-infantry-iron-tipped-weapon.md) della fucina le rendono più efficaci.
- **Ordini:** [Attaccare (forte)](../commands/fort-attack.md) sceglie un bersaglio a portata di tiro; [Non tirare](../commands/hold-fire.md) fa cessare il tiro, [Tirare a volontà](../commands/fire-at-will.md) lo fa riprendere.
- **Uscita:** [Far uscire il presidio](../commands/ungarrison.md) fa uscire tutti, disposti in cerchio a 10 m dall'edificio; [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) solo chi non tira. Quando la solidità scende sotto il 10%, chi si trova all'interno corre fuori illeso.
- **Munizioni:** arcieri, moschettieri, macchine d'assedio e altre truppe che usano munizioni, tuoi e dei tuoi alleati, ne recuperano 10 ogni 5 secondi circa finché restano entro 25 m dall'edificio; entro 50 m dopo la ricerca [Logistica](../upgrades/logistics.md).

## Difesa <!-- #defence -->

- **Solidità:** 900.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha l'1% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** [Potenziamento a fortezza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Scudo di Dio](../upgrades/masonry.md)
- [Forte (ricerca)](../upgrades/fort-wood.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Attaccare (forte)](../commands/fort-attack.md)
- [Far uscire il presidio](../commands/ungarrison.md)
- [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Riempila di arcieri o moschettieri: venti tiratori fanno venti tiri ogni 5 secondi.
- Con la ricerca [Balestra](../upgrades/crossbow.md) tirano tutti quelli all'interno, non solo gli arcieri.
- Costruiscila dove si radunano i tuoi eserciti: li rifornisce di munizioni.
