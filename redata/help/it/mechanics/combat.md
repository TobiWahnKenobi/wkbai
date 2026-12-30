---
title: Combattimento
order: 70
translation-of: ec0c800786c7
---

# Combattimento <!-- #combat -->

## Classi di unità <!-- #unit-classes -->

Ogni unità combattente appartiene a una classe, e ogni classe ne batte un'altra, in un circolo chiuso:

| Classe | Esempi | Ruolo tipico |
|---|---|---|
| **Fanteria pesante** (HI) | [Armigero](../units/pikeman.md), [picchiere imperiale](../units/man-at-arms.md) | tiene una linea; ferma la cavalleria di fronte |
| **Fanteria leggera** (LI) | [Arciere](../units/archer.md), [moschettiere](../units/gunner.md), [giavellottista](../units/javelineer.md) | logora il nemico da lontano |
| **Cavalleria pesante** (HC) | [Cavaliere](../units/knight.md), [cavaliere di battaglia](../units/heavy-horseman.md) | travolge le truppe da tiro; colpisce ai fianchi e alle spalle |
| **Cavalleria leggera** (LC) | [Scudiero](../units/mounted-spearman.md), [esploratore](../units/scout.md) | ricognizione, incursioni, inseguimenti |
| **Armi d'assedio** (SW) | [Mangano](../units/mangonel.md), [trabucco](../units/trebuchet.md) | edifici, truppe ammassate |

Ogni tipo di unità ha anche un valore che indica quanto è efficace contro ciascuna classe; è quello che mostra il cursore d'attacco.

Il cursore d'attacco ti dice come si presenta lo scontro: **verde** quando la tua unità è nettamente più adatta contro il bersaglio di quanto il bersaglio lo sia contro di lei, **rosso** quando è il contrario, normale negli altri casi.

## Danni nel corpo a corpo <!-- #hand-to-hand-damage -->

Ogni colpo infligge:

> (attacco × ricerca sulle armi + attacco × bonus di altezza + attacco × esperienza) × bonus d'attacco della formazione
> − armatura del lato colpito × ricerca sull'armatura × bonus d'armatura della formazione

e mai meno di 0.

