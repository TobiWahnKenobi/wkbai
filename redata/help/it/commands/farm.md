---
title: Coltivare
order: 10
translation-of: 2d881a4eab21
---

# Coltivare

<!-- gen:icon -->
![Coltivare](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## Ruolo <!-- #role -->

Manda un [contadino](../units/peasant.md) a lavorare un campo per produrre cibo. Fai clic destro su una fattoria; il cursore mostra il simbolo del cibo. Un coltivatore aumenta anche il tuo sostentamento, che decide quanto grande può essere l'esercito che riesci a sfamare.

## Funzionamento <!-- #how-it-works -->

- **Bersaglio:** una fattoria tua o di un alleato in cui non lavora nessuno. Un coltivatore per fattoria: se è occupata, cerca la più vicina delle tue fattorie libere che può raggiungere, e se non ce n'è nessuna rinuncia.
- **Resa:** ogni colpo di zappa aggiunge cibo secondo il terreno della fattoria: 1,5 in una fattoria fertile, 1 in una [fattoria normale](../buildings/standard-farm.md), 0,5 in una fattoria arida. Il suo carico è completo a 10.
- **Mulino a vento:** se entro 40 m lungo la strada di casa c'è un [mulino a vento](../buildings/windmill.md) tuo o di un alleato, vi si ferma per 6 secondi e il suo carico vale il doppio (×2,5 dopo il [mulino a vento avanzato](../upgrades/advanced-windmill.md)).
- **Albero di maggio:** se nel giorno di riposo (ogni sette viaggi) un coltivatore balla a un [albero di maggio](../buildings/maypole.md) entro 50 m, da quel momento coltiva 1,5 volte più in fretta (1,8 dopo la [Festa di Beltane](../upgrades/festival-of-beltane.md), 2,2 dopo la [Festa di Samhain](../upgrades/festival-of-samhain.md), 2,5 dopo le [Benedizioni della Dea](../upgrades/sacrifice-for-fertility.md)). Se invece prega in una chiesa, l'effetto si annulla ([chiesa e albero di maggio](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Sostentamento:** finché coltiva, ogni coltivatore sostiene 4 di consumo di cibo dell'esercito (6 dopo l'[aratro pesante](../upgrades/heavy-plough.md), 10 dopo i [finimenti](../upgrades/horse-harness.md), 15 dopo la [rotazione delle colture](../upgrades/crop-rotation.md)). Vedi [cibo, popolazione e consumo](../mechanics/population-and-food.md).
- **Detrazione alla consegna:** parte di ogni carico serve a sfamare il tuo esercito, nella proporzione tra il consumo di cibo dell'esercito e il tuo sostentamento ([la penalità per il consumo di cibo](../mechanics/population-and-food.md#the-upkeep-penalty)).
- **Limiti:** un'unità [posseduta](possess.md) non può ricevere l'ordine.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

## Consigli <!-- #tips -->

- Quando una fattoria è finita, uno dei suoi costruttori comincia da solo a coltivarla.
- I coltivatori contano più per il sostentamento che danno che per il cibo stesso: fanne lavorare abbastanza prima di mettere insieme un esercito.
- Il terreno fertile dà il triplo del cibo di quello arido; colloca le fattorie dove la terra è buona ([le fattorie e il terreno](../mechanics/resources.md#farms-and-the-ground)).
