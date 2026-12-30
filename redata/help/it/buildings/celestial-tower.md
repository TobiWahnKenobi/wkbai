---
title: Torre dei bastioni
order: 10
translation-of: 8c35976fd209
---

# Torre dei bastioni

<!-- gen:facts -->
```facts
blueprint: Celestial Tower
```

<!-- facts:static -->
| | |
|---|---|
| Solidità (stato dell'edificio) | 900 |
| Attacco a distanza | 15 per freccia |
| Raggio visivo | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Una torre dei bastioni è un tratto di bastioni trasformato in torre ([Trasformare il muro in torre dei bastioni](../upgrades/upgrade-to-celestial-tower.md)): solidità 900, e le truppe all'interno tirano da lì.

## Effetto <!-- #what-it-does -->

- **Presidio:** può ospitare 5 delle tue unità, a piedi o a cavallo, anche contadini (ma non macchine d'assedio o carretti). Selezionale e fai clic destro sulla torre ([Presidiare](../commands/garrison.md)).
- **Tiro:** tira solo se c'è qualcuno all'interno. Ogni 5 secondi circa ogni arciere all'interno scocca una freccia. Le altre truppe sono al riparo ma non tirano, fino alla ricerca [Balestra](../upgrades/crossbow.md) della cattedrale: da quel momento tirano tutti.
- **Gittata e danni:** la gittata è pari al raggio visivo (19, circa 95 m, un po' di più dalle alture). Mira solo alle unità nemiche, mai agli edifici: alle più vicine, un bersaglio ogni due tiri. Le frecce infliggono 15 danni, di più se il bersaglio sta più in basso (fino al doppio), e le [armi della fanteria leggera](../upgrades/light-infantry-iron-tipped-weapon.md) della fucina le rendono più efficaci.
- **Ordini:** [Attaccare (forte)](../commands/fort-attack.md) sceglie un bersaglio a portata di tiro; [Non tirare](../commands/hold-fire.md) fa cessare il tiro, [Tirare a volontà](../commands/fire-at-will.md) lo fa riprendere.
- **Uscita:** [Far uscire il presidio](../commands/ungarrison.md) fa uscire tutti, disposti in cerchio a 10 m dalla torre. Quando la solidità scende sotto il 10%, chi si trova all'interno corre fuori illeso.
- **Nasce da un muro:** una torre è un tratto di muro trasformato con una ricerca avviata proprio lì. Sbarra la strada come il muro che la circonda.

## Difesa <!-- #defence -->

- **Solidità:** 900.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** a prova di fuoco. Le frecce infuocate non incendiano l'edificio; possono ancora farlo una spia che appicca il fuoco, il fuoco greco e i fulmini.
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Proviene da:** [Trasformare il muro in torre dei bastioni](../upgrades/upgrade-to-celestial-tower.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente di nuovo: non addestra unità e non offre ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Attaccare (forte)](../commands/fort-attack.md)
- [Far uscire il presidio](../commands/ungarrison.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Una torre vuota non tira: metti cinque arcieri in ognuna.
- Costruisci le torri agli angoli e accanto alle porte, dove gli attaccanti si ammassano.
