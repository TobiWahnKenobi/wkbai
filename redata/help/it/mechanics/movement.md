---
title: Movimento e terreno
order: 100
translation-of: 6f06e8c52702
---

# Movimento e terreno <!-- #movement-and-terrain -->

## Velocità e terreno <!-- #speed-and-ground -->

Ogni tipo di unità ha una velocità di base (un contadino cammina a 4, quasi tutta la cavalleria va molto più veloce). Il terreno su cui si muove la modifica:

| Terreno | A piedi | A cavallo |
|---|---|---|
| Acciottolato (strade, vie cittadine) | ×1,65 | ×1,65 |
| Erba di ogni tipo | ×1 | ×1 |
| Colline, erba con rocce, erba e bosco | ×0,85 | ×0,8 |
| Sabbia | ×0,8 | ×0,8 |
| Neve, terra, bosco, guado | ×0,75 | da ×0,7 a ×0,75 |
| Riva | ×0,7 | ×0,75 |
| Erba e acqua | ×0,6 | ×0,5 |
| Roccia, montagne | ×0,5 | ×0,5 |
| Palude | ×0,5 | ×0,45 |

- **Le pendenze non rallentano nessuno.** Stare in alto conviene comunque: vedi [combattimento](combat.md#hand-to-hand-damage) e [raggio visivo](fog-of-war.md#how-far-a-unit-sees).
- **Un percorso è fatto di tratti.** La velocità si decide all'inizio di ogni tratto, quindi un'unità mantiene il passo della strada ancora per qualche metro sull'erba.
- **La cavalleria alla carica** accelera vicino al bersaglio ([combattimento](combat.md#hand-to-hand-damage)).
- **Le formazioni** hanno un passo tutto loro ([formazioni](formations.md#bonuses)).

## Dove possono andare le unità <!-- #where-units-can-go -->

- **Tipo di terreno.** Ogni tipo di unità ha un elenco dei terreni che può attraversare. Le unità di terra evitano l'acqua profonda, le coste e i letti dei fiumi; macchine d'assedio e carri evitano anche boschi e rocce. Le barche possono solo navigare.
- **Pendenza.** Quasi tutte le unità salgono pendenze fino a 45°. Le macchine pesanti (l'ariete, la bombarda, il Verme della morte) solo fino a 30°. Sulle mappe proprie di wkbai, se metà di una casella di scogliera è in piano, su quella metà si può camminare ([scogliere in diagonale](../ui/editor/map-format.md#cliffs-across-the-diagonal)).
- **Acqua.** Le unità di terra guadano l'acqua bassa. L'Arcangelo, Abaddon e gli elementali grandi attraversano acqua di qualsiasi profondità. Se le [correnti dei fiumi](water-and-currents.md) di wkbai sono attive, l'acqua in movimento spinge e ferisce le unità che vi si trovano, e queste nuotano verso la riva.
- **Edifici e mura** sbarrano la strada; una porta fortificata aperta lascia passare le unità. Le unità non si ostacolano a vicenda: si attraversano e si distribuiscono quando si fermano.

## Percorsi <!-- #paths -->

- Fai clic destro su una destinazione: l'unità trova un percorso che aggira gli ostacoli. Se il punto non è raggiungibile, si avvicina il più possibile.
- I gruppi si distribuiscono intorno alla destinazione invece di ammassarsi in un punto.
- **Tappe:** Maiusc+clic destro aggiunge una tappa, Ctrl+clic destro ne mette una per prima ([comandi](../controls/index.md)).

![Una colonna in marcia su una strada acciottolata accanto a un bosco](shot:mech-movement-road)

> **wkbai.** In questa versione di wkbai gli elenchi dei terreni e i limiti di pendenza dei singoli tipi non valgono ancora: tutte le unità di terra seguono le stesse regole e salgono fino a 45°, macchine d'assedio e carri possono entrare in boschi e rocce, e l'acqua più profonda di 1,5 m ferma tutti tranne le barche (compresi l'Arcangelo, Abaddon e gli elementali). Il lavoro per tornare alle regole dell'originale è in corso.

> **wkbai.** La ricerca dei percorsi usa più thread ed è molto più veloce di quella dell'originale, così anche le partite grandi restano fluide. Con le stagioni di wkbai attive, il terreno bagnato e innevato rallenta tutti ancora di più, e sui fiumi ghiacciati si può camminare ([stagioni e tempo](seasons-weather.md#effects-on-play)). Con le correnti dei fiumi attive, i percorsi stanno alla larga dall'acqua che trascinerebbe o ferirebbe un'unità ([correnti dei fiumi e nuoto](water-and-currents.md#paths-and-the-ai)).
