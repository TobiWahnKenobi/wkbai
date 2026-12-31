---
title: Commerciare alla bottega
order: 10
translation-of: 2f8531ec2c43
---

# Commerciare alla bottega

<!-- gen:icon -->
![Commerciare alla bottega](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Costo | 2 legna |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Mette un [contadino](../units/peasant.md) o un [mercante](../units/merchant.md) a gestire una [bottega](../buildings/shop-stone.md), che trasforma i tuoi materiali in oro. Fai clic destro su una tua bottega senza bottegaio; il cursore mostra il simbolo della bottega.

## Funzionamento <!-- #how-it-works -->

- **Bersaglio:** una tua bottega senza bottegaio. Un bottegaio per bottega: se il posto è occupato, va alla tua bottega libera più vicina, e se non ce n'è rinuncia.
- **Commercio:** ogni 2,75 secondi il bottegaio prende 1 unità di materiali dalle tue scorte e ne ricava 0,28 d'oro (un mercante 0,42).
- **Carico:** un contadino è a pieno carico con 10 d'oro, circa 36 scambi (100 secondi); un mercante ne porta 20. Poi porta l'oro alla tua residenza o al tuo [magazzino](../buildings/warehouse-stone.md) più vicino, oppure a un tuo [villaggio](../buildings/village-wood.md) lungo la strada, e torna.
- **Banca:** se una [banca](../buildings/bank.md) tua o di un alleato si trova entro 60 m (o è più vicina del villaggio più vicino), si ferma prima lì e il suo oro vale 1,5 volte.
- **Niente materiali:** quando i tuoi materiali finiscono, il bottegaio aspetta alla bottega e controlla ogni 5 secondi.
- **Pausa:** finché il commercio è [sospeso](pause-shopping.md), il bottegaio aspetta e non consuma nulla.
- **Limiti:** un'unità [posseduta](possess.md) non può ricevere l'ordine.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Contadino](../units/peasant.md), [Mercante](../units/merchant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

## Consigli <!-- #tips -->

- Quando una bottega è finita, uno dei suoi costruttori ne diventa da solo il bottegaio.
- Con gli stessi materiali un mercante guadagna una volta e mezza quanto un contadino; una banca accanto alla bottega moltiplica ancora il ricavo.
