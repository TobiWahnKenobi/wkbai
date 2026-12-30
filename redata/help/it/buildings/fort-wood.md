---
title: Forte
order: 10
translation-of: 10908c932ed4
---

# Forte

<!-- gen:icon -->
![Forte](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 700 legna, 70 oro |
| Tempo di costruzione | 40 s |
| Solidità (stato dell'edificio) | 400 |
| Attacco a distanza | 15 per freccia |
| Costo di riparazione | 700 legna, 70 oro |
| Raggio visivo | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il forte è una fortificazione di legno per dieci uomini. Se presidiato, tira ai nemici intorno e rifornisce di munizioni i tuoi arcieri. Richiede la ricerca [Forte](../upgrades/fort-wood.md) della sede delle gilde e una caserma, e può essere ricostruito in pietra come [fortezza santa](fort-stone.md).

## Effetto <!-- #what-it-does -->

- **Presidio:** può ospitare 10 delle tue unità, a piedi o a cavallo, anche contadini (ma non macchine d'assedio o carretti). Selezionale e fai clic destro sul forte ([Presidiare](../commands/garrison.md)).
- **Tiro:** tira solo se c'è qualcuno all'interno. Ogni 5 secondi circa ogni arciere all'interno scocca una freccia e ogni moschettiere spara un colpo (25 danni). Le altre truppe sono al riparo ma non tirano, fino alla ricerca [Balestra](../upgrades/crossbow.md) della cattedrale: da quel momento tirano tutti.
- **Gittata e danni:** la gittata è pari al raggio visivo (18, circa 90 m, un po' di più dalle alture). Mira solo alle unità nemiche, mai agli edifici: alle più vicine, un bersaglio ogni due tiri. Le frecce infliggono 15 danni, di più se il bersaglio sta più in basso (fino al doppio), e le [armi della fanteria leggera](../upgrades/light-infantry-iron-tipped-weapon.md) della fucina le rendono più efficaci.
- **Ordini:** [Attaccare (forte)](../commands/fort-attack.md) sceglie un bersaglio a portata di tiro; [Non tirare](../commands/hold-fire.md) fa cessare il tiro, [Tirare a volontà](../commands/fire-at-will.md) lo fa riprendere.
- **Uscita:** [Far uscire il presidio](../commands/ungarrison.md) fa uscire tutti, disposti in cerchio a 10 m dall'edificio; [Far uscire i difensori corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) solo chi non tira. Quando la solidità scende sotto il 10%, chi si trova all'interno corre fuori illeso.
- **Munizioni:** arcieri, moschettieri, macchine d'assedio e altre truppe che usano munizioni, tuoi e dei tuoi alleati, ne recuperano 10 ogni 5 secondi circa finché restano entro 25 m dall'edificio; entro 50 m dopo la ricerca [Logistica](../upgrades/logistics.md).
- **Potenziamento:** [Potenziamento a fortezza santa](../upgrades/upgrade-to-stone-fort.md) dopo [Scudo di Dio](../upgrades/masonry.md): 20 posti, solidità 900.

## Difesa <!-- #defence -->

- **Solidità:** 400.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** ogni freccia infuocata che va a segno ha il 7,5% di probabilità di incendiare l'edificio. Se nessuno interviene, l'incendio cresce fino a distruggerlo e può propagarsi agli edifici entro 25 m. Manda i contadini a [spegnere l'incendio](../commands/extinguish.md).
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
- **Proviene da:** [Trasformare la torre di guardia in forte](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Forte (ricerca)](../upgrades/fort-wood.md)
- costruire: [Caserma](barracks-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Ricerche qui:** [Potenziamento a fortezza santa](../upgrades/upgrade-to-stone-fort.md)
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

- Presidialo con arcieri o moschettieri: le altre truppe trovano solo riparo (fino alla ricerca Balestra).
- Dieci arcieri vogliono dire dieci frecce ogni 5 secondi contro cinque bersagli.
- Arcieri e macchine d'assedio che combattono lì accanto hanno sempre munizioni.
- [Potenziamento a fortezza santa](../upgrades/upgrade-to-stone-fort.md) dopo [Scudo di Dio](../upgrades/masonry.md).
