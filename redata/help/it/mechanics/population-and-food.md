---
title: Cibo, popolazione e consumo
order: 30
translation-of: adbd4673bdd7
---

# Cibo, popolazione e consumo <!-- #food-population-and-upkeep -->

I soldati mangiano. Ogni unità militare ha un **consumo di cibo** (quasi tutti i soldati a piedi 1, cavalleria e macchine d'assedio 2, sacerdoti e creature grandi di più; contadini e miliziani 0). I tuoi coltivatori forniscono il **sostentamento**. Finché il sostentamento copre il consumo va tutto bene; quando non basta, la tua scorta di cibo cala e, una volta vuota, i soldati patiscono la fame.

## Il sostentamento <!-- #the-food-support -->

Sostentamento = **4 + il numero di coltivatori al lavoro × il sostentamento per coltivatore**.

| Ricerca (nella [sede delle gilde](../buildings/guildhall-stone.md)) | Sostentamento per coltivatore |
|---|---|
| nessuna | 4 |
| [Aratro pesante](../upgrades/heavy-plough.md) | 6 |
| [Finimenti](../upgrades/horse-harness.md) | 10 |
| [Rotazione delle colture](../upgrades/crop-rotation.md) | 15 |

Un coltivatore conta solo mentre svolge il compito Coltivare (compreso il tragitto per la consegna). La barra del cibo in alto confronta il consumo con il sostentamento.

## La penalità per il consumo <!-- #the-upkeep-penalty -->

Quando il tuo esercito mangia più di un'inezia succedono due cose:

1. **Il cibo è tassato alla consegna.** Ogni carico di cibo consegnato da un contadino è ridotto della quota consumo ÷ sostentamento. Se l'esercito mangia metà del sostentamento, i coltivatori portano metà del cibo; se lo raggiunge o lo supera, non portano nulla. (Quando superi il sostentamento, sopra i contadini che consegnano compare uno «0».)
2. **La scorta cala.** Ogni 3,1 secondi, se il consumo supera il sostentamento, un decimo di ciò che manca viene preso dalla tua scorta di cibo.

Un esercito piccolo e ben nutrito costa quindi poco; un esercito vicino al limite del sostentamento mangia quasi tutto il raccolto.

## La fame <!-- #starving -->

Quando la scorta di cibo è vuota e il consumo supera ancora il sostentamento:

- ogni 3,1 secondi i soldati che mangiano perdono punti vita: in tutto un decimo di ciò che manca, ripartito su altrettanti soldati quanto è il cibo mancante (un esercito che supera di 20 il sostentamento ferisce 20 soldati di 0,1 ciascuno);
- ne soffrono solo le unità sopra un decimo dei loro punti vita, e **la fame non uccide mai**: un'unità si ferma a 1 punto vita;
- i rimedi sono più coltivatori, la ricerca agricola, meno soldati, o cibo ricevuto in tributo.

Se addestrare un'unità ti farebbe superare il sostentamento, sul suo pulsante compare un avviso, ma puoi farlo comunque.

## Il limite di popolazione <!-- #the-population-limit -->

- **Che cosa conta:** ogni personaggio che possiedi, compresi quelli che presidiano edifici e quelli a bordo delle navi (i membri di un esercito fantasma no). I contadini contano come i soldati.
- **Il limite** si imposta nella sala (200 per impostazione predefinita, fino a 10.000 in wkbai). Raggiunto il limite, l'addestramento aspetta: la coda di un edificio si ferma finché non si libera un posto.
- **I generali IA** di livello Recluta hanno metà del limite del giocatore umano e i Veterani tre quarti; i generali Élite hanno il limite intero ([avversari IA](ai-opponents.md)).
- **Nella campagna** il limite cresce con le province che conquisti ([campagna](campaign.md)).

![La barra del cibo e la popolazione in alto, con un esercito che supera il sostentamento](shot:mech-food-support)

> **wkbai.** D'inverno, con le stagioni di wkbai attive, i campi restano a maggese e il sostentamento per coltivatore è ridotto (a metà in un inverno mite, a un quarto in uno normale, a zero in uno inclemente). La città vive allora del cibo che ha messo da parte. Vedi [stagioni e tempo](seasons-weather.md#fields-in-winter).
