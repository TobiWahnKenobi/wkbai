---
title: Esperienza
order: 80
translation-of: 9a70a898a59f
---

# Esperienza <!-- #experience -->

Le unità migliorano combattendo. Ogni unità ha un valore di **esperienza** che parte da 0 e cresce fino al massimo del suo tipo. Il pannello di selezione lo mostra come un arco di 16 segmenti attorno al ritratto dell'unità ([pannello di selezione](../ui/hud/selection-panel.md)).

## Come si guadagna <!-- #how-it-is-gained -->

| Azione | Esperienza guadagnata |
|---|---|
| un colpo andato a segno nel corpo a corpo | 0,008 |
| una freccia o un giavellotto scagliati | 0,016 |
| una pallottola sparata | 0,008 |
| un tiro di una macchina d'assedio, una freccia infuocata, una scarica di mitraglia, un razzo | 0,02 |
| un colpo a un [fantoccio da addestramento](../buildings/training-dummy.md) | 0,0025 |

Il **massimo** è 0,75 per le semplici truppe iniziali (lancieri, arcieri, giavellottisti, esploratori, mercenari e simili), 1 per la maggior parte delle altre e 1,15 per poche grandi unità ed eroi. Raggiunto il massimo, l'esperienza non cresce più.

## Effetto <!-- #what-it-does -->

- **Corpo a corpo:** l'esperienza aggiunge a ogni colpo la parte corrispondente dell'attacco dell'unità. A 0,75 un colpo infligge il 75% in più, prima dell'armatura; a 1 il doppio.
- **Proiettili:** con l'esperienza i tiri cadono più vicino al bersaglio. La dispersione di un arciere alla massima gittata scende da 3 m a 2,25 m con la piena esperienza; quella di un mangano o di un trabucco si dimezza. I danni del proiettile non aumentano.
- **In una formazione** ogni membro combatte con la propria esperienza o con la media della formazione, se è più alta ([formazioni](formations.md)).

## Fantoccio da addestramento <!-- #training-dummy -->

Un [fantoccio da addestramento](../buildings/training-dummy.md) (quando hai una caserma) permette ai soldati di fare esperienza senza combattere:

- **Quattro alla volta.** Un fantoccio ha quattro posti, due davanti e due dietro. Una quinta unità mandata lì va al fantoccio più vicino con un posto libero entro 350 m, oppure aspetta.
- **Solo fino a metà.** L'allenamento si ferma a metà dell'esperienza massima dell'unità; il resto va guadagnato in battaglia.
- Usa [Allenarsi](../commands/train.md), o metti il punto di raccolta di una caserma su un fantoccio: le nuove reclute si alleneranno subito.

![L'arco dell'esperienza di un cavaliere veterano nel pannello di selezione](shot:mech-experience-arc)

> **wkbai.** wkbai conta anche i nemici uccisi e l'età di ogni unità, le dà un nome e trasforma in eroi i migliori combattenti: vedi [storia delle unità ed eroi](unit-history.md). Questo non cambia il loro modo di combattere.
