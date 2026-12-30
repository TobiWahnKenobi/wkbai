---
title: Torre di guardia
order: 10
translation-of: f804f876f2a9
---

# Torre di guardia

<!-- gen:icon -->
![Torre di guardia](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 400 legna |
| Tempo di costruzione | 15 s |
| Solidità (stato dell'edificio) | 150 |
| Attacco a distanza | 18 per freccia |
| Costo di riparazione | 400 legna |
| Raggio visivo | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La torre di guardia è una vedetta isolata di legno. Vede lontano, ti avverte dell'arrivo dei nemici e, con truppe all'interno, tira contro di loro. Richiede una caserma e può essere trasformata in un [forte](fort-wood.md).

## Effetto <!-- #what-it-does -->

- **Presidio:** può ospitare 5 delle tue unità, a piedi o a cavallo, anche contadini (ma non macchine d'assedio o carretti). Selezionale e fai clic destro sulla torre ([Presidiare](../commands/garrison.md)).
- **Tiro:** tira solo se c'è qualcuno all'interno. Ogni 5 secondi circa ogni arciere all'interno scocca una freccia e ogni moschettiere spara un colpo (28 danni). Le altre truppe sono al riparo ma non tirano, fino alla ricerca [Balestra](../upgrades/crossbow.md) della cattedrale: da quel momento tirano tutti.
- **Gittata e danni:** la gittata è pari al raggio visivo (15, circa 75 m, un po' di più dalle alture). Mira solo alle unità nemiche, mai agli edifici: alle più vicine, un bersaglio ogni due tiri. Le frecce infliggono 18 danni, di più se il bersaglio sta più in basso (fino al doppio), e le [armi della fanteria leggera](../upgrades/light-infantry-iron-tipped-weapon.md) della fucina le rendono più efficaci.
- **Ordini:** [Attaccare (forte)](../commands/fort-attack.md) sceglie un bersaglio a portata di tiro; [Non tirare](../commands/hold-fire.md) fa cessare il tiro, [Tirare a volontà](../commands/fire-at-will.md) lo fa riprendere.
- **Uscita:** [Far uscire il presidio](../commands/ungarrison.md) fa uscire tutti, disposti in cerchio a 10 m dall'edificio; [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) solo chi non tira. Quando la solidità scende sotto il 10%, chi si trova all'interno corre fuori illeso.
- **Munizioni:** arcieri, moschettieri, macchine d'assedio e altre truppe che usano munizioni, tuoi e dei tuoi alleati, ne recuperano 10 ogni 5 secondi circa finché restano entro 25 m dall'edificio; entro 50 m dopo la ricerca [Logistica](../upgrades/logistics.md).
- **Vedetta:** ti avverte quando avvista dei nemici, come un esploratore.
- **Potenziamento:** [Trasformare la torre di guardia in forte](../upgrades/upgrade-to-wooden-fort.md) ne fa un [forte](fort-wood.md) (10 posti, più solidità), una volta che la sede delle gilde ha completato la ricerca [Forte](../upgrades/fort-wood.md).

## Difesa <!-- #defence -->

- **Solidità:** 150. Poca per una fortificazione: bastano pochi colpi d'assedio per abbatterla.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 7,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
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
- **Ricerche qui:** [Trasformare la torre di guardia in forte](../upgrades/upgrade-to-wooden-fort.md)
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

- Una torre di guardia vuota non tira. Mettici cinque arcieri.
- Mettine una su ogni via d'accesso a un villaggio lontano: il suo allarme ti fa guadagnare tempo.
- Costruiscila su un'altura: vede e tira più lontano e le sue frecce fanno più danni.
- [Trasformare la torre di guardia in forte](../upgrades/upgrade-to-wooden-fort.md) dopo la ricerca del forte alla sede delle gilde.
