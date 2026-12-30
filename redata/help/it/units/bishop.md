---
title: Vescovo
order: 10
translation-of: 6d7cf7e31c67
---

# Vescovo

<!-- gen:icon -->
![Vescovo](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 50 oro |
| Consumo di cibo | 5 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il vescovo è l'alto prelato imperiale della [cattedrale](../buildings/cathedral-stone.md). Invoca gli Atti di Dio: visioni, cecità, peste, inverno, fulmini, l'Ira del Cielo, il terremoto e l'Assenzio, la stella cadente. Ha 100 punti vita, armatura 5 sul fronte, un colpo da 20 e un'armatura contro le frecce.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Cattedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Cattedrale](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Visioni](../commands/inflict-vision.md)
- [Infliggere cecità](../commands/inflict-blindness.md)
- [Infliggere la peste](../commands/inflict-plague.md)
- [Infliggere il Fimbulvetr](../commands/inflict-fimblewinter.md)
- [Infliggere un fulmine](../commands/inflict-lightning.md)
- [Infliggere l'Ira del Cielo](../commands/inflict-firestorm.md)
- [Infliggere un terremoto](../commands/inflict-earthquake.md)
- [Infliggere l'Assenzio](../commands/inflict-wormwood.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Pregare](../commands/pray-at-church.md)
- [Pregare per la rettitudine](../commands/pray-for-righteousness.md)
- [Presidiare](../commands/garrison.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

**Da dove viene il potere.** Gli Atti di Dio non consumano la carica del vescovo, ma quella delle tue cattedrali (contano anche quelle degli alleati); ogni invocazione le svuota tutte. Ogni cattedrale contiene all'inizio 100 punti, 400 dopo [Crociata](../upgrades/crusade.md), 1000 dopo [Caccia alle streghe](../upgrades/malleus-maleficarum.md) e 1200 quando termini una [statua dell'Arcangelo](../buildings/michael-statue.md). Dopo Crociata ogni cattedrale si riempie da sola di circa 0,7 al secondo. **[Pregare per la rettitudine](../commands/pray-for-righteousness.md)** in una cattedrale aggiunge circa 0,5 al secondo per vescovo, anche prima di Crociata. Gli Atti di Dio arrivano a 100 m (la cecità a 200 m).

- **[Visioni](../commands/inflict-vision.md):** 100. Ti mostra tutte le unità militari del proprietario del bersaglio.
- **[Infliggere cecità](../commands/inflict-blindness.md):** 400, dopo Crociata. Le unità e gli edifici entro 5 m dal bersaglio non vedono nulla per 45 s.
- **[Infliggere la peste](../commands/inflict-plague.md):** 300, dopo Crociata. Il bersaglio e fino a 13 unità entro 20 m perdono 5–15 punti vita ogni 3 s per 30 s. Può colpire anche le tue unità.
- **[Infliggere il Fimbulvetr](../commands/inflict-fimblewinter.md):** 300, dopo Caccia alle streghe. Ogni unità entro 30 m, di qualsiasi parte, resta congelata sul posto per 60 s.
- **[Infliggere un fulmine](../commands/inflict-lightning.md):** 700, richiede la statua. L'unità colpita perde 400 punti vita; quelle entro 12 m ne perdono fino a 480, tanti più quanto più sono vicine. Un edificio colpito prende fuoco.
- **[Infliggere l'Ira del Cielo](../commands/inflict-firestorm.md):** 1000, dopo Caccia alle streghe. Per 16 s ogni unità entro 30 m perde 8 punti vita ogni 2 s (64 in tutto), e gli edifici entro 20 m possono prendere fuoco.
- **[Infliggere un terremoto](../commands/inflict-earthquake.md):** 900, dopo Caccia alle streghe. Ogni unità ed edificio entro 50 m perde 30–120 punti vita e 200–420 punti di solidità.
- **[Infliggere l'Assenzio](../commands/inflict-wormwood.md):** 1000, richiede la statua. Una stella cade vicino al bersaglio: gli edifici entro 20 m vengono distrutti, le unità entro 10 m perdono circa 250 punti vita, e ogni unità entro 30 m perde una parte casuale dei suoi punti vita, anche tutti.
- **[Pregare](../commands/pray-at-church.md):** in una chiesa; i contadini che ci vanno per il culto riportano di più (devozione 3).
- **Incantesimi a vuoto:** le maledizioni, gli avviluppamenti e le possessioni dei nemici falliscono se il bersaglio è un'unità entro 50 m da lui.

> **wkbai.** Il fulmine scalfisce appena un edificio (6% della sua solidità), ma lo incendia comunque; nel gioco originale toglieva 350 punti fissi.

## Forte contro <!-- #strong-against -->

- **Eserciti ammassati e città.** Terremoto, Assenzio, peste e Ira del Cielo colpiscono tutto in un ampio cerchio, attraverso qualsiasi armatura.
- **Arcieri**: con l'armatura contro le frecce e l'armatura frontale 5, una freccia non gli fa nulla di fronte. Il gioco lo considera efficace contro arcieri e macchine d'assedio.

## Debole contro <!-- #weak-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Cavalleria e moschettieri.** Un cavaliere gli fa 24 danni a colpo, un proiettile 15; ha 100 punti vita.
- **Tempo.** Gli atti più potenti richiedono ricerche, una statua e molte preghiere.
- **Combattimenti affollati**: peste, Fimbulvetr, fulmine, terremoto e Assenzio colpiscono anche le tue unità che si trovano nell'area.

## Consigli <!-- #tips -->

- Tieni per tutta la partita un vescovo o due a pregare in una cattedrale: è così che si riempie la riserva.
- Colpisci prima che gli eserciti si scontrino, finché nell'area c'è solo il nemico.
- Tieni i vescovi ben dietro la linea: 100 punti vita non durano a lungo.