- **Armatura per lato.** Ogni unità ha un valore di armatura per il fronte, il lato sinistro, il lato destro e il retro. Per un colpo conta il lato della vittima rivolto verso l'attaccante. La maggior parte delle unità è corazzata soprattutto davanti, quindi un colpo al fianco o alla schiena spesso passa intero.
- **Altezza.** Colpire dall'alto aggiunge fino a metà dell'attacco; in piano o dal basso, niente.
- **L'esperienza** aggiunge la sua parte dell'attacco (fino a +75% o +100%, vedi [esperienza](experience.md)).
- **La ricerca** moltiplica attacco e armatura (×1,15, ×1,3, ×1,45; [addestramento e ricerca](upgrades-and-research.md#armour-and-weapons)).
- **Le formazioni** moltiplicano ancora entrambi ([formazioni](formations.md#bonuses)).
- **Tre alla volta.** Al massimo tre unità combattono corpo a corpo contro un nemico; le altre cercano un'altra vittima nei dintorni.
- **Carica.** La cavalleria si lancia al galoppo sul bersaglio, ma la carica di per sé non infligge danni in più. Lo fa solo il primo colpo di un cuneo (sotto).
- **Il primo colpo del cuneo** infligge il triplo dei danni ([formazioni](formations.md)). A una carica partecipano tutti i cavalieri, in un cuneo come in una linea, in una colonna o in un cerchio, non solo quelli davanti ([combattere in formazione](formations.md#fighting)).
- **Cavalleria contro picche.** La cavalleria pesante che colpisce di fronte una fanteria pesante in formazione si stacca dopo il colpo e si allontana, a meno che non attacchi in cuneo.

## Proiettili <!-- #missiles -->

- **La gittata** è il raggio visivo dell'unità in metri (raggio visivo × 5): un arciere vede e tira a 70 m. Da un terreno più alto aumentano entrambi ([nebbia di guerra e visuale](fog-of-war.md#how-far-a-unit-sees)).
- **Cadenza:** circa un tiro ogni 3 s per un arciere, 4 s per un moschettiere, 7 s per un mangano, 12 s per un trabucco; ogni volta un po' più veloce o più lento, a caso.
- **Mira, non dadi.** Nessun sorteggio decide se un tiro va a segno: un proiettile colpisce ciò che incontra lungo la traiettoria. Ogni tiro si disperde attorno al bersaglio, di più se è lontano e di meno se il tiratore è esperto. Un arciere inesperto alla massima gittata sbaglia fino a 3 m, un moschettiere fino a 5 m. I tiri contro un edificio non si disperdono: vanno tutti allo stesso punto.
- **Oltre gli ostacoli.** Arcieri e giavellottisti tirano a parabola oltre mura e colline quando non vedono direttamente il bersaglio, ma con molta meno precisione (dispersione tripla). **I moschettieri hanno bisogno di vedere direttamente il bersaglio**: altrimenti non sparano.
- **Danni:** i danni del proiettile × la ricerca, meno l'armatura del lato colpito, ma sempre almeno 1. Tirare dall'alto aggiunge il 5% per ogni metro di altezza, fino al doppio. La fanteria pesante in cerchio subisce il 30% in meno dai proiettili.
- **Gittata minima.** I mangani non possono tirare a meno di 15 m, i trabucchi e le bombarde a meno di 20 m, i lanciarazzi a meno di 25 m.
- **Munizioni.** Le truppe da tiro hanno una scorta limitata (un arciere 6 tiri, un moschettiere 16); le macchine d'assedio pochi colpi. La scorta si ricostituisce da sola, lentamente. Un [carro di rifornimenti](../units/supply-wagon.md), una torre, un forte, la caserma o l'armeria la ricostituiscono più in fretta. Le frecce infuocate consumano in fretta le munizioni.

## Danni ad area e fuoco amico <!-- #splash-and-friendly-fire -->

- **I proiettili di ogni tipo** (frecce, pallottole, giavellotti, palle, razzi) attraversano alberi e campi, e anche le unità tue e dei tuoi alleati. **Gli edifici li fermano**, compresi i tuoi e quelli dei tuoi alleati.
- **Le pietre di mangani, trabucchi e bombarde** feriscono **chiunque sia entro 8 m** dal punto in cui cadono, con un decimo dei loro danni: anche le unità tue e alleate.
- **I razzi** ignorano l'armatura e danneggiano tutto entro 30 m, molto di più entro 10 m.
- Chi viene colpito da un tiro vede chi ha tirato: il tiratore si rivela per qualche secondo al proprietario del bersaglio, anche nella nebbia di guerra.

## Condotta <!-- #stances -->

Si imposta nel pannello degli ordini dell'unità ([ordini](../commands/index.md)):

- **[Non tirare](../commands/hold-fire.md)** / **[Tirare a volontà](../commands/fire-at-will.md)**: le truppe da tiro aspettano un ordine, oppure tirano a ciò che arriva a portata.
- **[Tenere la posizione](../commands/hold-ground.md)**: l'unità non va incontro ai suoi bersagli.
- **[Tormentare il nemico](../commands/skirmish-mode.md)**: arcieri e moschettieri arretrano davanti ai nemici che si avvicinano, tenendosi a circa metà della loro gittata (un arciere a circa 35 m), e intanto tirano.
- Le truppe da tiro costrette al corpo a corpo si difendono con un pugnale.

## Feriti e morenti <!-- #wounded-and-dying -->

- Un'unità in formazione che scende al **15%** dei suoi punti vita lascia la formazione e corre al villaggio o alla residenza più vicini.
- I contadini si fanno prendere dal panico quando vengono colpiti ([contadini](peasants-and-work.md#danger)).
- Il morale non esiste: i soldati non vanno in rotta.

## Cure <!-- #healing -->

- **I [carri di rifornimenti](../units/supply-wagon.md)** curano e riforniscono le unità alleate vicine.
- **I [monaci](../units/monk.md)** e alcune unità sacre curano.
- Una pecora uccisa lascia della carne: un'unità ferita può mangiarla, 5 punti vita a boccone.

![Arcieri in linea che tirano sulla cavalleria dall'alto di una collina](shot:mech-combat-archers-hill)

> **wkbai.** I nemici uccisi vengono contati per ogni unità, per la [storia delle unità](unit-history.md).
